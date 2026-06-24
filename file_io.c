/**
 * file_io.c - 文件读写模块实现
 * 以二进制格式保存/加载学生数据，实现数据持久化
 *
 * 文件格式：
 *   先写入学生数量（int），再依次写入每个 Student 节点的
 *   全部数据（不包括next指针），读取时重建链表。
 */

#include "student.h"
#include "file_io.h"
#include "list.h"

/**
 * 保存所有学生数据到文件
 * 以二进制方式写入 students.dat
 */
int saveData(Student *head)
{
    FILE *fp;
    int count = 0;
    Student *p = head;

    /* 统计学生数量 */
    while (p != NULL) {
        count++;
        p = p->next;
    }

    fp = fopen(DATA_FILE, "wb");
    if (fp == NULL) {
        printf("错误：无法打开文件 %s 进行写入！\n", DATA_FILE);
        return 0;
    }

    /* 先写入学生总数 */
    fwrite(&count, sizeof(int), 1, fp);

    /* 逐个写入学生数据（不保存next指针） */
    p = head;
    while (p != NULL) {
        /* 写入学号 */
        fwrite(p->id, sizeof(char), ID_LEN, fp);
        /* 写入姓名 */
        fwrite(p->name, sizeof(char), NAME_LEN, fp);
        /* 写入性别 */
        fwrite(p->gender, sizeof(char), GENDER_LEN, fp);
        /* 写入出勤数据 */
        fwrite(&(p->attend), sizeof(Attendance), 1, fp);

        p = p->next;
    }

    fclose(fp);
    printf("✓ 数据已保存到 %s（共 %d 条记录）\n", DATA_FILE, count);
    return 1;
}

/**
 * 从文件加载学生数据到链表
 * 从 students.dat 读取并重建链表
 */
int loadData(Student **head)
{
    FILE *fp;
    int count, i;
    Student *newNode;

    fp = fopen(DATA_FILE, "rb");
    if (fp == NULL) {
        /* 文件不存在不是错误，首次使用无数据 */
        return 0;
    }

    /* 读取学生总数 */
    if (fread(&count, sizeof(int), 1, fp) != 1) {
        fclose(fp);
        return 0;
    }

    if (count <= 0) {
        fclose(fp);
        return 0;
    }

    /* 逐个读取学生数据并重建链表 */
    for (i = 0; i < count; i++) {
        newNode = createNode();
        if (newNode == NULL) {
            fclose(fp);
            return 0; 
        }

        /* 读取学号 */
        fread(newNode->id, sizeof(char), ID_LEN, fp);
        /* 读取姓名 */
        fread(newNode->name, sizeof(char), NAME_LEN, fp);
        /* 读取性别 */
        fread(newNode->gender, sizeof(char), GENDER_LEN, fp);
        /* 读取出勤数据 */
        fread(&(newNode->attend), sizeof(Attendance), 1, fp);

        /* 按学号顺序插入链表 */
        insertNode(head, newNode);
    }

    fclose(fp);
    printf("✓ 已从 %s 加载 %d 条学生记录\n", DATA_FILE, count);
    return 1;
}
