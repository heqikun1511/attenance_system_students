/**
 * ui.h - 界面辅助模块头文件
 * 提供菜单显示、表格打印、屏幕暂停等UI功能
 */

#ifndef UI_H
#define UI_H

#include "student.h"

/* 显示系统主菜单 */
void showMenu(void);

/* 打印表格分隔线 */
void printSeparator(void);

/* 打印表格表头 */
void printHeader(void);

/* 打印单个学生信息 */
void printStudent(Student *stu);

/* 暂停屏幕，按任意键继续 */
void pauseScreen(void);

#endif /* UI_H */
