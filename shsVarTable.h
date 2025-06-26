#pragma once

#define BUFSIZE 100

class VarCont
{
public:
	WCHAR type[BUFSIZE];
	WCHAR name[BUFSIZE];
	
	WCHAR data[255];
	double number;
	
	VarCont* member;

	VarCont* next;
};

class shsVarTable
{
public:
	VarCont* head;
	VarCont* tail;

	shsVarTable* next;

public:
	void insertVar(VarCont* va);
	shsVarTable();
	VarCont* findVar(WCHAR* na);
};
