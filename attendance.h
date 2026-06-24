/**
 * attendance.h - 考勤管理模块头文件
 * 提供添加出勤、统计分数、分数排序功能
 */

#ifndef ATTENDANCE_H
#define ATTENDANCE_H

#include "student.h"

/* 根据考勤评分标准计算考勤分数 */
void updateScore(Attendance *att);

/* 添加学生出勤情况（出勤/迟到/缺勤/请假） */
void addAttendance(Student *head);

/* 统计学生考勤分数 */
void calcScore(Student *head);

/* 按考勤分数排序并显示 */
void sortByScore(Student **head);

#endif /* ATTENDANCE_H */
