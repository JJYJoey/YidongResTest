#include <stdio.h>
#include "util.h"


int main(int argc, char** argv) {

	int choice = -1;

	printf("*********学生成绩管理修改测试系统*********\n");

	while(choice != 0) {
//		3.函数的调用
		show_menu();

		//	2.获取用户输入的序号

		scanf("%d",&choice);

		//	printf("你选择的是%d",choice);//测试

		//	3.判断用户选择
		switch(choice) {
			case 1 :
				printf("正在使用：学生成绩录入\n");
				input_score();
				break;
			case 2 :
				printf("正在使用：学生成绩修改\n");
				modify_score();

				break;
			case 3 :
				printf("正在使用：学生成绩删除\n");
				delete_score();
				break;
			case 4 :
				printf("正在使用：学生成绩查询\n");
				search_score();
				break;
			case 5 :
				printf("正在使用：学生成绩打印\n");
				print_score();
				break;
			case 6 :
				printf("正在使用：学生成绩保存\n");
				save_score();
				break;
			case 7 :
				printf("正在使用：学生成绩读取\n");

				break;
			case 8 :
				printf("正在使用：学生成绩排序\n");

				break;
			case 0 :
				printf("0、退出\n");
				break;
			default:
				printf("输入有误，请重新输入\n");
				break;
		}
	}

	return 0;
}