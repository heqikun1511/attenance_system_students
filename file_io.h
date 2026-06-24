/**
 * file_io.h - 文件读写模块头文件
 * 提供学生数据的保存与加载功能，实现数据持久化
 */

#ifndef FILE_IO_H
#define FILE_IO_H

#include "student.h"

/* 数据文件名 */
#define DATA_FILE "students.dat"

/**
 * 保存所有学生数据到文件
 * head: 链表头指针
 * 返回: 成功返回1，失败返回0
 */
int saveData(Student *head);

/**
 * 从文件加载学生数据到链表
 * head: 链表头指针的地址（原有数据会被追加，请传空链表）
 * 返回: 成功返回1，失败返回0
 */
int loadData(Student **head);

#endif /* FILE_IO_H */
