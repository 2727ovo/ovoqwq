#include"menu.h"
#include"model.h"
#include"card_service.h"
#include"tool.h"
#include<stdio.h>
#include<time.h>

void outputMenu(void) {
    printf("\n");
    printf("----------菜单----------\n");
    printf("1.添加卡\n");
    printf("2.查询卡\n");
    printf("3.上机\n");
    printf("4.下机\n");
    printf("5.充值\n");
    printf("6.退费\n");
    printf("7.查询统计\n");
    printf("8.注销卡\n");
    printf("0.退出\n");

    printf("请选择菜单项编号(0-8):");
}

int getSize(const char* pInfo);
void copy(const char aInput[], char aOutput[], int nSize);

void add() {
    struct Card card = { 0 };
    char aName[32] = { '\0' };
    char aPwd[20] = { '\0' };
    int nNameSize = 0;
    int nPwdSize = 0;

    printf("----------添加卡----------\n");
    printf("请输入卡号(长度为1-18位)：");
    scanf_s("%s", aName, (int)sizeof(aName));
    printf("请输入密码(长度为1-8位)：");
    scanf_s("%s", aPwd,(int)sizeof(aPwd));

    //判断卡号或密码长度
    nNameSize = getSize(aName);
    nPwdSize = getSize(aPwd);
    if (nNameSize > 18 || nPwdSize > 8) {
        printf("卡号或者密码超过规定长度");
        return;
    }

	copy(aName, card.aName, sizeof(card.aName));
	copy(aPwd, card.aPwd, sizeof(card.aPwd));

    printf("请输入开卡金额(RMB)：");
    scanf_s("%f", &card.fBalance);
    strncpy(card.aName, aName, sizeof(card.aName) - 1);
    card.aName[sizeof(card.aName) - 1] = '\0';
    strncpy(card.aPwd, aPwd, sizeof(card.aPwd) - 1);
    card.aPwd[sizeof(card.aPwd) - 1] = '\0';

    card.fTotalUse = card.fBalance;
    card.nUseCount = 0;
    card.nStatus = 0;
    card.nDel = 0;
    card.tStart = card.tEnd = card.tLast = time(NULL);

    addCard(card);

    printf("添加卡信息成功!\n");
}

int getSize(const char* pInfo) {
    int nSize = 0;
    while (*(pInfo + nSize) != '\0') {
        nSize++;
    }
    return nSize;
}

void copy(const char aInput[], char aOutput[], int nSize) {
    int i = 0;
    for (i = 0; i < nSize && aInput[i] != '\0'; i++) {
        aOutput[i] = aInput[i];
    }
    aOutput[nSize - 1] = '\0';
}

void query() {
    char aName[19] = { 0 };
	char aTime[20] = { 0 };
    Card* pCard = NULL;
    int nIndex = 0;
    int i = 0;

    printf("----------查询卡----------\n");
    printf("请输入查询的卡号:");
    if (scanf_s("%18s", aName, (unsigned)sizeof(aName)) != 1) {
        printf("读取卡号失败或输入无效\n");
        return;
    }

    pCard = queryCards(aName,&nIndex);
    if (pCard == NULL||nIndex == 0) {
        printf("未找到该卡号\n");
        return;
    }
    else {
        for (i = 0; i < nIndex; i++) {
            timeToString((pCard+i)->tLast, aTime);

            printf("查询到的卡信息如下\n");
            printf("卡号\t卡状态\t余额\t累计使用\t使用次数\t上次使用时间\n");
            printf("%s\t%d\t%0.1f\t%0.1f\t\t%d\t\t%s\n",
                pCard[i].aName,
                pCard[i].nStatus,
                pCard[i].fBalance,
                pCard[i].fTotalUse,
                pCard[i].nUseCount,
                aTime);
        }
    }
}

void exitApp() {
    releaseCardList();
}