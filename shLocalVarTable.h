#pragma once
#include "shsVarTable.h"

class LocalVarCont
{
public:
	BOOL isConst;
	WCHAR type[BUFSIZE];
	WCHAR name[BUFSIZE];

	int dimPos;
	int dimLimit;
	int ptr;

	double resul;

	LocalVarCont* next;
};

class shLocalVarTable
{
public:
	LocalVarCont* head;
	LocalVarCont* tail;

	BYTE* szBuff;
	int szBuffPos;

	WCHAR currFuncName[255];

	WCHAR currBreakPoint[BUFSIZE];
	WCHAR currContinuePoint[BUFSIZE];

	shLocalVarTable* next;

	CString ifInfo;

	int preCurPos;

public:
	shLocalVarTable();
	void insertVar(LocalVarCont* va);
	LocalVarCont* findVar(WCHAR* na);
};
