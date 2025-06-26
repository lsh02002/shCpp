#pragma once
#include "shSinsFunc.h"
#include "Tree.h"

enum keyword {
	And, And_eq, Asm, Auto, Bitand, Bitor, Bool, Break, Case, Catch, Char, Class, Compl, Const, Const_cast, Continue,
	Default, Delete, Do, Double, Dynamic_cast, Else, Enum, Explicit, Export, Extern, False, Float, For, Friend, Goto, If, Inline,
	Int, Long, Mutable, Namespace, New, Not, Not_eq, Operator, Or, Or_eq, Private, Protected, Public, Register, Reinterpret_cast,
	Return, Short, Signed, Sizeof, Static, Static_cast, Struct, Switch, Template, This, Throw, True, Try, Typedef, Typeid, Typename,
	Union, Unsigned, Using, Virtual, Void, Volatile, Wchar_t, While, Xor, Xor_eq
};

enum lexic { Identifier = 1000, Decimal_literal, Octal_literal, Hexa_literal, Char_literal, WCHAR_literal, Preproc, Assign_operator, Unary_operator, Tri_func, Print, Input, Scanf, CStyle_Comment, CPPStyle_Comment, Unicode_Mark, StructVar };

class shToken
{
protected:
	
public:
	WCHAR keyword_string[80][20] = { L"and", L"and_eq", L"asm", L"auto", L"bitand", L"bitor", L"bool", L"break", L"case", L"catch", L"char",
	L"class", L"compl", L"const", L"const_cast", L"continue", L"default", L"delete", L"do", L"double", L"dynamic_cast", L"else", L"enum",
	L"explicit", L"export", L"extern", L"false", L"float", L"for", L"friend", L"goto", L"if", L"inline", L"int", L"long", L"mutable",
	L"namespace", L"new", L"not", L"not_eq", L"operator", L"or", L"or_eq", L"private", L"protected", L"public", L"register", L"reinterpret_cast",
	L"return", L"short", L"signed", L"sizeof", L"static", L"static_cast", L"struct", L"switch", L"template", L"this", L"throw", L"true", L"try",
	L"typedef", L"typeid", L"typename", L"union", L"unsigned", L"using", L"virtual", L"void", L"volatile", L"wchar_t", L"while", L"xor", L"xor_eq" };

	WCHAR preprocessing_op_or_punc[150][10] = { L"$$", L"//", L"/*", L"*/", L"{", L"}", L"[", L"]", L"#", L"##", L"(", L")", L"<:", L":>", L"<%", L"%>", L"%:%:",
	L"%:", L";", L":", L"?", L"::", L".", L".*", L"+", L"-", L"*", L"/", L"%", L"^", L"&", L"l", L"~", L"!", L"=", L"<", L">", L"+=",
	L"-=", L"*=", L"/=", L"%=", L"^=", L"&=", L"|=", L"<<=", L">>=", L"<<", L">>", L"==", L"!=", L"<=", L">=", L"&&", L"||", L"++", L"--", L",",
	L"->", L"->*", L"...", L"new", L"delete", L"and", L"and_eq", L"bitand", L"bitor", L"compl", L"not", L"or", L"not_eq", L"xor", L"or_eq", L"xor_eq", L"$", L"@", L"`"};

	WCHAR assign_op[15][10] = { L"=", L"*=", L"/=", L"%=", L"+=", L"-=", L">>=", L"<<=", L"&=", L"^=", L"l=" };
	WCHAR unary_op[10][10] = { L"*", L"&", L"+", L"-", L"!", L"~"};

public:
	Node<LocalVarCont>* lcReferTable;

	BOOL isExecuting;

	BOOL isStrucName;
	BOOL isProcName;
	BOOL isConst;
	BOOL isStatic;
	BOOL isStructVar;

	WCHAR currDeclVName[BUFSIZE];
	WCHAR currVar[BUFSIZE];

	Tree<LocalVarCont> structInfo;
	
	shsVarTable vtable;

	shLocalVarTable* stackHead;
	shLocalVarTable* stackTail;

	WCHAR* source;
	long long curPos;

	WCHAR curToken[BUFSIZE];
	int lookahead;
	int line;
	BOOL isOptimize;
	int currLabelNum;

	shSinsFunc sfunc;	
	void checkCPPStyleComment();
	shLocalVarTable* findLetConstVarStackTable(WCHAR* name);
	shToken();
	void checkCStyleComment();
	CString newLabel();
	int findOperator(WCHAR* s, WCHAR* target);
	void putBack();
	int _getChar();
	void setSource(WCHAR* s);
	int getToken();
	void putToBack();
	int getKeywordIndex(WCHAR* s);
	BOOL isLiteral(int t);

	WCHAR isDelim(WCHAR c);
	int Get_preproc(WCHAR* s);
	int Get_assign_operator(WCHAR* s);
	int Get_unary_operator(WCHAR* s);

	void deleteRecentLCVarStackTable();
	shLocalVarTable* insertLCVarStackTable();
	void putLCVarStack(LocalVarCont* vc);
	LocalVarCont* findLetConstVarStack(BOOL bGroup, WCHAR* name);
	WCHAR* findBreakPoint();
	WCHAR* findContinuePoint();
	void deleteVarIter();

public:
	WCHAR currClass[BUFSIZE];
	WCHAR currFunc[BUFSIZE];
	WCHAR currCond[BUFSIZE];
	WCHAR currType[BUFSIZE];

	WCHAR ContinuePoint[BUFSIZE];
	WCHAR BreakPoint[BUFSIZE];
};