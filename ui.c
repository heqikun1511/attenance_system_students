/**
 * ui.c - 界面辅助模块实现
 * 实现菜单显示、表格打印、屏幕暂停等UI功能
 */

#include "student.h"
#include "ui.h"

/* 显示系统主菜单 */
void showMenu(void)
{
    system("clear"); 

    printf("╔══════════════════════════════════════════╗\n");
    printf("║                                        ║\n");
    printf("║         学 生 考 勤 管 理 系 统          ║\n");
    printf("║                                        ║\n");
    printf("╠══════════════════════════════════════════╣\n");
    printf("║                                        ║\n");
    printf("║  1. 信息录入       2. 添加出勤情况      ║\n");
    printf("║  3. 查找学生       4. 删除学生          ║\n");
    printf("║  5. 统计考勤分数   6. 考勤分数排序      ║\n");
    printf("║  7. 浏览全部信息   0. 退出系统          ║\n");
    printf("║                                        ║\n");
    printf("╚══════════════════════════════════════════╝\n");
    printf("请选择功能 (0-7): ");
}

/* 打印表格分隔线 */
void printSeparator(void)
{
    printf("+------------+-------------------+--------+--------+--------+--------+--------+--------+--------+\n");
}

/* 打印表格表头 */
void printHeader(void)
{
    printSeparator();
    printf("| %-10s | %-17s | %-6s | %-6s | %-6s | %-6s | %-6s | %-6s | %-6s |\n",
           "学号", "姓名", "性别", "总课时", "出勤", "迟到", "缺勤", "请假", "分数");
    printSeparator();
}

/* 打印单个学生信息 */
void printStudent(Student *stu)
{
    printf("| %-10s | %-17s | %-6s | %-6d | %-6d | %-6d | %-6d | %-6d | %-6.1f |\n",
           stu->id, stu->name, stu->gender,
           stu->attend.total_classes,
           stu->attend.attend_count,
           stu->attend.late_count,
           stu->attend.absent_count,
           stu->attend.leave_count,
           stu->attend.score);
}

/* 暂停屏幕 */
void pauseScreen(void)
{
    int c;
    printf("\n按任意键继续...");
    /* 清空输入缓冲区中的残留字符 */
    while ((c = getchar()) != '\n' && c != EOF);
    /* 等待用户按键 */
    getchar();
    printf("\n");
}
