/**
 * search.c - 查找模块实现
 * 实现按学号/姓名查找学生以及查找菜单功能
 */

#include "student.h"
#include "search.h"
#include "ui.h"

/* 按学号查找 */
Student *findById(Student *head, const char *id)
{
    while (head != NULL) {
        if (strcmp(head->id, id) == 0) {
            return head;
        }
        head = head->next;
    }
    return NULL;
}

/* 按姓名查找 */
Student *findByName(Student *head, const char *name)
{
    while (head != NULL) {
        if (strcmp(head->name, name) == 0) {
            return head;
        }
        head = head->next;
    }
    return NULL;
}

/* 查找功能菜单 */
void searchStudent(Student *head)
{
    char input[NAME_LEN];
    int choice;
    Student *stu;

    if (head == NULL) {
        printf("当前没有学生信息！\n");
        return;
    }

    printf("\n========== 查找学生出勤情况 ==========\n");
    printf("请选择查找方式：\n");
    printf("  1. 按学号查找\n");
    printf("  2. 按姓名查找\n");
    printf("请选择 (1-2): ");
    scanf("%d", &choice);

    printf("请输入");
    if (choice == 1) {
        printf("学号: ");
    } else if (choice == 2) {
        printf("姓名: ");
    } else {
        printf("学号/姓名: ");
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
        printf("\n查找结果：\n");
        printHeader();
        printStudent(stu);
        printSeparator();
    }
}
