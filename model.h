#ifndef MODEL_H
#define MODEL_H

#include <time.h>
typedef struct Card {
	char aName[18];
	char aPwd[8];
	//卡号 密码

	int nStatus;
	float fTotalUse;
	int nUseCount;
	float fBalance;
	int nDel;
	//状态 累计金额 使用次数 余额 删除标记

	time_t tStart;
	time_t tEnd;
	time_t tLast;
	//开卡时间 截止时间 最后使用时间
}Card;

typedef struct CardNode {
	Card data;
	struct CardNode* next;
}CardNode, *lpCardNode;

#endif