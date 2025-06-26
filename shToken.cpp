#include "pch.h"
#include "shToken.h"
#include <ctype.h>

shToken::shToken()
{
	//isStructBrowzingMode = FALSE;
	isExecuting = FALSE;

	long currLabelNum = 10;
	isOptimize = TRUE;
	isProcName = FALSE;
	isStrucName = FALSE;
	isStructVar = FALSE;
	line = 1;

	stackHead = new shLocalVarTable;
	stackTail = new shLocalVarTable;
	stackHead->next = stackTail;
	stackTail->next = stackTail;

	lcReferTable = NULL;

	source = new WCHAR[3000000];
}

int shToken::_getChar()
{
	return source[curPos++];
}

void shToken::setSource(WCHAR* s)
{
	StrCpyW(source, s);
}

int shToken::getToken()
{
	int c = _getChar();
	long long pos = 0;

	StrCpyW(curToken, L"");
	
	while (c == ' ' || c == '\t' || c == '\r' || c == '\n' || c == '\r\n')
	{
		if (c == '\n' || c == '\r\n')
			line++;

		c = _getChar();
	}	

	//character-literal 를 이루는 글자
	if (c == 0xfeff)
		return Unicode_Mark;

	if (c == '\'')
	{
		c = _getChar();

		curToken[pos++] = c;
		curToken[pos] = '\0';

		c = _getChar();

		if (c == '\'')
			return Char_literal;
	}

	if (c=='"' || c == 'L')
	{
		curToken[pos++] = c;
		curToken[pos] = '\0';

		c = _getChar();

		if (curToken[0]=='L' && c != '"')
			putToBack();

		else
		{
			curToken[pos++] = c;
			curToken[pos] = '\0';

			c = _getChar();
			
			while (1)
			{
				if (c == '"')
				{
					curToken[pos++] = c;
					curToken[pos] = '\0';
					
					return WCHAR_literal;
				}

				curToken[pos++] = c;
				curToken[pos] = '\0';

				c = _getChar();
			}
		}
	}
	
	//identifier를 이루는 글자

	if (iswalpha(c) || c == '_')
	{
		curToken[pos++] = c;
		curToken[pos] = '\0';

		c = _getChar();

		while (1)
		{
			if (!iswalnum(c) && c != '_' && c != '@')
			{
				putToBack();

				int index = getKeywordIndex(curToken);
				if (index != -5)
					return index;

				int si = sfunc.lookupFunc(curToken);
				if (si != -5)
					return Tri_func;

				if (StrCmpW(curToken, L"printf") == 0)
					return Print;

				if (StrCmpW(curToken, L"input") == 0)
					return Input;

				if (StrCmpW(curToken, L"scanf") == 0)
					return Scanf;

				if (StrCmpW(curToken, L"WCHAR") == 0)
					return Wchar_t;

				///////////////////////////////////////////////////////////////////

				if (structInfo.findStructInfo(NULL, curToken))
				{
					return StructVar;
				}
				
				return Identifier;
			}

			curToken[pos++] = c;
			curToken[pos] = '\0';

			c = _getChar();
		}

		if (c == '"')
		{
			curToken[pos++] = c;
			curToken[pos] = '\0';

			c = _getChar();

			while (1)
			{
				if (c == '"')
				{
					curToken[pos++] = c;
					curToken[pos] = '\0';

					return WCHAR_literal;
				}

				curToken[pos++] = c;
				curToken[pos] = '\0';

				c = _getChar();
			}		
		}
	}

	//integer-digit를 이루는 글자

	if (iswdigit(c))
	{
		curToken[pos++] = c;
		curToken[pos] = '\0';

		c = _getChar();

		while (1)
		{
			if (!iswdigit(c) && c != 'x' && c != 'X' && c != '.' && towlower(c) != 'a' &&
				towlower(c) != 'b' && towlower(c) != 'c' && towlower(c) != 'd' && towlower(c) != 'e')
			{
				putToBack();

				if (wcstod(curToken, NULL) == 0 && curToken[0] != '0')
				{
					CString error;
					error.Format(L"라인 %d : %s는 올바른 숫자가 아닙니다!!!", line, curToken);
					exit(0);
				}

				if (curToken[0] == '0' && curToken[1] != 'x' && curToken[1] != 'X')
					return Octal_literal;

				else if (curToken[0] == '0' && (curToken[1] == 'x' || curToken[1] == 'X'))
					return Hexa_literal;

				else if (curToken[0] != '0')
					return Decimal_literal;

				return Decimal_literal;
			}

			curToken[pos++] = c;
			curToken[pos] = '\0';

			c = _getChar();
		}
	}

	if (isDelim(c))
	{
		WCHAR re = c;
		int repos = curPos;

		curToken[pos++] = c;
		curToken[pos] = '\0';

		c = _getChar();

		while (1)
		{			
			if (!isDelim(c))
			{
				putToBack();
				
				WCHAR target[10];
				StrCpyW(target, L"");

				int i = findOperator(curToken, target);
				
				if (Get_preproc(target) != -5)
				{
					int len = wcslen(target);
					StrCpyW(curToken, target);

					curPos = repos + len - 1;					
					return Preproc;
				}
			}

			curToken[pos++] = c;
			curToken[pos] = '\0';
						
			c = _getChar();
		}
	}

	curToken[pos++] = c;
	curToken[pos] = '\0';
	
	return c;
}

void shToken::putToBack()
{
	curPos--;
}

int shToken::getKeywordIndex(WCHAR* s)
{
	int i = 0;

	while (1)
	{		
		if (StrCmpW(keyword_string[i], s) == 0)
			return i;

		if (StrCmpW(keyword_string[i], L"\0") == 0)
			break;
		
		i++;
	}

	return -5;
}

BOOL shToken::isLiteral(int t)
{
	if (t == Decimal_literal || t == Octal_literal || t == Hexa_literal || t == WCHAR_literal)
		return TRUE;

	return FALSE;
}

WCHAR shToken::isDelim(WCHAR c)
{
	return (WCHAR)StrChrW(L".+-^/%=;(*),'""!<>&` @#$\\:?[/]{|}", c);
}

int shToken::Get_preproc(WCHAR* s)
{
	int i = 1;

	while (1)
	{
		if (wcscmp(preprocessing_op_or_punc[i], s) == 0)
			return 100;

		if (wcscmp(preprocessing_op_or_punc[i], L"\0") == 0)
			break;

		i++;
	}

	return -5;
}

int shToken::Get_assign_operator(WCHAR* s)
{
	int i = 0;

	while (1)
	{
		if (StrCmpW(assign_op[i], s) == 0)
			return i;

		if (StrCmpW(assign_op[i], L"\0") == 0)
			break;

		i++;
	}

	return -5;
}

int shToken::Get_unary_operator(WCHAR* s)
{
	int i = 0;

	while (1)
	{
		if (StrCmpW(unary_op[i], s) == 0)
			return i;

		if (StrCmpW(unary_op[i], L"\0") == 0)
			break;

		i++;
	}

	return -5;
}

void shToken::deleteRecentLCVarStackTable()
{
	shLocalVarTable* s;
	shLocalVarTable* p;

	p = stackHead;
	s = p->next;

	if (s != stackTail)
	{
		p->next = s->next;
		delete s;
	}
}

shLocalVarTable* shToken::insertLCVarStackTable()
{
	shLocalVarTable* s;
	s = new shLocalVarTable;

	if (isExecuting)
		s->szBuff = new BYTE[100000];

	s->next = stackHead->next;
	stackHead->next = s;

	StrCpyW(s->currBreakPoint, BreakPoint);
	StrCpyW(s->currContinuePoint, ContinuePoint);

	return s;
}

void shToken::putLCVarStack(LocalVarCont* vc)
{
	CString s = vc->name;

	if (s.IsEmpty())
		return;

	if (findLetConstVarStack(TRUE, vc->name))
	{
		CString error;
		error.Format(L"%d : %s 변수가 중복되어 있습니다!!!", line, vc->name);
		AfxMessageBox(error);
		exit(0);
	}
	
	stackHead->next->insertVar(vc);
	//stackHead->next->szVarPos++;
}

LocalVarCont* shToken::findLetConstVarStack(BOOL bGroup, WCHAR* name)
{
	CString r = name;

	if (r.IsEmpty())
		return NULL;

	if (stackHead->next == stackTail)
	{
		CString error;
		error.Format(L"변수는 범위안에서 선언되어야 합니다!!!");
		AfxMessageBox(error);

		exit(0);
	}

	if (bGroup)
		return stackHead->next->findVar(name);
	
	shLocalVarTable* t = stackHead->next;

	while (t != stackTail)
	{
		LocalVarCont* s = t->findVar(name);

		if (s)	
			return s;

		t = t->next;
	}

	return NULL;
}

void shToken::putBack()
{
	WCHAR* t = curToken;

	while (*t++)
		curPos--;
}

int shToken::findOperator(WCHAR* s, WCHAR* target)
{
	WCHAR temp[100];
	StrCpyW(temp, s);
	
	int len = wcslen(temp) - 1;
	
	while (len >= 0)
	{		
		if (Get_preproc(temp) == 100)
		{
			StrCpyW(target, temp);
			return len;
		}
		
		temp[len] = NULL;

		len--;
	}

	return -5;
}

CString shToken::newLabel()
{
	CString label;

	if (isOptimize)
		label.Format(L"_%d", currLabelNum++);

	else
		label.Format(L"%s%s%c%c%d", currClass, currFunc, toupper(currCond[0]), currCond[1], currLabelNum++);

	return label;
}

WCHAR* shToken::findBreakPoint()
{
	shLocalVarTable* s = stackHead->next;

	while (s != stackTail)
	{
		if (StrCmpW(s->currBreakPoint, L"") != 0)
			return s->currBreakPoint;

		s = s->next;
	}

	return NULL;
}

WCHAR* shToken::findContinuePoint()
{
	shLocalVarTable* s = stackHead->next;

	while (s != stackTail)
	{
		if (StrCmpW(s->currContinuePoint, L"") != 0)
			return s->currContinuePoint;

		s = s->next;
	}

	return NULL;
}

void shToken::checkCPPStyleComment()
{
	while (1)
	{
		if (source[curPos] == '\r' || source[curPos] == '\n' || source[curPos] == '\r\n')
		{
			line++;
			break;
		}

		curPos++;
	}

	lookahead = getToken();
}

void shToken::checkCStyleComment()
{
	if (StrCmpW(curToken, L"/*") == 0)
	{
		while (1)
		{
			if (source[curPos] == '*')
			{
				if (source[curPos + 1] == '/')
					break;

				else
					continue;
			}

			curPos++;
		}

//		WCHAR* p = &tok.source[tok.curPos];
		lookahead = getToken();
	}
}

shLocalVarTable* shToken::findLetConstVarStackTable(WCHAR* name)
{
	if (stackHead->next == stackTail)
		return NULL;

	shLocalVarTable* t = stackHead->next;

	while (t != stackTail)
	{
		LocalVarCont* s = t->findVar(name);
		////////////////////////////////////////////////////////////////////////////////////////////////////////
		if (s)
			return t;

		t = t->next;
	}

	return NULL;
}

