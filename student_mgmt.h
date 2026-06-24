/**
 * student_mgmt.h - 学生管理模块头文件
 * 提供学生信息录入、删除、浏览功能
 */

#ifndef STUDENT_MGMT_H
#define STUDENT_MGMT_H

#include "student.h"

/* 录入学生信息（学号、姓名、性别） */
void inputStudent(Student **head);

/* 按学号或姓名删除学生信息 */
void deleteStudent(Student **head);

/* 浏览所有学生的考勤信息 */
void displayAll(Student *head);

#endif /* STUDENT_MGMT_H */
