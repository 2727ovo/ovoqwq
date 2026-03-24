#include "model.h"
#include "card_service.h"
#include "global.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

Card aCard[50];
int nCount = 0; 

lpCardNode cardList = NULL;

int initCardList() {
    lpCardNode head = (lpCardNode)malloc(sizeof(CardNode));
    if (head != NULL) {
        head->next = NULL;
        cardList = head;
        return TRUE;
    }
    return FALSE;
}

int addCard(Card card) {
    lpCardNode cur = NULL;
    if (cardList == NULL) {
        if (!initCardList()) {
            return FALSE;
        }
    }
    cur = (lpCardNode)malloc(sizeof(CardNode));
    if (cur != NULL) {
        cur->data = card;
        cur->next = NULL;
        lpCardNode tail = cardList;
        if (tail == NULL) {
            free(cur);
            return FALSE;
        }
        while (tail->next != NULL) {
            tail = tail->next;
        }
        tail->next = cur;
        return TRUE;
    }
    return FALSE;
}

void releaseCardList() {
    lpCardNode cur = cardList;
    lpCardNode tmp = NULL;
    while (cur != NULL) {
        tmp = cur->next;
        free(cur);
        cur = tmp;
    }
    cardList = NULL;
}

Card* queryCard(const char* aName) {
    lpCardNode cur = NULL;
    if (cardList != NULL) {
        cur = cardList->next;
        while (cur != NULL) {
            if (strcmp(cur->data.aName, aName) == 0) {
                return &cur->data;
            }
            cur = cur->next;
        }
    }
    return NULL;
}

Card* queryCards(const char* pName, int* pIndex) {
    lpCardNode cur = NULL;
    Card* pCard = NULL;
    int count = 0;

    if (pIndex == NULL) {
        return NULL;
    }
    *pIndex = 0;

    if (cardList == NULL) {
        return NULL;
    }

    pCard = (Card*)malloc(sizeof(Card));
    if (pCard == NULL) {
        return NULL;
    }

    cur = cardList->next;
    while (cur != NULL) {
        if (strstr(cur->data.aName, pName) != NULL) {
            pCard[count] = cur->data;
            count++;

            Card* tmp = (Card*)realloc(pCard, sizeof(Card) * (count + 1));
            if (tmp == NULL) {
                free(pCard);
                *pIndex = 0;
                return NULL;
            }
            pCard = tmp;
        }
        cur = cur->next;
    }

    if (count == 0) {
        free(pCard);
        *pIndex = 0;
        return NULL;
    }

    *pIndex = count;
    return pCard;
}