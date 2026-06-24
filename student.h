/**
 * student.h - 学生考勤系统主头文件
 * 定义数据结构、全局常量，并包含各模块头文件
 */

#ifndef STUDENT_H
#define STUDENT_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* 考勤评分标准常量 */
#define SCORE_FULL      100.0   /* 满分 */
#define DEDUCT_ABSENT   10.0    /* 缺勤一次扣分 */
#define DEDUCT_LATE     5.0     /* 迟到一次扣分 */
#define DEDUCT_LEAVE    3.0     /* 请假一次扣分 */
#define SCORE_MIN       0.0     /* 最低分 */

/* 字符串最大长度 */
#define ID_LEN          20
#define NAME_LEN        50
#define GENDER_LEN      10

/**
 * 出勤情况结构体
 * total_classes: 总课时数
 * attend_count:  出勤次数
 * late_count:    迟到次数
 * absent_count:  缺勤次数
 * leave_count:   请假次数
 * score:         考勤分数
 */
typedef struct Attendance {
    int total_classes;
    int attend_count;
    int late_count;
    int absent_count;
    int leave_count;
    float score;
} Attendance;

/**
 * 学生信息结构体（链表节点）
 * id:       学号
 * name:     姓名
 * gender:   性别
 * attend:   出勤情况
 * next:     指向下一个节点的指针
 */
typedef struct Student {
    char id[ID_LEN];
    char name[NAME_LEN];
    char gender[GENDER_LEN];
    Attendance attend;
    struct Student *next;
} Student;

/* 包含各模块头文件 */
#include "list.h"
#include "ui.h"
#include "search.h"
#include "student_mgmt.h"
#include "attendance.h"
#include "file_io.h"

#endif /* STUDENT_H */
