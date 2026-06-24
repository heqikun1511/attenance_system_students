/**
 * list.h - 链表基本操作模块头文件
 * 提供链表的创建、插入、释放、长度等底层操作
 */

#ifndef LIST_H
#define LIST_H

#include "student.h"

/* 创建新节点，分配内存并初始化，返回节点指针 */
Student *createNode(void);

/* 按学号升序插入节点到链表 */
void insertNode(Student **head, Student *newNode);

/* 释放整个链表所有节点内存 */
void freeList(Student *head);

/* 获取链表长度（节点个数） */
int listLength(Student *head);

#endif /* LIST_H */
