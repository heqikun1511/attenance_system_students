/**
 * attendance.c - 考勤管理模块实现
 * 实现添加出勤、统计分数、分数排序功能
 */

#include "student.h"
#include "attendance.h"
#include "search.h"
#include "ui.h"

/* 计算考勤分数 */
void updateScore(Attendance *att)
{
    float score = SCORE_FULL;

    score -= att->absent_count * DEDUCT_ABSENT;
    score -= att->late_count * DEDUCT_LATE;
    score -= att->leave_count * DEDUCT_LEAVE;

    att->score = (score < SCORE_MIN) ? SCORE_MIN : score;
}

/* 添加出勤情况 */
void addAttendance(Student *head)
{
    char id[ID_LEN];
    int choice;
    Student *stu;

    if (head == NULL) {
        printf("当前没有学生信息，请先录入学生！\n");
        return;
    }

    printf("\n========== 添加出勤情况 ==========\n");
    printf("请输入学号: ");
    scanf("%s", id);

    stu = findById(head, id);
    if (stu == NULL) {
        printf("未找到学号为 %s 的学生！\n", id);
        return;
    }

    printf("学生姓名: %s\n", stu->name);
    printf("请选择本次出勤状态：\n");
    printf("  1. 出勤\n");
    printf("  2. 迟到\n");
    printf("  3. 缺勤\n");
    printf("  4. 请假\n");
    printf("请选择 (1-4): ");
    scanf("%d", &choice);

    stu->attend.total_classes++;
    switch (choice) {
        case 1:
            stu->attend.attend_count++;
            printf("✓ 已记录：%s 本次出勤\n", stu->name);
            break;
        case 2:
            stu->attend.late_count++;
            printf("✓ 已记录：%s 本次迟到\n", stu->name);
            break;
        case 3:
            stu->attend.absent_count++;
            printf("✓ 已记录：%s 本次缺勤\n", stu->name);
            break;
        case 4:
            stu->attend.leave_count++;
            printf("✓ 已记录：%s 本次请假\n", stu->name);
            break;
        default:
            printf("无效选择！本次记录取消。\n");
            stu->attend.total_classes--;
            return;
    }

    /* 自动更新考勤分数 */
    updateScore(&(stu->attend));
    printf("当前考勤分数: %.1f\n", stu->attend.score);
}

/* 统计考勤分数 */
void calcScore(Student *head)
{
    char input[NAME_LEN];
    int choice;
    Student *stu;

    if (head == NULL) {
        printf("当前没有学生信息！\n");
        return;
    }

    printf("\n========== 统计考勤分数 ==========\n");
    printf("请选择统计方式：\n");
    printf("  1. 按学号统计\n");
    printf("  2. 按姓名统计\n");
    printf("  3. 统计所有学生\n");
    printf("请选择 (1-3): ");
    scanf("%d", &choice);

    if (choice == 3) {
        /* 先更新所有学生的考勤分数 */
        stu = head;
        while (stu != NULL) {
            updateScore(&(stu->attend));
            stu = stu->next;
        }

        printf("\n所有学生考勤分数：\n");
        printHeader();
        stu = head;
        while (stu != NULL) {
            printStudent(stu);
            stu = stu->next;
        }
        printSeparator();
        printf("学生总数: %d\n", listLength(head));
        return;
    }

    printf("请输入");
    if (choice == 1) {
        printf("学号: ");
    } else {
        printf("姓名: ");
    }
    scanf("%s", input);

    if (choice == 1) {
        stu = findById(head, input);
    } else {
        stu = findByName(head, input);
    }

    if (stu == NULL) {
        printf("未找到符合条件的学生！\n");
    } else {
        updateScore(&(stu->attend));
        printf("\n%s 的考勤统计：\n", stu->name);
        printf("  总课时: %d\n", stu->attend.total_classes);
        printf("  出勤: %d  迟到: %d  缺勤: %d  请假: %d\n",
               stu->attend.attend_count, stu->attend.late_count,
               stu->attend.absent_count, stu->attend.leave_count);
        printf("  考勤分数: %.1f 分\n", stu->attend.score);
    }
}

/* 按考勤分数排序 */
void sortByScore(Student **head)
{
    int i, j, len, order;
    Student *p, *q;
    Student temp;

    if (*head == NULL) {
        printf("当前没有学生信息！\n");
        return;
    }

    /* 先更新所有学生的考勤分数 */
    p = *head;
    while (p != NULL) {
        updateScore(&(p->attend));
        p = p->next;
    }

    printf("\n========== 考勤分数排序 ==========\n");
    printf("请选择排序方式：\n");
    printf("  1. 从高到低（降序）\n");
    printf("  2. 从低到高（升序）\n");
    printf("请选择 (1-2): ");
    scanf("%d", &order);

    /* 冒泡排序（交换节点数据，不改变链表结构） */
    len = listLength(*head);
    for (i = 0; i < len - 1; i++) {
        p = *head;
        for (j = 0; j < len - 1 - i; j++) {
            q = p->next;

            int needSwap = 0;
            if (order == 1) {
                needSwap = (p->attend.score < q->attend.score);  /* 降序 */
            } else {
                needSwap = (p->attend.score > q->attend.score);  /* 升序 */
            }

            if (needSwap) {
                /* 交换两个节点中的数据，保留next指针 */
                temp = *p;
                *p = *q;
                *q = temp;
                temp.next = p->next;
                p->next = q->next;
                q->next = temp.next;
            }
            p = p->next;
        }
    }

    printf("\n排序结果：\n");
    printHeader();
    p = *head;
    while (p != NULL) {
        printStudent(p);
        p = p->next;
    }
    printSeparator();
}
