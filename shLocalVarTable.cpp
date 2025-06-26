#include "pch.h"
#include "shLocalVarTable.h"



/////////////////////////////////////////////////////////////////////////

shLocalVarTable::shLocalVarTable()
{
	head = new LocalVarCont;
	tail = new LocalVarCont;
	head->next = tail;
	tail->next = tail;

	szBuffPos = 0;
//	szVarPos = 0;

//	szBuff = new BYTE[1000];
//	memset(szVarBuff, 0, 1000);
	preCurPos = 0;

	StrCpyW(currBreakPoint, L"");
	StrCpyW(currContinuePoint, L"");
}

void shLocalVarTable::insertVar(LocalVarCont* va)
{
	LocalVarCont* t = head;
	LocalVarCont* s = va;

	s->next = t->next;
	t->next = s;
}

LocalVarCont* shLocalVarTable::findVar(WCHAR* na)
{
	CString pvar = na;
	CString pvarStruct = na;

	if (pvar.IsEmpty())
		return NULL;

	if (!this)
		return NULL;	
	
	if (pvarStruct.Find(L"@") != -1)
		pvarStruct.Delete(pvarStruct.Find(L"@") + 1, 200);

	pvar = pvarStruct;

	if (pvar.Find(L"_") != -1)
		pvar.Delete(pvar.Find(L"_") + 1, 200);
	
	LocalVarCont* s = head->next;
	
	while (s != tail)
	{
		//if (wcsncmp(na, s->name, wcslen(s->name)) == 0)
		//{
		//	if (StrCmpW(s->type, L"func") == 0)
		//		return s;
		//}

		if (wcscmp(s->name, na) == 0)
			return s;

		//if (wcsncmp(s->name, na, wcslen(na)) == 0)
		//	return s;

		if (wcsncmp(s->name, pvar, pvar.GetLength()-1) == 0)
			return s;

		///////////////////////////////////////////////////////////////

		//if (wcsncmp(s->name, pvarStruct, pvarStruct.GetLength()-1) == 0)
		//	return s;

		s = s->next;
	}
	
	return NULL;
}

