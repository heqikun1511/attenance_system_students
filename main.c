/**
 * main.c - 学生考勤系统主程序入口
 *
 * 功能模块：
 *   1) 信息录入 - 录入学生信息（学号、姓名、性别）
 *   2) 添加出勤 - 输入学生信息，添加该生出勤情况
 *   3) 查找学生 - 输入学号（或姓名），查找该生的出勤情况
 *   4) 删除学生 - 输入学号（或姓名），删除该生的个人信息
 *   5) 统计分数 - 输入学号（或姓名），给出该生的考勤分数
 *   6) 分数排序 - 对学生的考勤分数进行排序并显示
 *   7) 浏览信息 - 输出所有学生的考勤信息
 *   0) 退出系统
 *
 * 数据结构：单向链表
 * 开发语言：C语言
 */
#include "student.h"
#include "ui.h"
#include "list.h"
#include "file_io.h"
#include "student_mgmt.h"
#include "attendance.h"
#include "search.h"

/**
 * 主函数 - 程序入口
 * 启动时加载数据，循环处理菜单，退出时保存数据
 */
int main(void)
{
    Student *head = NULL;  /* 链表头指针，初始为空 */
    int choice;

    /* 启动时从文件加载已有数据 */
    loadData(&head);

    while (1) {  /* 主循环 */
        showMenu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                inputStudent(&head);
                pauseScreen();
                break;

            case 2:
                addAttendance(head);
                pauseScreen();
                break;

            case 3:
                searchStudent(head);
                pauseScreen();
                break;

            case 4:
                deleteStudent(&head);
                pauseScreen();
                break;

            case 5:
                calcScore(head);
                pauseScreen();
                break;

            case 6:
                sortByScore(&head);
                pauseScreen();
                break;

            case 7:
                displayAll(head);
                pauseScreen();
                break;

            case 0:
                printf("\n正在保存数据...\n");
                saveData(head);           /* 退出前保存数据 */
                freeList(head);           /* 释放链表内存 */
                printf("\n感谢使用学生考勤管理系统！再见！\n");
                return 0;

            default:
                printf("无效选择！请输入 0-7 之间的数字。\n");
                pauseScreen();
                break;
        }
    }

    return 0;
}
