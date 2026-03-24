#ifndef CARD_SERVICE_H
#define CARD_SERVICE_H
#include "model.h"
int addCard(Card card);
Card* queryCard(char* aName);
void releaseCardList();
Card* queryCards(const char* pName, int* pIndex);
#endif