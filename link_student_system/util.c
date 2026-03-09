#include <stdio.h>
#include "util.h"

//学生变量
//struct Student stu;

//1.头节点--开始初始化链表
Student *head = NULL;

//2.函数定义
void show_menu(void) {
	printf("----------------------------------\n");
	printf("1、学生成绩录入\n");
	printf("2、学生成绩修改\n");
	printf("3、学生成绩删除\n");
	printf("4、学生成绩查询\n");
	printf("5、学生成绩打印\n");
	printf("6、学生成绩保存\n");
	printf("7、学生成绩读取\n");
	printf("8、学生成绩排序\n");
	printf("0、退        出\n");

	//	1.提示用户输入序号
	printf("请输入您的选择（0-5）\n");

	printf("---------------------------------\n");
}

//成绩录入
void input_score(void) {

//	1.动态分配开辟一个学生空间存储学生数据
	Student *newNode = (Student*)malloc(sizeof(Student));

//	2.键盘录入
	printf("请输入学生的学号、姓名、性别（M/F）、成绩:(以空格或换行隔开)\n");
	scanf("%d %s %c %f", &newNode->stuNum, newNode->name, &newNode->sex, &newNode->score);
	newNode->pNext = NULL;

//	3.插入链表
	// 3.按学号升序插入
	if (head == NULL || newNode->stuNum < head->stuNum) {
		//3.1没有学生或新学生学号比第一个学生小时
		newNode->pNext = head;
		head = newNode;
	} else {//从第二个学生开始判断

		Student *p = head;
//		跳过头节点，只要下一个节点存在，且下一个节点的学号还比新节点小，就跳过
		while (p->pNext != NULL && p->pNext->stuNum < newNode->stuNum) {
			p = p->pNext;
		}
		newNode->pNext = p->pNext;// 新节点指向 p 的后继
		p->pNext = newNode;// p 的后继指向新节点，完成插入
	}

	printf("录入学生成绩成功\n");

}

//成绩打印
void print_score(void) {

	Student *p = head;

	if(p == NULL) {
		printf("暂无学生数据！\n");
		return;
	}

	printf("学号\t\t姓名\t性别\t成绩\n");

	while(p != NULL) {

		printf("%-16d%-8s%-8c%-8.2f\n", p->stuNum, p->name, p->sex, p->score);

		p = p->pNext;
	}

}

//成绩查看
void search_score(void) {

//	1.判断有无学生
	if (head == NULL) {
		printf("系统中无学生数据！\n");
		return;
	}
//	2.录入学号id
	printf("请输入要查找的学生学号：");
	int id;
	scanf("%d", &id);

//	3.根据id查找
	Student *p = head;

//	3.1 找到，输出
	while (p != NULL) {//学生存在
		if (p->stuNum == id) {//当前学生学号与输入的id一致

			// 找到则打印学生信息
			printf("\n查找结果：\n");
			printf("学号\t\t姓名\t性别\t成绩\n");
			printf("%-8d%-8s%-8c%-8.2f\n", p->stuNum, p->name, p->sex, p->score);
			return;
		}
		p = p->pNext;
	}
//	3.2 没找到，提示
	printf("学号为%d的学生不存在！\n",id);
}

//成绩修改
void modify_score(void) {
	//	1.判断有无学生
	if (head == NULL) {
		printf("系统中无学生数据！\n");
		return;
	}
//	2.录入学号id
	printf("请输入要修改成绩的学生学号：");
	int id;
	scanf("%d", &id);

//	3.根据id查找
	Student *p = head;

//	3.1 找到，输出
	while (p != NULL) {//学生存在
		if (p->stuNum == id) {//当前学生学号与输入的id一致

			// 找到则修改
			printf("当前成绩：%.2f\n", p->score);
			printf("请输入新的成绩：");
			float newScore;
			scanf("%f", &newScore);
			p->score = newScore;
			printf("成绩已更新为：%.2f\n", newScore);
			return;

		}
		p = p->pNext;
	}
//	3.2 没找到，提示
	printf("学号为%d的学生不存在！\n",id);

}

//成绩保存
void save_score(void) {

	//	1.判断有无学生
	if (head == NULL) {
		printf("系统中无学生数据！\n");
		return;
	}

	// 1. 打开文件（使用文本模式 "w"）
	FILE *fp = fopen("d:\\link_two.txt", "w");
	if (fp == NULL) {
		printf("文件打开失败！\n");
		return;
	}

//	3.写入文件
	Student *p = head;
	while (p != NULL) {
		fprintf(fp, "%d,%s,%c,%.2f\n",p->stuNum,p->name,p->sex,p->score);
		p = p->pNext;//下一个学生
	}

	// 3. 关闭文件
	fclose(fp);
	printf("数据保存成功！\n");


}

//成绩删除
void delete_score(void) {
	//	1.判断有无学生
	if (head == NULL) {
		printf("系统中无学生数据！\n");
		return;
	}

	//	2.录入学号id
	printf("请输入要删除成绩的学生学号：");
	int id;
	scanf("%d", &id);
	int found = 0;//没有进行删除学生操作

//	3.删除
//	3.1要删除的数据在链表的第1个位置--删除多少个重复的
	while (head != NULL && head->stuNum == id) {
		head = head->pNext; 
		found = 1;//已进行了删除操作
		printf("删除成功！\n");
	}

//	3.2删除的学生在链表第1个位置以外
	Student *p = head;
	while (p != NULL && p->pNext != NULL) {//当前节点 p 非空且存在下一个节点
		if (p->pNext->stuNum == id) {//从第2个学生开始判断
//			删除
			p->pNext = 	p->pNext ->pNext;
			found = 1;//已进行了删除操作
			printf("删除成功！\n");
		}
		p = p->pNext;//跳过，判断下一个学生
	}


//	4.提示错误消息
	if (found == 0) {
		printf("未找到学号为%d的学生\n", id);
	}

}


