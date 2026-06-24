/**
 * search.h - 查找模块头文件
 * 提供按学号/姓名查找学生以及查找菜单功能
 */

#ifndef SEARCH_H
#define SEARCH_H

#include "student.h"

/* 按学号查找学生，返回节点指针，未找到返回NULL */
Student *findById(Student *head, const char *id);

/* 按姓名查找学生，返回节点指针，未找到返回NULL */
Student *findByName(Student *head, const char *name);

/* 查找功能菜单：按学号或姓名查找并显示结果 */
void searchStudent(Student *head);

#endif /* SEARCH_H */
