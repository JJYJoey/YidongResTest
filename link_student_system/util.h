#ifndef UTIL_H

#define UTIL_H

//学生结构体--定义学生数据类型
typedef struct Student{
	int stuNum;//学号
	char name[10];//姓名 9字符+\0
	char sex;//性别 M男性 F女性
	float score;//float 浮点型 小数
	struct Student *pNext;//指向下一个学生的指针，存储下一个学生的地址
} Student;

//1.函数声明
void show_menu(void);

//成绩录入
void input_score(void);

//成绩打印
void print_score(void);

//成绩查看
void search_score(void);

//成绩修改
void modify_score(void);

//成绩保存
void save_score(void);

//成绩删除
void delete_score(void);

#endif