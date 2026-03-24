#include <stdio.h>
#include "menu.h"
int main()
{
	int choice = -1;
	printf("欢迎进入计费管理系统\n");
	printf("\n");
	do {
		outputMenu();
		scanf_s("%d", &choice);
		int c;
		while ((c = getchar()) != '\n' && c != EOF);
		switch (choice) {
		    case 1: {
	    		add();
	    	}break;
	    	case 2: {
	    		query();
	    	}break;
		    case 3: {
		    	printf("上机\n");
		    }break;
		    case 4: {
		    	printf("下机\n");
		    }break;
	    	case 5: {
	    		printf("充值\n");
	    	}break;
	    	case 6: {
		    	printf("退费\n");
	    	}break;
	    	case 7: {
		    	printf("查询统计\n");
	    	}break;
		    case 8: {
		    	printf("注销卡\n");
		    }break;
		    case 0: {
		    	exitApp();
		    }break;
		    default: {
		    	printf("您输入的菜单项序号错误\n");
	    	}break;
		}
	} while (choice != 0);
	return 0;
}