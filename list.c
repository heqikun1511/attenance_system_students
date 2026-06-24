/**
 * list.c - 链表基本操作模块实现
 * 实现链表的创建、插入、释放、长度等底层操作
 */

#include "student.h"
#include "list.h"

/* 创建新节点 */
Student *createNode(void)
{
    Student *newNode = (Student *)malloc(sizeof(Student));
    if (newNode == NULL) {
        printf("内存分配失败！\n");
        return NULL;
    }

    /* 初始化数据 */
    memset(newNode->id, 0, ID_LEN);
    memset(newNode->name, 0, NAME_LEN);
    memset(newNode->gender, 0, GENDER_LEN);
    newNode->attend.total_classes = 0;
    newNode->attend.attend_count = 0;
    newNode->attend.late_count = 0;
    newNode->attend.absent_count = 0;
    newNode->attend.leave_count = 0;
    newNode->attend.score = 0.0;
    newNode->next = NULL;

    return newNode;
}

/* 按学号升序插入节点 */
void insertNode(Student **head, Student *newNode)
{
    Student *current = *head;
    Student *prev = NULL;

    while (current != NULL && strcmp(current->id, newNode->id) < 0) {
        prev = current;
        current = current->next;
    }

    if (prev == NULL) {
        /* 插入到链表头部 */
        newNode->next = *head;
        *head = newNode;
    } else {
        /* 插入到链表中间或尾部 */
        prev->next = newNode;
        newNode->next = current;
    }
}

/* 释放整个链表 */
void freeList(Student *head)
{
    Student *temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

/* 获取链表长度 */
int listLength(Student *head)
{
    int count = 0;
    while (head != NULL) {
        count++;
        head = head->next;
    }
    return count;
}
