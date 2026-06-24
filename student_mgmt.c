/**
 * student_mgmt.c - 学生管理模块实现
 * 实现学生信息录入、删除、浏览功能
 */

#include "student.h"
#include "student_mgmt.h"
#include "list.h"
#include "search.h"
#include "ui.h"

/* 录入学生信息 */
void inputStudent(Student **head)
{
    Student *newNode;
    char id[ID_LEN], name[NAME_LEN], gender[GENDER_LEN];

    printf("\n========== 录入学生信息 ==========\n");

    printf("请输入学号: ");
    scanf("%s", id);

    /* 检查学号是否已存在 */
    if (findById(*head, id) != NULL) {
        printf("错误：学号 %s 已存在！\n", id);
        return;
    }

    printf("请输入姓名: ");
    scanf("%s", name);

    printf("请输入性别: ");
    scanf("%s", gender);

    /* 创建新节点并填充数据 */
    newNode = createNode();
    if (newNode == NULL) return;

    strcpy(newNode->id, id);
    strcpy(newNode->name, name);
    strcpy(newNode->gender, gender);

    /* 插入链表 */
    insertNode(head, newNode);

    printf("✓ 学生信息录入成功！\n");
}

/* 删除学生信息 */
void deleteStudent(Student **head)
{
    char input[NAME_LEN];
    int choice;
    Student *current, *prev;
    char confirm;

    if (*head == NULL) {
        printf("当前没有学生信息！\n");
        return;
    }

    printf("\n========== 删除学生信息 ==========\n");
    printf("请选择删除方式：\n");
    printf("  1. 按学号删除\n");
    printf("  2. 按姓名删除\n");
    printf("请选择 (1-2): ");
    scanf("%d", &choice);

    printf("请输入");
    if (choice == 1) {
        printf("学号: ");
    } else {
        printf("姓名: ");
    }
    scanf("%s", input);

    /* 遍历链表查找 */
    current = *head;
    prev = NULL;
    while (current != NULL) {
        if ((choice == 1 && strcmp(current->id, input) == 0) ||
            (choice == 2 && strcmp(current->name, input) == 0)) {
            /* 找到目标，确认删除 */
            printf("找到学生：%s (%s)\n", current->name, current->id);
            printf("确认删除？(y/n): ");
            scanf(" %c", &confirm);

            if (confirm == 'y' || confirm == 'Y') {
                if (prev == NULL) {
                    *head = current->next;
                } else {
                    prev->next = current->next;
                }
                free(current);
                printf("✓ 学生信息已删除！\n");
            } else {
                printf("操作已取消。\n");
            }
            return;
        }
        prev = current;
        current = current->next;
    }

    printf("未找到符合条件的学生！\n");
}

/* 浏览所有学生信息 */
void displayAll(Student *head)
{
    if (head == NULL) {
        printf("当前没有学生信息！请先录入学生信息。\n");
        return;
    }

    printf("\n========== 所有学生考勤信息 ==========\n");
    printHeader();

    while (head != NULL) {
        printStudent(head);
        head = head->next;
    }
    printSeparator();
    printf("共 %d 名学生\n", listLength(head));
}
