#include "pch.h"
#include "shExpr.h"
#include <math.h>

shExpr::shExpr()
{
	procName.Empty();
	addNumber = 10;
	bvoidMainFunc = FALSE;
}

void shExpr::match(int t)
{
	if (tok.lookahead == t)
		tok.lookahead = tok.getToken();
	
	else
	{
		CString error;
		error.Format(L"라인 %d : 토큰 %s는 잘못된 토큰 입니다!!!", tok.line, tok.curToken);
		AfxMessageBox(error);

		exit(1);
	}
}

CString shExpr::primaryExpr(double* result)
{
	CString s;
	CString inp;

	/////////////////////////////////////////////////////////////////////
	// 특수한 토큰 에러!!!
	if (StrCmpW(tok.curToken, L";") == 0)
	{
		CString error;
		error.Format(L"라인 %d : %s 토큰 에러입니다!!!", tok.line, L";");
		AfxMessageBox(error);

		exit(0);
	}

	else if (StrCmpW(tok.curToken, L".") == 0)
	{
		CString error;
		error.Format(L"라인 %d : %s 토큰 에러입니다!!!", tok.line, L".");
		AfxMessageBox(error);

		exit(0);
	}

	else if (StrCmpW(tok.curToken, L"[") == 0)
	{
		CString error;
		error.Format(L"라인 %d : %s 토큰 에러입니다!!!", tok.line, L"[");
		AfxMessageBox(error);

		exit(0);
	}

	///////////////////////////////////////////////////////////////////////
	//임시로 설정 됨
	else if (StrCmpW(tok.curToken, L"#") == 0)
	{
		CString error;
		error.Format(L"라인 %d : %s 토큰 에러입니다!!!", tok.line, L"#");
		AfxMessageBox(error);

		exit(0);
	}

	else if (StrCmpW(tok.curToken, L")") == 0)
	{		
		CString error;
		error.Format(L"라인 %d : %s 토큰 앞에 %s 앞쪽 토큰이 없습니다!!!", tok.line, L")", L"(");
		AfxMessageBox(error);

		exit(0);
	}

	else if (StrCmpW(tok.curToken, L"]") == 0)
	{
		CString error;
		error.Format(L"라인 %d : %s 토큰 앞에 %s 앞쪽 토큰이 없습니다!!!", tok.line, L"]", L"[");
		AfxMessageBox(error);

		exit(0);
	}

	else if(StrCmpW(tok.curToken, L"}") == 0)
	{
		CString error;
		error.Format(L"라인 %d : %s 토큰 앞에 %s 앞쪽 토큰이 없습니다!!!", tok.line, L"}", L"{");
		AfxMessageBox(error);

		exit(0);
	}

	else if (StrCmpW(tok.curToken, L"*/") == 0)
	{
		CString error;
		error.Format(L"라인 %d : %s 토큰 앞에 %s 앞쪽 토큰이 없습니다!!!", tok.line, L"*/", L"/*");
		AfxMessageBox(error);

		exit(0);
	}
	/////////////////////////////////////////////////////////////////////
	
	else if (StrCmpW(tok.curToken, L"(")==0)
	{
		s += L"(";
		match(tok.lookahead);

		if (StrCmpW(tok.curToken, L")") == 0)
		{
			s += L")";
			match(tok.lookahead);

			return s;
		}

		s += expr(result);

		if (StrCmpW(tok.curToken, L")") == 0)
		{
			s += L")";
			match(tok.lookahead);
		}

		else
		{
			CString error;
			error.Format(L"라인 %d: %s 앞쪽에서 토큰 에러입니다.!!!", tok.line, tok.curToken);
			AfxMessageBox(error);

			exit(0);
		}

		return s;
	}

	else if (tok.lookahead == Char_literal)
	{
		CString c = tok.curToken;

		s += L"'";
		s += c;
		s += L"'";

		match(Char_literal);

		return s;
	}

	else if (tok.lookahead == WCHAR_literal)
	{
		s += tok.curToken;
		match(tok.lookahead);

		return s;
	}

	else if (tok.lookahead == Input)
	{
		inp = tok.curToken;
		match(Input);

		if (StrCmpW(tok.curToken, L"(") == 0)
		{
			s += L"<#";
			match(tok.lookahead);
		}

		s += tok.curToken;
		match(WCHAR_literal);

		if (StrCmpW(tok.curToken, L")") == 0)
		{
			s += L"#>";
			match(tok.lookahead);
		}

		else
		{
			CString error;
			error.Format(L"라인 %d: %s 앞쪽에서 토큰 에러입니다.!!!", tok.line, tok.curToken);
			AfxMessageBox(error);

			exit(0);
		}

		s += L"call " + inp;

		return s;
	}

	else if (tok.lookahead == Scanf)
	{
		inp = tok.curToken;
		match(Scanf);

		if (StrCmpW(tok.curToken, L"(") == 0)
		{
			s += L"<#";
			match(tok.lookahead);
		}

		double second;

		s += expressionListReverse(&second);

		if (StrCmpW(tok.curToken, L")") == 0)
		{
			s += L"#>";
			match(tok.lookahead);
		}

		else
		{
			CString error;
			error.Format(L"라인 %d: %s 앞쪽에서 토큰 에러입니다.!!!", tok.line, tok.curToken);
			AfxMessageBox(error);

			exit(0);
		}

		s += L"call " + inp;

		return s;
	}

	else if (tok.lookahead == Print)
	{
		CString pr = tok.curToken;

		match(Print);

		if (StrCmpW(tok.curToken, L"(") == 0)
		{			
			s += L"<#";
			match(tok.lookahead);			
			double second;
			
			CString exprReverse = expressionListReverse(&second);
			s += exprReverse;
			
			if (StrCmpW(tok.curToken, L")") == 0)
			{
				s += L"#>";
				match(tok.lookahead);

				s += L"call ";
				s += pr;
			}

			else
			{
				CString error;
				error.Format(L"라인 %d: %s 앞쪽에서 토큰 에러입니다.!!!", tok.line, tok.curToken);
				AfxMessageBox(error);

				exit(0);
			}
		}

		else
		{
			CString error;
			error.Format(L"라인 %d : Print 명령문은 '(' 를 필요로 합니다!!!", tok.line);
			AfxMessageBox(error);

			exit(0);
		}

		return s;
	}

	else if (tok.lookahead == Tri_func)
	{
		double arg = 0.0;
		int i = tok.sfunc.lookupFunc(tok.curToken);

		CString tr = tok.curToken;
		match(Tri_func);

		if (StrCmpW(tok.curToken, L"(") == 0)
		{
			s += L"<#";
			match(tok.lookahead);

			s += expr(&arg);

			if (StrCmpW(tok.curToken, L")") == 0)
			{
				s += L"#>";
				match(tok.lookahead);

				*result = tok.sfunc.triFunc[i](arg);

				s += L"call " + tr;
			}

			else
			{
				CString error;
				error.Format(L"라인 %d: %s 앞쪽에서 토큰 에러입니다.!!!", tok.line, tok.curToken);
				AfxMessageBox(error);

				exit(0);
			}

		}

		return s;
	}

	else if (tok.lookahead == Decimal_literal || tok.lookahead == Octal_literal || tok.lookahead == Hexa_literal)
	{
		s += tok.curToken;
		*result = wcstod(tok.curToken, NULL);

		s += L" ";
		match(tok.lookahead);

		return s;
	}

	else if (tok.lookahead == This)
	{
		s += tok.curToken;
		match(This);

		return s;
	}

	else if (tok.lookahead == Preproc && StrCmpW(tok.curToken, L"//") == 0)
	{
		tok.checkCPPStyleComment();		

		return s += L"";
	}

	else if (tok.lookahead == Preproc && StrCmpW(tok.curToken, L"/*") == 0)
	{
		tok.checkCStyleComment();
		match(tok.lookahead);

		return s += L"";
	}

	else if (tok.lookahead == Preproc && StrCmpW(tok.curToken, L"::") == 0)
	{
		match(Preproc);

		s += L"::";

		if (tok.lookahead == Identifier)
		{
			s += tok.curToken;
			match(Identifier);
		}

		return s;
	}	

	else if (StrCmpW(tok.curToken, L"main") == 0)
	{
		bvoidMainFunc = TRUE;
		return s;
	}

	CString var;

	var = idExpression();

	if (isPara)
		s += var;
	
	if (!var.IsEmpty())
	{
		LocalVarCont* vc = tok.findLetConstVarStack(FALSE, (LPWSTR)var.GetString());		

		if (vc)
		{
			if (StrCmpW(vc->type, L"func") == 0)
			{
				//fn = addTempVariable(L"temp");
				//CString type = fn + L"=" + vc->name;
				s += L"call ";
				s += vc->name;
				primaryVarName = vc->name;
			}

			else if (StrCmpW(vc->type, L"func") != 0)
			{
				s += vc->name;
				primaryVarName = vc->name;				

				fn.Empty();
			}
		}

		if(!isPara && !vc)
		{			
			CString error;
			var.Replace(L"_", L"");
			error.Format(L"라인 %d : 선언되지 않은 변수 이거나 함수 %s 입니다!!!", tok.line, var.GetString());
			
			AfxMessageBox(error);

			exit(0);
		}
	}
	
	return s;
}

CString shExpr::postfixExpr(double* result)
{
	CString s;

	if (StrCmpW(tok.curToken, L"dynamic_cast") == 0)
	{
		s += L"dynamic_cast";
		match(tok.lookahead);

		if (StrCmpW(tok.curToken, L"<") == 0)
		{
			s += L"<";  match(tok.lookahead);

			s += typeId();

			if (StrCmpW(tok.curToken, L">") == 0)
			{
				s += L">"; match(tok.lookahead);

				if (StrCmpW(tok.curToken, L"(") == 0)
				{
					s += L"(";  match(tok.lookahead); s += expr(result);
					if (StrCmpW(tok.curToken, L")") == 0)
					{
						s += L")";
						match(tok.lookahead);
					}

					else
					{
						CString error;
						error.Format(L"라인 %d: %s 앞쪽에서 토큰 에러입니다.!!!", tok.line, tok.curToken);
						AfxMessageBox(error);

						exit(0);
					}

				}
			}

			else
			{
				CString error;
				error.Format(L"라인 %d: %s 앞쪽에서 토큰 에러입니다.!!!", tok.line, tok.curToken);
				AfxMessageBox(error);

				exit(0);
			}

		}

		return s;
	}

	else if (StrCmpW(tok.curToken, L"static_cast") == 0)
	{
		s += L"static_cast";
		match(tok.lookahead);

		return s;
	}

	else if (StrCmpW(tok.curToken, L"reinterpret_cast") == 0)
	{
		s += L"reinterpret_cast";
		match(tok.lookahead);

		return s;
	}

	else if (StrCmpW(tok.curToken, L"const_cast") == 0)
	{
		s += L"const_cast";
		match(tok.lookahead);

		return s;
	}

	else if (StrCmpW(tok.curToken, L"type_id") == 0)
	{
		s += L"type_id";
		match(tok.lookahead);

		return s;
	}	

	CString var = primaryExpr(result);
	s += var;
	
	if (!var.IsEmpty())
	{
		shLocalVarTable* lvTable = tok.findLetConstVarStackTable((LPWSTR)primaryVarName.GetString());
		LocalVarCont* vc = lvTable->findVar((LPWSTR)primaryVarName.GetString());		
		
		if (vc)
		{
			if (tok.structInfo.findStructInfo(NULL, vc->type))
			{
				tok.lcReferTable = tok.structInfo.findStructInfo(NULL, vc->type);				
			}

			vc->dimPos = 0;
			
			while (1)
			{
				////////////////////////////////////////////////////////////
				if (StrCmpW(tok.curToken, L"(") == 0)
				{					
					CString s1;
					s1 = L"<#";
					CString ab;
					double second;

					match(tok.lookahead);

					if (StrCmpW(tok.curToken, L")") == 0)
					{
						s1 += L"#>";
						match(tok.lookahead);						

						return s;
					}
					
					s1 += ab = expressionList(&second);
					
					if (StrCmpW(tok.curToken, L")") == 0)
					{
						s1 += L"#>";
						match(tok.lookahead);

						s1.Trim();

						if (!ab.IsEmpty())
						{
							s = s1 + s;
						}

						return s;
					}

					continue;
				}
				
				if (StrCmpW(tok.curToken, L"[") == 0)
				{
					double second=0.0;
					CString temp;
					s += L"[";  match(tok.lookahead); s += temp = expr(&second); s += L"]";
					
					//s += L"[";  match(tok.lookahead); s += expr(&second); s += L"]";
					
					if (StrCmpW(tok.curToken, L"]") == 0)
					{
						if (tok.isExecuting)
							vc->dimPos = second;
						/*						if (second < 0 || vc->dimLimit < second)
												{
													CString error;
													error.Format(L"라인 %d : 배열 변수인 %s 의 배열 범위가 %d로 %d를 초과하였습니다!!!", tok.line, var.GetString(), (int)second, vc->dimLimit);
													AfxMessageBox(error);

													exit(0);
												}
						*/

						match(tok.lookahead);
					}

					else
					{
						CString error;
						error.Format(L"라인 %d: %s 앞쪽에서 토큰 에러입니다.!!!", tok.line, tok.curToken);
						AfxMessageBox(error);

						exit(0);
					}


					continue;
				}

				else if (StrCmpW(tok.curToken, L".") == 0)
				{
					s += L".";
					match(tok.lookahead);

					isPara = TRUE;
					CString temp= primaryExpr(result);
					isPara = FALSE;

					if (tok.structInfo.findStructInfo(tok.lcReferTable, ((LPWSTR)temp.GetString())))
					{
						tok.lcReferTable = tok.structInfo.findStructInfo(tok.lcReferTable, ((LPWSTR)temp.GetString()));
						s += tok.lcReferTable->GetData().name;
					}

					continue;
				}

				else if (StrCmpW(tok.curToken, L"->") == 0)
				{
					s += L"->";
					match(tok.lookahead);

					s += primaryExpr(result);

					continue;
				}

				else if (StrCmpW(tok.curToken, L"++") == 0)
				{
					CString po = s;
					//s = po + L"=" + po + L"+" + L"1";
					s = po + L"++";
					match(tok.lookahead);

					double tempVal;
					
					if (tok.isExecuting)
					{
						if (vc->dimPos >= 0)
						{
							memcpy(&tempVal, lvTable->szBuff + vc->ptr + vc->dimPos * 8, sizeof(double));
							tempVal = tempVal + 1;
							memcpy(lvTable->szBuff + vc->ptr + vc->dimPos * 8, &tempVal, sizeof(double));
						}
					}

					continue;
				}

				else if (StrCmpW(tok.curToken, L"--") == 0)
				{
					CString po = s;
					//s = po + L"=" + po + L"-" + L"1";
					s = po + L"--";
					match(tok.lookahead);

					double tempVal;
										
					if (tok.isExecuting)
					{
						if (vc->dimPos >= 0)
						{
							memcpy(&tempVal, lvTable->szBuff + vc->ptr + vc->dimPos * 8, sizeof(double));
							tempVal = tempVal - 1;
							memcpy(lvTable->szBuff + vc->ptr + vc->dimPos * 8, &tempVal, sizeof(double));
						}
					}
			
					continue;
				}

				else
				{
					if (StrCmpW(vc->type, L"func") != 0)
					{
						if (tok.isExecuting)
						{

							if (vc->dimPos >= 0)
							{
								double second = 0.0;
								memcpy(&second, lvTable->szBuff + vc->ptr + vc->dimPos * 8, sizeof(double));
								*result = second;
							}
						}
					}

					//structPrimaryVarName.Empty();
				break;
				}
			}
		}
	}
	
	return s;
}

CString shExpr::unaryExpr(double* result)
{
	CString s;

	if (tok.lookahead == Sizeof)
	{		
		CString sizeofStr = tok.curToken;
		match(Sizeof);

		if (StrCmpW(tok.curToken, L"(") == 0)
		{
			s += L"<#";
			match(tok.lookahead);
			///////////////////////////////////////////

			CString typeIdStr = typeId();
			
			if (!typeIdStr.IsEmpty())
				s += typeIdStr;

			else
				s += unaryExpr(result);
			
			s += L"#>";
			if (StrCmpW(tok.curToken, L")") == 0)
				match(tok.lookahead);

			s += L"call ";
			s += sizeofStr;
		}			

		return s;
	}

	else if (StrCmpW(tok.curToken, L"++") == 0)
	{
		s += L"++";
		match(tok.lookahead);

		s += castExpr(result);

		return s;
	}

	else if (StrCmpW(tok.curToken, L"--") == 0)
	{
		s += L"--";
		match(tok.lookahead);

		s += castExpr(result);

		return s;
	}

	/////////////////////////////////////////////

	int i = tok.Get_unary_operator(tok.curToken);

	if (i > -5 && i<6)
	{		
		s += tok.curToken;
		match(tok.lookahead);

		s += castExpr(result);

		return s;
	}
	
	s += postfixExpr(result);
	
	return s;
}

CString shExpr::multiplicativeExpr(double* result)
{
	double second;

	CString s = pmExpr(result);
	
	CString exprVariableLeft;
	CString exprVariable;

	if (!fn.IsEmpty())
	{
		exprVariable = addTempVariable(L"temp_");
		exprVariable += L"\r\n" + fn;
		
		fn.Empty();
	}

	while (1)
	{
		if (StrCmpW(tok.curToken, L"*") == 0)
		{
			s += L"*"; match(tok.lookahead); s += pmExpr(&second);

			if (!fn.IsEmpty())
			{
				exprVariable += L"*" + fn;
				fn.Empty();
			}
			
			*result = *result * second;
			continue;
		}

		else if (StrCmpW(tok.curToken, L"/") == 0)
		{
			s += L"/"; match(tok.lookahead); s += pmExpr(&second);

			if (!fn.IsEmpty())
			{
				exprVariable += L"/" + fn;
				exprVariableLeft = addTempVariable(L"temp_") + L"=" + exprVariable;
				fn.Empty();
			}

			if (second == 0.0)
			{
				CString error;
				error.Format(L"라인 %d : 숫자를 0으로 나누어서는 안됩니다!!!", tok.line);
				AfxMessageBox(error);

				exit(0);
			}

			*result = *result / second;
			continue;
		}

		else if (StrCmpW(tok.curToken, L"%") == 0)
		{
			s += L"%"; match(tok.lookahead); s += pmExpr(&second);
				
			if (!fn.IsEmpty())
			{
				exprVariable += L"%" + fn;
				fn.Empty();
			}			

			*result = (long)*result % (long)second;
			continue;
		}

		else
			break;
	}
	
	return s;
}

CString shExpr::additiveExpr(double* result)
{
	CString s = multiplicativeExpr(result);
	
	CString exprVariableLeft;
	CString exprVariable;

	if (!fn.IsEmpty())
	{
		exprVariable = addTempVariable(L"temp_");
		exprVariable += L"\r\n" + fn;

		s += exprVariable;

		fn.Empty();		
	}

	double second;

	while (1)
	{
		if (StrCmpW(tok.curToken, L"+") == 0)
		{
			s += L"+"; match(tok.lookahead); s += multiplicativeExpr(&second);
			
			if (!fn.IsEmpty())
			{
				exprVariable += L"+" + fn;

				s += exprVariable;

				fn.Empty();				
			}
			
			*result = *result + second;
			continue;
		}

		else if (StrCmpW(tok.curToken, L"-") == 0)
		{
			s += L"-"; match(tok.lookahead); s += multiplicativeExpr(&second);

			if (!fn.IsEmpty())
			{
				exprVariable += L"-" + fn;

				s += exprVariable;

				fn.Empty();				
			}

			*result = *result - second;
			continue;
		}	

		else
			break;
	}	
	
	return s;
}

CString shExpr::shiftExpr(double* result)
{
	CString s = additiveExpr(result);

	double second;
	while (1)
	{
		if (StrCmpW(tok.curToken, L"<<") == 0)
		{
			s += L"<<"; match(tok.lookahead); s += additiveExpr(&second);
			//*result = (long)*result << (long)second;
			continue;
		}

		else if (StrCmpW(tok.curToken, L">>") == 0)
		{
			s += L">>"; match(tok.lookahead); s += additiveExpr(&second);
			*result = (long)*result >> (long)second;
			continue;
		}

		else
			break;
	}

	return s;
}

CString shExpr::relationalExpr(double* result)
{
	CString s = shiftExpr(result);

	double second;
	////////////////////////////////////////////////////////////////
	///매우중요 비교 주의 (반대임) !!!
	while (1)
	{
		if (StrCmpW(tok.curToken, L"<") == 0)
		{
			s += L">="; match(tok.lookahead); s += shiftExpr(&second);
			*result = *result < second;
			continue;
		}

		else if (StrCmpW(tok.curToken, L">") == 0)
		{
			s += L"<="; match(tok.lookahead); s += shiftExpr(&second);
			*result = *result > second;
			continue;
		}

		else if (StrCmpW(tok.curToken, L"<=") == 0)
		{
			s += L">"; match(tok.lookahead); s += shiftExpr(&second);
			*result = *result <= second;
			continue;
		}

		else if (StrCmpW(tok.curToken, L">=") == 0)
		{
			s += L"<"; match(tok.lookahead); s += shiftExpr(&second);
			*result = *result >= second;
			continue;
		}

		else if (StrCmpW(tok.curToken, L"==") == 0)
		{
			s += L"!="; match(tok.lookahead); s += shiftExpr(&second);
			*result = *result >= second;
			continue;
		}

		else if (StrCmpW(tok.curToken, L"!=") == 0)
		{
			s += L"=="; match(tok.lookahead); s += shiftExpr(&second);
			*result = *result >= second;
			continue;
		}

		else
			break;
	}

	return s;
}

CString shExpr::equalityExpr(double* result)
{
	CString s = relationalExpr(result);
	
	double second;
	while (1)
	{
		if (StrCmpW(tok.curToken, L"==") == 0)
		{
			s += L"=="; match(tok.lookahead); s += relationalExpr(&second);
			*result = *result == second;
			continue;
		}

		else if (StrCmpW(tok.curToken, L"!=") == 0)
		{
			s += L"!="; match(tok.lookahead); s += relationalExpr(&second);
			*result = *result != second;
			continue;
		}		

		else
			break;
	}

	return s;
}

CString shExpr::andExpr(double* result)
{
	CString s = equalityExpr(result);
	double second;

	while (1)
	{
		if (StrCmpW(tok.curToken, L"&") == 0)
		{
			s += L"&"; match(tok.lookahead); s += equalityExpr(&second);
			*result = (long)*result & (long)second;
			continue;
		}	

		else
			break;
	}

	return s;
}

CString shExpr::exclusiveOrExpr(double* result)
{
	CString s = andExpr(result);
	double second;

	while (1)
	{
		if (StrCmpW(tok.curToken, L"^") == 0)
		{
			s += L"^"; match(tok.lookahead); s += andExpr(&second);
			*result = (long)*result ^ (long)second;
			continue;
		}

		else
			break;
	}

	return s;
}

CString shExpr::inclusiveOrExpr(double* result)
{
	CString s = exclusiveOrExpr(result);
	double second;

	while (1)
	{
		if (StrCmpW(tok.curToken, L"|") == 0)
		{
			s += L"|"; match(tok.lookahead); s += exclusiveOrExpr(&second);
			*result = (long)*result | (long)second;
			continue;
		}

		else
			break;
	}

	return s;
}

CString shExpr::logicalAndExpr(double* result)
{
	CString s = inclusiveOrExpr(result);
	double second;

	while (1)
	{
		if (StrCmpW(tok.curToken, L"&&") == 0)
		{
			s += L"&&"; match(tok.lookahead); s += inclusiveOrExpr(&second);
			*result = (long)*result && (long)second;
			continue;
		}

		else
			break;
	}

	return s;
}

CString shExpr::logicalOrExpr(double* result)
{
	CString s = logicalAndExpr(result);

	double second;

	while (1)
	{
		if (StrCmpW(tok.curToken, L"||") == 0)
		{
			s += L"||"; match(tok.lookahead); s += logicalAndExpr(&second);
			*result = (long)*result || (long)second;
			continue;
		}

		else
			break;
	}
	return s;
}

CString shExpr::conditionalExpr(double* result)
{
	double second;
	double cond;

	CString s = logicalOrExpr(result);
	CString r;

	if (StrChrW(tok.curToken, '?'))
	{			
		///////////////////////////////////////////////////////
		s += L"?";
		match(tok.lookahead);
				
		s += expr(&cond);
		
		if (StrCmpW(tok.curToken, L":") == 0)
		{
			s += L":";
			match(tok.lookahead);

			s += assignmentExpr(&second);

			if (*result != 0)
				*result = cond;

			else
				*result = second;
		}
	}

	return s;
}

CString shExpr::assignmentExpr(double* result)
{
	CString s;
	CString var = conditionalExpr(result);
	s = var;	
	
	if (var.IsEmpty())
		return NULL;
	
	if (var== primaryVarName || var.Find(primaryVarName) != -1)
	{
		shLocalVarTable* lvTable = tok.findLetConstVarStackTable((LPWSTR)primaryVarName.GetString());
		LocalVarCont* vc = lvTable->findVar((LPWSTR)primaryVarName.GetString());
		//primaryVarName.Empty();

		if (vc && StrCmpW(vc->type, L"func") != 0)
		{
			double second = 0.0;			

			while (1)
			{
				if (tok.Get_assign_operator(tok.curToken) != -5)
				{
					if (vc->isConst)
					{
						CString error;
						error.Format(L"라인 %d : Const 변수인 %s 는 값을 바꿀 수 없습니다!!!", tok.line, var.GetString());
						AfxMessageBox(error);

						exit(0);
					}

					if (StrCmpW(tok.curToken, L"*=") == 0)
					{
						match(tok.lookahead);
						CString sec = conditionalExpr(&second);
						CString temp = var + L"=" + var + L"*" + sec;

						*result *= second;
						s = temp;
					}

					else if (StrCmpW(tok.curToken, L"/=") == 0)
					{
						match(tok.lookahead);
						CString sec = conditionalExpr(&second);
						CString temp = var + L"=" + var + L"/" + sec;

						*result /= second;
						s = temp;
					}

					else if (StrCmpW(tok.curToken, L"%=") == 0)
					{
						match(tok.lookahead);
						CString sec = conditionalExpr(&second);
						CString temp = var + L"=" + var + L"%" + sec;

						*result = fmod(*result, second);
						s = temp;
					}

					else if (StrCmpW(tok.curToken, L"+=") == 0)
					{
						match(tok.lookahead);
						CString sec = conditionalExpr(&second);
						CString temp = var + L"=" + var + L"+" + sec;

						*result += second;
						s = temp;
					}

					else if (StrCmpW(tok.curToken, L"-=") == 0)
					{
						match(tok.lookahead);
						CString sec = conditionalExpr(&second);
						CString temp = var + L"=" + var + L"-" + sec;

						*result -= second;
						s = temp;
					}

					else if (StrCmpW(tok.curToken, L">>=") == 0)
					{
						match(tok.lookahead);
						CString sec = conditionalExpr(&second);
						CString temp = var + L"=" + var + L">>" + sec;

						*result = (long)*result >> (long)second;
						s = temp;
					}

					else if (StrCmpW(tok.curToken, L"<<=") == 0)
					{
						match(tok.lookahead);
						CString sec = conditionalExpr(&second);
						CString temp = var + L"=" + var + L"<<" + sec;

						*result = (long)*result << (long)second;
						s = temp;
					}

					else if (StrCmpW(tok.curToken, L"&=") == 0)
					{
						match(tok.lookahead);
						CString sec = conditionalExpr(&second);
						CString temp = var + L"=" + var + L"&" + sec;

						*result = (long)*result & (long)second;
						s = temp;
					}

					else if (StrCmpW(tok.curToken, L"^=") == 0)
					{
						match(tok.lookahead);
						CString sec = conditionalExpr(&second);
						CString temp = var + L"=" + var + L"^" + sec;

						*result = (long)*result ^ (long)second;
						s = temp;
					}

					else if (StrCmpW(tok.curToken, L"!=") == 0)
					{
						match(tok.lookahead);
						CString sec = conditionalExpr(&second);
						CString temp = var + L"=" + var + L"!" + sec;

						*result != (long)second;
						s = temp;
					}

					else if (StrCmpW(tok.curToken, L"=") == 0)
					{
						match(tok.lookahead);

						CString sec = conditionalExpr(&second);
						CString temp = var + L"=" + sec;

						*result = second;
						s = temp;
					}

					else
					{
						if (tok.isExecuting)
						{
							if (vc->dimPos >= 0)
								memcpy(lvTable->szBuff + vc->ptr + vc->dimPos * 8, result, sizeof(double));
						}

						break;
					}
				}

				else
					break;
			}
		}
	}

	return s;
}

CString shExpr::expr(double* result)
{	
	CString s = assignmentExpr(result);

	double second;

	while (1)
	{
		if (StrCmpW(tok.curToken, L",") == 0)
		{
			///////////////////////////////////////////////////////
			s += L"\r\n";  match(tok.lookahead); s += assignmentExpr(&second);
			*result = second;
			continue;
		}

		else
			break;
	}

	return s;


}

CString shExpr::constantExpr(double* result)
{
	return conditionalExpr(result);
}

CString shExpr::pmExpr(double* result)
{
	CString s;
	
	s += castExpr(result);

	while (1)
	{		
		if (StrCmpW(tok.curToken, L".*") == 0)
		{
			s += L".*", match(tok.lookahead); s += castExpr(NULL);
			continue;
		}

		else if (StrCmpW(tok.curToken, L"->*") == 0)
		{
			s += L"->*", match(tok.lookahead); s += castExpr(NULL);
			continue;
		}

		else
			break;
	}
		
	return s;
}

CString shExpr::expressionList(double* result)
{	
	CString r=assignmentExpr(result);
	CString s = r;
	
	if (!r.IsEmpty())
	{
		while (1)
		{
			if (StrCmpW(tok.curToken, L",") == 0)
			{
				///////////////////////////////////////////////////////
				s += L", ";  match(tok.lookahead); r = assignmentExpr(result);
				s += r;

				continue;
			}

			else
				return s;
		}
	}
	
	return s;
}

CString shExpr::expressionListReverse(double* result)
{	
	CString r = assignmentExpr(result);

	CString s;// = L"\r\n";
	s = r;
	
	while (1)
	{
		if (StrCmpW(tok.curToken, L",") == 0)
		{
			///////////////////////////////////////////////////////
			match(tok.lookahead); r = assignmentExpr(result);
			s = r + L", " + s;
			
			continue;
		}

		else
			break;

	}

	return s;
}

CString shExpr::castExpr(double* result)
{	
	CString s;	
	
	if (tok.lookahead == '(')
	{
		s += L"(";
		match(tok.lookahead);

		if (tok.lookahead == Typeid)
		{
			s += tok.curToken;
			s += typeId();
		}
		
		s += L")";
		match(tok.lookahead);

		CString r = castExpr(result);
		s += r;
	}

	s += unaryExpr(result);
	
	return s;
}

CString shExpr::idExpression()
{
	CString s = unqualifiedId();
	s += qualifiedId();

	return s;
}

CString shExpr::unqualifiedId()
{
	CString s;
	CString ifmain;

	if (tok.lookahead == Identifier)
	{
		ifmain = tok.curToken;

		s = tok.curToken;		
		
		if (tok.isProcName)
		{
			procName = s;
			tok.isProcName = FALSE;
		}

		if (tok.isStructVar)
		{
			tok.isStructVar = FALSE;
			
			s = varName = s + L"@" + tok.currType;

			CString add;
			add.Format(L"%c", 'x');
			s = varName = s + L"_" + pointerMark + add;
		}

		else
		{
			CString add;
			add.Format(L"%c", tok.currType[0]);
			s = varName = s + L"_" + pointerMark + add;
		}
		
		//varName = s;
		//pointerMark.Empty();

		match(Identifier);
	}
	////////////////////////////////////////
	
	return s;
}

CString shExpr::declarator()
{
	CString s;

	s += directDeclarator();
	
	CString r = ptrOperator();
	
	if (!r.IsEmpty())
	{
		pointerMark += L"p";
		//s += r;
		s += declarator();

		pointerMark.Empty();
	}

	return s;
}

CString shExpr::directDeclarator()
{
	CString s;	
	
	dimLimitVar = 0;

	if (StrCmpW(tok.curToken, L"(") == 0)
	{	
		s += L"\r\n";
		match(tok.lookahead);
		s += declarator();
		s += L"\r\n";
		match(tok.lookahead);
	}

	s += declaratorId();

	while (1)
	{
		if (StrCmpW(tok.curToken, L"(") == 0)
		{
			s += L"(";
			match(tok.lookahead);
			s += parameterDeclarationClause();
			s += L")";

			if (StrCmpW(tok.curToken, L")") == 0)
			{
				match(tok.lookahead);
				s += cvQualifierSeq();
				
				varName.Empty();
				
				continue;
			}			
		}

		else if (StrCmpW(tok.curToken, L"[") == 0)
		{
			double second;
			s += L"[";
			match(tok.lookahead);

			CString dim = constantExpr(&second);		

			if (!dim.IsEmpty())
				s += dim;			

			dimLimitVar = (int)second;
						
			if (StrCmpW(tok.curToken, L"]") == 0)
			{
				s += L"]";
				match(tok.lookahead);

			}

			else
			{
				CString error;
				error.Format(L"라인 %d: %s 앞쪽에서 토큰 에러입니다.!!!", tok.line, tok.curToken);
				AfxMessageBox(error);

				exit(0);
			}

		}

		else
			break;
	}

	return s;
}

CString shExpr::ptrOperator()
{
	CString s;

	if (StrCmpW(tok.curToken, L"*") == 0)
	{
		s += tok.curToken;
		match(tok.lookahead);

		s += cvQualifierSeq();
	}

	else if (StrCmpW(tok.curToken, L"&") == 0)
	{
		s += tok.curToken;
		match(tok.lookahead);
	}

	else if (StrCmpW(tok.curToken, L"::") == 0)
	{
		s += tok.curToken;
		match(tok.lookahead);

		/////////////////////////////////////////////////
		s += nestedNameSpecifier();
		s += cvQualifierSeq();
	}

	return s;
}

CString shExpr::cvQualifierSeq()
{
	CString s = cvQaulifier();

	while (1)
	{
		CString re = cvQaulifier();
		s += re;

		if (re.IsEmpty())
			break;
	}
	return s;
}

CString shExpr::cvQaulifier()
{
	CString s;

	if (tok.lookahead == Const)
	{
		tok.isConst = TRUE;

		s += tok.curToken;
		match(Const);
	}

	else if (tok.lookahead == Volatile)
	{
		s += tok.curToken;
		match(Volatile);
	}

	return s;
}

CString shExpr::declaratorId()
{
	CString s;

	if (StrCmpW(tok.curToken, L"::") == 0)
	{
		s += idExpression();
		CString r = nestedNameSpecifier();
		
		if (!r.IsEmpty())
		{
			s += r;
			s += typeName();
		}
	}

	s += idExpression();	

	return s;
}

CString shExpr::typeId()
{
	CString s = typeSpecifierSeq();	
	s += abstractDeclarator();
	
	return s;
}

CString shExpr::typeSpecifierSeq()
{
	////////**********************
	CString s = typeSpecifier();

	while (1)
	{
		CString re = typeSpecifier();
		s += re;

		if (re.IsEmpty())
			break;
	}
	
	return s;
}

CString shExpr::abstractDeclarator()
{
	CString s;
	if (!ptrOperator().IsEmpty())
	{
		s += abstractDeclarator();
	}
	
	s += directAbstractDeclarator();

	return s;
}

CString shExpr::declarationSeq()
{
	CString s = declaration();

	while (1)
	{
		CString r = declaration();
		s += r;

		if (r.IsEmpty())
			break;
	}

	return s;
}

CString shExpr::declaration()
{
	CString s = blockDeclar();
	//s += funcSpecifier();
	
	return s;
}

CString shExpr::blockDeclar()
{	
	CString s = simpleDeclar();
	s += asmDefinition();
	s += namedNamespaceDefinition();
	s += usingDeclar();
	s += usingDirective();
	
	return s;
}

CString shExpr::simpleDeclar()
{
	CString classDecl = NULL;

	classDecl = classSpecifier();

	if (!classDecl.IsEmpty())
		return classDecl;

	CString type;

	if (bvoidMainFunc)
		type = L"int";
	
	else
		type = declSpecifierSeq();

	bvoidMainFunc = FALSE;
	tok.isProcName = TRUE;

	CString s;
	CString s1;

	CString para;	
		
	if (!type.IsEmpty())
	{		
		if (tok.isStatic)
			varType = L"var ";

		else if (!tok.isConst)
			varType = L"let ";

		else if (tok.isConst)
			varType = L"const ";
		
		//CString var;
		CString init= initDeclaratorList();
		s += init;
		
		varType.Empty();
		StrCpyW(tok.currType, L"");		

		if (StrCmpW(tok.curToken, L";") == 0)
		{
			//s += tok.curToken;
			match(tok.lookahead);
		}
		
		else if (StrCmpW(tok.currType, L"struct")!=0 && StrCmpW(tok.curToken, L"{") == 0)
		{
			LocalVarCont* vc1 = new LocalVarCont;			
			StrCpyW(vc1->name, procName.GetString());
			StrCpyW(vc1->type, L"func");
			
			tok.putLCVarStack(vc1);
			
			CString proc;
			proc.Format(L"%s PROC\r\n", procName.GetString());
			procEndName = procName;

			s1 += proc;
			
			s1 += functionBody();
			
			CString end;
			end.Format(L"%s ENDP\r\n", procEndName.GetString());
			s1 += end;
						
			paraVarName.Empty();

			s = s1;
		}
	}
	
	return s;
}

CString shExpr::declSpecifier()
{
	CString s = storageClassIdentifier();
	s += typeSpecifier();
	s += funcSpecifier();
	
	if (tok.lookahead == Friend)
	{
		s += tok.curToken;
		match(Friend);
	}

	else if (tok.lookahead == Typedef)
	{
		s += tok.curToken;
		match(Typedef);
	}
	
	return s;
}

CString shExpr::declSpecifierSeq()
{
	CString r = declSpecifier();
	CString s = r;

	while (1)
	{
		if (r.IsEmpty())
			break;
		
		r = declSpecifier();

		s += r;	
	}
	
	return s;
}

CString shExpr::storageClassIdentifier()
{
	CString s;

	if (tok.lookahead == Auto)
	{
		s += tok.curToken;
		match(Auto);
	}

	else if (tok.lookahead == Register)
	{
		s += tok.curToken;
		match(Register);
	}

	else if (tok.lookahead == Static)
	{
		tok.isStatic = TRUE;

		s += tok.curToken;
		match(Static);
	}

	else if (tok.lookahead == Extern)
	{
		s += tok.curToken;
		match(Extern);
	}

	else if (tok.lookahead == Mutable)
	{
		s += tok.curToken;
		match(Mutable);
	}

	return s;
}

CString shExpr::funcSpecifier()
{
	CString s;

	if (tok.lookahead == Inline)
	{
		s += tok.curToken;
		match(Inline);
	}

	else if (tok.lookahead == Virtual)
	{
		s += tok.curToken;
		match(Virtual);
	}

	else if (tok.lookahead == Mutable)
	{
		s += tok.curToken;
		match(Mutable);
	}

	return s;
}

CString shExpr::typedefName()
{
	CString s;

	if (tok.lookahead == Identifier)
	{
		s += tok.curToken;
		match(Identifier);
	}

	return s;
}

CString shExpr::typeSpecifier()
{
	CString s = simpleTypeSpecifier();
	s += classSpecifier();	
	s += enumSpecifier();
	s += elaboratedTypeSpecifier();
	s += cvQaulifier();
	/////////////////////////////////////////////////

	return s;
}

CString shExpr::simpleTypeSpecifier()
{
	CString s;

	if (tok.lookahead == Char)
	{
		StrCpyW(tok.currType, tok.curToken);

		s += tok.curToken;
		match(Char);
	}

	else if (tok.lookahead == Wchar_t)
	{
		StrCpyW(tok.currType, tok.curToken);

		s += tok.curToken;
		match(Wchar_t);
	}

	else if (tok.lookahead == Bool)
	{
		StrCpyW(tok.currType, tok.curToken);

		s += tok.curToken;
		match(Bool);
	}

	else if (tok.lookahead == Short)
	{
		StrCpyW(tok.currType, tok.curToken);

		s += tok.curToken;
		match(Short);
	}

	else if (tok.lookahead == Int)
	{
		StrCpyW(tok.currType, tok.curToken);

		s += tok.curToken;
		match(Int);
	}

	else if (tok.lookahead == Long)
	{
		StrCpyW(tok.currType, tok.curToken);

		s += tok.curToken;
		match(Long);
	}

	else if (tok.lookahead == Signed)
	{
		StrCpyW(tok.currType, tok.curToken);

		s += tok.curToken;
		match(Signed);
	}

	else if (tok.lookahead == Unsigned)
	{
		StrCpyW(tok.currType, tok.curToken);

		s += tok.curToken;
		match(Unsigned);
	}

	else if (tok.lookahead == Float)
	{
		StrCpyW(tok.currType, tok.curToken);

		s += tok.curToken;
		match(Float);
	}

	else if (tok.lookahead == Double)
	{
		StrCpyW(tok.currType, tok.curToken);

		s += tok.curToken;
		match(Double);
	}

	else if (tok.lookahead == Void)
	{
		StrCpyW(tok.currType, tok.curToken);

		s += tok.curToken;
		match(Void);
	}

	else if (tok.lookahead==StructVar)
	{
		tok.isStructVar = TRUE;

		s += tok.curToken;
		StrCpyW(tok.currType, tok.curToken);

		s += tok.curToken;
		match(StructVar);
	}

	return s;
}

CString shExpr::typeName()
{
	CString s = enumName();
	s += typedefName();
	s += className();

	return s;
}

CString shExpr::elaboratedTypeSpecifier()
{
	return CString();
}

CString shExpr::enumName()
{
	CString s;

	if (tok.lookahead == Identifier)
	{
		s += tok.curToken;
		match(Identifier);
	}

	return s;
}

CString shExpr::enumSpecifier()
{
	CString s;

	if (tok.lookahead == Enum)
	{
		s += tok.curToken;
		match(Enum);

		if (tok.lookahead == Identifier)
		{
			s += tok.curToken;
			match(Identifier);
		}
	}

	return s;
}

CString shExpr::enumList()
{
	CString s = enumDefinition();

	while (1)
	{
		switch (tok.lookahead)
		{
		case ',':
			s += L",";  match(tok.lookahead); s += enumDefinition();
			continue;

		default:
			break;
		}
	}
}

CString shExpr::enumDefinition()
{
	CString s = enumerator();

	if (StrCmpW(tok.curToken, L"=") == 0)
	{
		s += L"=";
		match(tok.lookahead);

		s += constantExpr(NULL);
	}

	return s;
}

CString shExpr::enumerator()
{
	CString s;

	if (tok.lookahead == Identifier)
	{
		s += tok.curToken;
		match(Identifier);
	}

	return s;
}

CString shExpr::namespaceName()
{
	CString s = originalNamespaceName();
	s += namespaceAlias();

	return s;
}

CString shExpr::originalNamespaceName()
{
	CString s;

	if (tok.lookahead == Identifier)
	{
		s += tok.curToken;
		match(Identifier);
	}

	return s;
}

CString shExpr::namespaceDefinition()
{
	CString s = namedNamespaceDefinition();
	s += unnamedNamespaceDefinition();

	return s;
}

CString shExpr::namedNamespaceDefinition()
{
	CString s = originalNamespaceDefinition();
	s += extensionNamespaceDefinition();

	return s;
}

CString shExpr::originalNamespaceDefinition()
{
	CString s;
	if (tok.lookahead == Namespace)
	{
		s += tok.curToken;
		match(Namespace);

		if (tok.lookahead == Identifier)
		{
			s += tok.curToken;
			match(Identifier);

			s += tok.curToken;
			match(tok.lookahead);

			s += namespaceBody();

			s += tok.curToken;
			match(tok.lookahead);
		}
	}

	return s;
}

CString shExpr::extensionNamespaceDefinition()
{
	CString s;
	if (tok.lookahead == Namespace)
	{
		s += tok.curToken;
		match(Namespace);

		s += originalNamespaceName();

		s += tok.curToken;
		match(tok.lookahead);

		s += namespaceBody();

		s += tok.curToken;
		match(tok.lookahead);
	}

	return s;
}

CString shExpr::unnamedNamespaceDefinition()
{
	CString s;

	if (tok.lookahead == Namespace)
	{
		s += tok.curToken;
		match(Namespace);

		s += tok.curToken;
		match(tok.lookahead);

		s += namespaceBody();

		s += tok.curToken;
		match(tok.lookahead);
	}

	return s;
}

CString shExpr::namespaceBody()
{
	CString s = declarationSeq();

	return s;
}

CString shExpr::namespaceAlias()
{
	CString s;

	if (tok.lookahead == Identifier)
	{
		s += tok.curToken;
		match(Identifier);
	}

	return s;
}

CString shExpr::namespaceAliasDefinition()
{
	CString s;
	if (tok.lookahead == Namespace)
	{
		s += tok.curToken;
		match(Namespace);

		if (tok.lookahead == Identifier)
		{
			s += tok.curToken;
			match(Identifier);

			if (StrCmpW(tok.curToken, L"=") == 0)
			{
				s += tok.curToken;
				match(tok.lookahead);

				s += qualifiedNamespaceSpecifier();
			}
		}
	}

	return s;
}

CString shExpr::qualifiedNamespaceSpecifier()
{
	CString s;

	if (StrCmpW(tok.curToken, L"::") == 0)
	{
		s += tok.curToken;
		match(tok.lookahead);

		//////////////////////////////////////////////////
	}

	return s;
}

CString shExpr::usingDeclar()
{
	CString s;

	if (tok.lookahead == Using)
	{
		s += tok.curToken;
		match(Using);

		s += typeName();

		if (StrCmpW(tok.curToken, L"::") == 0)
		{
			s += tok.curToken;
			match(tok.lookahead);
			//////////////////////////////////////////////            
		}

	}

	return s;
}

CString shExpr::usingDirective()
{
	CString s;

	if (tok.lookahead == Using)
	{
		s += tok.curToken;
		match(Using);

		s += tok.curToken;
		match(Namespace);

		if (StrCmpW(tok.curToken, L"::") == 0)
		{
			s += tok.curToken;
			match(tok.lookahead);
			//////////////////////////////////////////////            
		}

	}

	return s;
}

CString shExpr::asmDefinition()
{
	CString s;

	if (tok.lookahead == Asm)
	{
		s += tok.curToken;
		match(Asm);

		s += tok.curToken;
		match(tok.lookahead);

		///////////////////////////////////////////////////////

		s += tok.curToken;
		match(tok.lookahead);
	}

	return s;
}

CString shExpr::linkageSpecification()
{
	return CString();
}

CString shExpr::stat()
{
	CString s;
	
	if (bvoidMainFunc && StrCmpW(tok.curToken, L"main") == 0)
		s += simpleDeclar();	
	
	if (!s.IsEmpty())
		return s;

	s += compoundState();
	
	if (!s.IsEmpty())
		return s;
	
	double result;
	s += expressionStat(&result);

	if (!s.IsEmpty())
		return s;

	s += selectionStat();

	if (!s.IsEmpty())
		return s;

	s += iterationStat();

	if (!s.IsEmpty())
		return s;
	s += jumpStat();

	if (!s.IsEmpty())
		return s;

	s += declarationStat();
	
	if (!s.IsEmpty())
		return s;

	s += labeledStat();

	if (!s.IsEmpty())
		return s;

	s += tryBlock();

	if (!s.IsEmpty())
		return s;
	
	return s;
}

CString shExpr::condition()
{
	CString s = typeSpecifierSeq();
	double second;
	if(!s.IsEmpty())
	{
		s += declarator();

		if (StrCmpW(tok.curToken, L"=") == 0)
		{
			s += tok.curToken;
			match(tok.lookahead);

			s += assignmentExpr(&second);
		}

		return s;
	}
	
	s = expr(&second);

	if (!s.IsEmpty())
		return s;
		
	return s;
}

CString shExpr::statSeq()
{	
	CString s = stat();
	CString r;

	while (1)
	{	if (StrCmpW(tok.curToken, L"}") == 0)
			break;

		if (StrCmpW(tok.curToken, L"\0") == 0)
			break;

		r = stat();
		s += r;
	}
	
	return s;
}

CString shExpr::labeledStat()
{
	CString s;
	int precCurpos = tok.curPos;
	
	if (StrCmpW(tok.curToken, L"case") == 0)
	{		
		match(tok.lookahead);

		CString init = condition();

		if (StrCmpW(tok.curToken, L":") == 0)
			match(tok.lookahead);
		
		CString label = tok.newLabel();

		CString tempCondition = switchCondition + L"==" + init;

		CString reverse;
		reverse.Format(L"( %s )==0", tempCondition.GetString());

		//tok.stackHead->next->ifInfo = L"(" + init + L")";

		CString ifGoto;
		ifGoto.Format(L"if %s goto %s\r\n", reverse.GetString(), label.GetString());
		s += ifGoto;	

		s += L"<%\r\n";

		if (StrCmpW(tok.curToken, L"{") == 0)
			s += compoundState();

		else
			s += stat();

		s += L"%>\r\n";

		s += label + L":\r\n";

		return s;
	}

	else if (tok.lookahead == Identifier)
	{
		s += tok.curToken;
		match(Identifier);

		if (StrCmpW(tok.curToken, L":") == 0)
		{
			s += tok.curToken;
			match(tok.lookahead);

			s += stat();
		}

		else
		{
			tok.curPos = precCurpos;
			tok.lookahead = tok.getToken();
		}

		return s;
	}	

	else if (StrCmp(tok.curToken, L"default") == 0)
	{
		s += tok.curToken;
		match(tok.lookahead);

		s += tok.curToken;
		match(tok.lookahead);

		s += stat();
	}
	return s;
}

CString shExpr::expressionStat(double* result)
{
	CString s = expr(result);

	if (!s.IsEmpty())
	{
		if (StrCmpW(tok.curToken, L";") == 0)
		{
			s += L"\r\n";
			match(tok.lookahead);
		}	
	}

	return s;
}

CString shExpr::compoundState()
{
	CString s;
	
	if (StrCmpW(tok.curToken, L"{") == 0)
	{
		match(tok.lookahead);
	
		tok.insertLCVarStackTable();
		StrCpyW(tok.stackHead->next->currFuncName, procName);

		////////////////////////////////////////////////////////
		if (!paraVar.IsEmpty())
		{
			s += paraVar;
			paraVar.Empty();
		}
		
		s += statSeq();
		
		if (StrCmpW(tok.curToken, L"}") == 0)
		{
			match(tok.lookahead);

			tok.deleteRecentLCVarStackTable();
		}

		else
		{
			CString error;
			error.Format(L"라인 %d: %s 앞쪽에서 토큰 에러입니다.!!!", tok.line, tok.curToken);
			AfxMessageBox(error);

			exit(0);
		}

	}

	return s;
}

CString shExpr::selectionStat()
{
	CString s;

	if (tok.lookahead == If)
	{		
		//s += tok.curToken;
		match(If);
				
		//s += tok.curToken;
		match(tok.lookahead);
		
		CString label = tok.newLabel();
		CString init = condition();

		//CString reverse;
		//reverse.Format(L"( %s )==0", init.GetString());
				
		tok.stackHead->next->ifInfo = L"(" + init + L")";

		CString ifGoto;
		ifGoto.Format(L"if %s goto %s\r\n", init.GetString(), label.GetString());
		s += ifGoto;		

		//s += tok.curToken;
		match(tok.lookahead);

		s += L"<%\r\n";
				
		if (StrCmpW(tok.curToken, L"{") == 0)
			s += compoundState();

		else
			s += stat();

		s += L"%>\r\n";
/*
		if (tok.lookahead == Else)
		{
			match(Else);

			s += stat();
		}
*/		
		s += label + L":\r\n";		
	}

	else if (tok.lookahead == Else)
	{
		match(Else);

		if (tok.lookahead == If)
		{
			match(If);

			if (tok.stackHead->next->ifInfo.IsEmpty())
			{
				CString error;
				error.Format(L"라인 %d : Else If 문 앞에 반드시 If문이 와야 합니다!!!", tok.line);
				AfxMessageBox(error);

				exit(0);
			}

			//s += tok.curToken;
			match(tok.lookahead);

			CString label = tok.newLabel();
			CString init = condition();
			
			tok.stackHead->next->ifInfo += L"|| (" + init + L")";

			//CString reverse;
			//reverse.Format(L"( %s ) == 0", tok.stackHead->next->ifInfo.GetString());
			
			CString ifGoto;
			ifGoto.Format(L"if %s goto %s\r\n", tok.stackHead->next->ifInfo.GetString(), label.GetString());
			s += ifGoto;

			//s += tok.curToken;
			match(tok.lookahead);

			s += L"<%\r\n";

			if (StrCmpW(tok.curToken, L"{") == 0)
				s += compoundState();

			else
				s += stat();

			s += L"%>\r\n";

			s += label + L":\r\n";
		}

		else
		{
			if (tok.stackHead->next->ifInfo.IsEmpty())
			{
				CString error;
				error.Format(L"라인 %d : Else 문 앞에 반드시 If문이나 Else If문이 와야 합니다!!!", tok.line);
				AfxMessageBox(error);

				exit(0);
			}

			CString label = tok.newLabel();
			
			//CString reverse;
			//reverse.Format(L"( %s ) == 0", tok.stackHead->next->ifInfo.GetString());

			CString elseIfGoto;
			elseIfGoto.Format(L"if %s goto %s\r\n", tok.stackHead->next->ifInfo.GetString(), label.GetString());
			s += elseIfGoto;
			
			s += L"<%\r\n";

			if (StrCmpW(tok.curToken, L"{") == 0)
				s += compoundState();

			else
				s += stat();

			s += L"%>\r\n";

			s += label + L":\r\n";
		}
	}

	else if (tok.lookahead == Switch)
	{
		//s += tok.curToken;
		match(Switch);

		//s += tok.curToken;
		match(tok.lookahead);
		switchCondition= condition();
		//s += switchCondition;

		//s += tok.curToken;
		match(tok.lookahead);

		s += L"<%\r\n";

		if (StrCmpW(tok.curToken, L"{") == 0)
			s += compoundState();

		else
			s += stat();

		s += L"%>\r\n";

		//switchCondition.Empty();
	}

	return s;
}

CString shExpr::iterationStat()
{
	CString s;
	if (tok.lookahead == For)
	{
		//s += tok.curToken;
		match(For);

		if (StrCmpW(tok.curToken, L"(") == 0)
		{
			//s += tok.curToken;
			match(tok.lookahead);

			CString init = forInitStat();
			s += init;		

			CString label = tok.newLabel();
			s += label;
			s += L":\r\n";
			
			double cond;
			CString condition = expr(&cond);

			//CString reverse;
			//reverse.Format(L"( %s )==0", condition.GetString());

			if (StrCmpW(tok.curToken, L";") == 0)
				match(tok.lookahead);
			
			double add10;
			CString add = expr(&add10);			
			
			if (StrCmpW(tok.curToken, L")") == 0)
				match(tok.lookahead);

			else
			{
				CString error;
				error.Format(L"라인 %d: %s 앞쪽에서 토큰 에러입니다.!!!", tok.line, tok.curToken);
				AfxMessageBox(error);

				exit(0);
			}


			//s += tok.curToken;
			//match(tok.lookahead);			
			
			CString label_2 = tok.newLabel();
			
			StrCpyW(tok.ContinuePoint, label.GetString());
			StrCpyW(tok.BreakPoint, label_2.GetString());

			CString forGoto;
			forGoto.Format(L"if %s goto %s\r\n", condition.GetString(), label_2.GetString());
			s += forGoto;
			
			s += L"<%\r\n";
			
			if (StrCmpW(tok.curToken, L"{") == 0)
				s += compoundState();
	
			else
				s += stat();

			s += add + L"\r\n";			
			s += L"%>\r\n";

			CString forGoto1;
			forGoto1.Format(L"goto %s\r\n", label.GetString());
			s += forGoto1;

			CString forEnd;
			forEnd.Format(L"%s:\r\n", label_2.GetString());
			s += forEnd;
		}
	}

	if (tok.lookahead == While)
	{
		//s += tok.curToken;
		match(While);

		if (StrCmpW(tok.curToken, L"(") == 0)
		{
			//s += tok.curToken;
			match(tok.lookahead);

			CString init = condition();
			//s += init;

			//CString reverse;
			//reverse.Format(L"( %s )==0", init.GetString());

			//s += tok.curToken;
			match(tok.lookahead);

			CString label = tok.newLabel();
			s += label;
			s += L":\r\n";

			StrCpyW(tok.ContinuePoint, label.GetString());

			CString label_2 = tok.newLabel();
			StrCpyW(tok.BreakPoint, label_2.GetString());

			CString ifGoto;
			ifGoto.Format(L"if %s goto %s\r\n", init.GetString(), label_2.GetString());
			s += ifGoto;

			s += L"<%\r\n";
			
			if (StrCmpW(tok.curToken, L"{") == 0)
				s += compoundState();

			else
				s += stat();

			s += L"%>\r\n";

			CString Goto1;
			Goto1.Format(L"goto %s\r\n", label.GetString());
			s += Goto1;

			CString ifEnd;
			ifEnd.Format(L"%s:\r\n", label_2.GetString());
			s += ifEnd;
		}
	}

	else if (tok.lookahead == Do)
	{
		double r;

		//s += tok.curToken;
		match(Do);

		CString label = tok.newLabel();
		s += label;
		s += L":\r\n";		

		CString label_2 = tok.newLabel();

		StrCpyW(tok.ContinuePoint, label.GetString());
		StrCpyW(tok.BreakPoint, label_2.GetString());

		if (StrCmpW(tok.curToken, L"{") == 0)
		{
			s += L"<%\r\n";
			
			if (StrCmpW(tok.curToken, L"{") == 0)
				s += compoundState();

			else
				s += stat();

			s += L"%>\r\n";

			//s += tok.curToken;
			match(While);

			CString init;
			//CString reverse;

			if (StrCmpW(tok.curToken, L"(") == 0)
			{
				//s += tok.curToken;
				match(tok.lookahead);

				init = expr(&r);
				//reverse.Format(L"( %s )==0", init.GetString());

				CString doGoto;
				doGoto.Format(L"if %s goto %s\r\n", init.GetString(), label_2.GetString());
				s += doGoto;

				//s += tok.curToken;
				match(tok.lookahead);
			}

			CString Goto1;
			Goto1.Format(L"goto %s\r\n", label.GetString());
			s += Goto1;

			CString doEnd;
			doEnd.Format(L"%s:\r\n", label_2.GetString());
			s += doEnd;

			if (StrCmpW(tok.curToken, L";") == 0)
			{
				match(tok.lookahead);
			}
		}
	}

	return s;
}

CString shExpr::forInitStat()
{	
	double second;
	CString s = simpleDeclar();

	if(s.IsEmpty())
		s += expressionStat(&second);

	return s;
	///////////////////////////////////////////
}

CString shExpr::jumpStat()
{
	CString s;

	if (tok.lookahead == Break)
	{
		//s += tok.curToken;
		match(Break);

		WCHAR* cbp = tok.findBreakPoint();

		CString Goto1;
		Goto1.Format(L"goto %s\r\n", cbp);
		s += Goto1;

		if (StrCmpW(tok.curToken, L";") == 0)
		{
			//s += L"\r\n";
			match(tok.lookahead);
		}
	}

	else if (tok.lookahead == Continue)
	{
		//s += tok.curToken;
		match(Continue);

		WCHAR* ccp = tok.findContinuePoint();

		CString Goto1;
		Goto1.Format(L"goto %s\r\n", ccp);
		s += Goto1;

		if (StrCmpW(tok.curToken, L";") == 0)
		{
			//s += L"\r\n";
			match(tok.lookahead);
		}

	}

	else if (tok.lookahead == Return)
	{
		double r;
		s += L"ret ";
		match(Return);

		s += expr(&r);

		if (StrCmpW(tok.curToken, L";") == 0)
		{
			s += L"\r\n";
			match(tok.lookahead);
		}
	}

	else if (tok.lookahead == Goto)
	{
		s += tok.curToken;
		match(Goto);

		if (tok.lookahead == Identifier)
			match(Identifier);
	}

	return s;
}

CString shExpr::declarationStat()
{
	CString s = blockDeclar();
	return s;
}

CString shExpr::tryBlock()
{
	return NULL;
}

CString shExpr::qualifiedId()
{
	CString s = nestedNameSpecifier();

	if (tok.lookahead == Template)
	{
		s += tok.curToken;
		match(Template);

		s += nestedNameSpecifier();
	}

	return s;
}

CString shExpr::classOrNamespaceName()
{
	CString s=className();
	s += namespaceName();

	return s;
}

CString shExpr::initDeclaratorList()
{
	CString s;
	CString r = initDeclarator();
	s += varType + r;
	
	while (1)
	{
		if (StrCmpW(tok.curToken, L",") == 0)
		{
			match(tok.lookahead);

			r = initDeclarator();
			s += varType + r;
		}

		else
			break;
	}	

	return s;
}

CString shExpr::initDeclarator()
{
	CString s = declarator();

	/////////////////////////////////////////////////////

	if (isClassDeclParen)
	{		
		//shClassDeclInfo* vcTable = tok.findClassDeclStack((LPWSTR)strucName.GetString());
		//LocalVarCont* vc = vcTable->findVar((LPWSTR)strucName.GetString());
		Node<LocalVarCont>* vc = tok.structInfo.GetPN();
		
		if (vc)
		{
			LocalVarCont* vcMember = new LocalVarCont;

			StrCpyW(vcMember->name, (LPWSTR)varName.GetString());
			
			if (tok.isConst)
				vcMember->isConst = TRUE;
			else
				vcMember->isConst = FALSE;

			tok.isConst = FALSE;
			tok.isStatic = FALSE;

			vcMember->dimLimit = dimLimitVar;

			double second;
			CString r = initializer(&second);
			s += r;

			StrCpyW(vcMember->type, tok.currType);

			tok.structInfo.ParentInsertChild(*vcMember);			
			
			//vc->SetSibling(node);
			//tok.vcCurrent->insertVar(vcMember);

			s += "\r\n";
		}
	}

	else
	{
		LocalVarCont* vc = new LocalVarCont;

		StrCpyW(vc->name, (LPWSTR)varName.GetString());

		if (tok.isConst)
			vc->isConst = TRUE;
		else
			vc->isConst = FALSE;

		tok.isConst = FALSE;
		tok.isStatic = FALSE;

		vc->dimLimit = dimLimitVar;

		double second;
		CString r = initializer(&second);
		s += r;

		StrCpyW(vc->type, tok.currType);

		tok.putLCVarStack(vc);

		if (tok.stackHead->next)
		{
			vc->ptr = tok.stackHead->next->szBuffPos;


			if (dimLimitVar == 0)
			{
				if (tok.isExecuting)
					memcpy(tok.stackHead->next->szBuff + vc->ptr, &second, sizeof(double));
			}
			tok.stackHead->next->szBuffPos += ((vc->dimLimit + 1) * 8);
		}

		//varName.Empty();

		s += "\r\n";
	}
	
	return s;
}

CString shExpr::className()
{
	CString s;

	if (tok.lookahead == Identifier)
	{
		s += tok.curToken;
		match(Identifier);
	}

	//template id
	////////////////////////////////////////

	return s;
}

CString shExpr::nestedNameSpecifier()
{
	CString s = classOrNamespaceName();

	if (StrCmpW(tok.curToken, L"::") == 0)
	{
		s += tok.curToken;
		match(tok.lookahead);

		if (tok.lookahead == Template)
		{
			s += tok.curToken;
			match(tok.lookahead);

			s += nestedNameSpecifier();
		}

		s += nestedNameSpecifier();
	}

	return s;
}

CString shExpr::classKey()
{
	CString s;

	if (StrCmpW(tok.curToken, L"class") == 0)
	{
		StrCpyW(tok.currType, tok.curToken);
		s += tok.curToken;
		match(tok.lookahead);
	}

	else if (StrCmpW(tok.curToken, L"struct") == 0)
	{
		tok.isStrucName = TRUE;
		StrCpyW(tok.currType, tok.curToken);
		s += tok.curToken;
		match(tok.lookahead);
	}

	else if (StrCmpW(tok.curToken, L"union") == 0)
	{
		StrCpyW(tok.currType, tok.curToken);
		s += tok.curToken;
		match(tok.lookahead);
	}

	return s;
}

CString shExpr::classHead()
{
	CString s;
	s = classKey();
	
	if (!s.IsEmpty())
	{
		if (tok.lookahead == Identifier)
		{
			//CString id = tok.curToken;
			strucName = tok.curToken;
			strucName += L"_x";

			match(Identifier);

			s = strucName + L" " + L"STRUCT\r\n";
		}

		CString nest = nestedNameSpecifier();

		if (!nest.IsEmpty())
		{
			s += nest;

			if (tok.lookahead == Identifier)
			{
				s += tok.curToken;
				match(Identifier);
			}

			//////////////////////////////////////////////////
		}
	}

	return s;
}

CString shExpr::constantInitializer()
{
	CString s;

	if (StrCmpW(tok.curToken, L"=") == 0)
	{
		double result;
		s = constantExpr(&result);
	}

	return s;
}

CString shExpr::pureSpecifier()
{
	CString s;
	if (StrCmpW(tok.curToken, L"=") == 0)
	{
		s += tok.curToken;
		match(tok.lookahead);

		if (tok.lookahead == Decimal_literal && StrCmpW(tok.curToken, L"0") == 0)
		{
			s += tok.curToken;
			match(Decimal_literal);
		}
	}

	return s;
}

CString shExpr::memberDeclarator()
{
	CString s = declarator();

	if (!s.IsEmpty())
	{
		CString pure = pureSpecifier();
		s += pure;

		CString constInit = constantInitializer();
		s += constInit;
	}

	else if (tok.lookahead == Identifier)
	{
		s += tok.curToken;
		match(Identifier);

		if (StrCmpW(tok.curToken, L":") == 0)
		{
			s += tok.curToken;
			match(tok.lookahead);

			double result;
			s += conditionalExpr(&result);
		}
	}

	return s;
}

CString shExpr::memberDeclaratorList()
{
	CString s = memberDeclarator();

	while (1)
	{
		if (StrCmpW(tok.curToken, L",") == 0)
		{
			s += tok.curToken;
			match(tok.lookahead);

			s += memberDeclarator();
		}

		else
			break;
	}

	return s;
}

CString shExpr::memberDeclaration()
{
	CString s=declarationSeq();	

	if (!s.IsEmpty())
	{
		CString memberDeclList = memberDeclaratorList();
		s += memberDeclList;

		if (StrCmpW(tok.curToken, L";") == 0)
		{
			s += tok.curToken;
			match(tok.lookahead);
		}
	}

	return s;
	///////////////////////////////////////////////////////
}

CString shExpr::memberSpecification()
{
	CString s = memberDeclaration();

	if (!s.IsEmpty())
	{
		s += memberDeclaration();
	}

	return s;
}

CString shExpr::accessSpecifier()
{
	CString s;
	if (StrCmpW(tok.curToken, L"private") == 0)
	{
		s += tok.curToken;
		match(tok.lookahead);
	}

	else if (StrCmpW(tok.curToken, L"protected") == 0)
	{
		s += tok.curToken;
		match(tok.lookahead);
	}

	else if (StrCmpW(tok.curToken, L"protected") == 0)
	{
		s += tok.curToken;
		match(tok.lookahead);
	}

	return s;
}

CString shExpr::classSpecifier()
{
	CString s = classHead();
	
	if (!s.IsEmpty())
	{		
		if (StrCmpW(tok.curToken, L"{") == 0)
		{
			Node<LocalVarCont>* startNode=tok.structInfo.GetPN();
			LocalVarCont* vc1 = new LocalVarCont;
			
			CString add;
			add.Format(L"%c", 'x');
			strucName = strucName + pointerMark;// +add;

			StrCpyW(vc1->name, strucName.GetString());
			strucEndName = strucName;

			StrCpyW(vc1->type, tok.currType);

			//Node<LocalVarCont>* node = new Node<LocalVarCont>(*vc1);			
			tok.structInfo.ParentInsertChild(*vc1);
			
			Node<LocalVarCont>* sPn = tok.structInfo.findStructInfo(startNode, vc1->name);
			tok.structInfo.SetPN(sPn);

			//s += tok.curToken;
			match(tok.lookahead);

			BOOL isPreClassDeclParen = isClassDeclParen;
			
			isClassDeclParen = TRUE;
			CString memberSpec = memberSpecification();
			isClassDeclParen = isPreClassDeclParen;

			s += memberSpec;

			CString end;
			end.Format(L"%s ENDS\r\n", vc1->name);
			s += end;
			
			paraVarName.Empty();			

			if (StrCmpW(tok.curToken, L"}") == 0)
			{				
				match(tok.lookahead);
				tok.structInfo.SetPN(startNode);						

				if (StrCmpW(tok.curToken, L";") == 0)
					match(tok.lookahead);
			}

			else
			{
				CString error;
				error.Format(L"라인 %d: %s 앞쪽에서 토큰 에러입니다.!!!", tok.line, tok.curToken);
				AfxMessageBox(error);

				exit(0);
			}

		}
	}
	
	return s;
}

CString shExpr::directAbstractDeclarator()
{
	CString s;

	if (StrCmpW(tok.curToken, L"(") == 0)
	{
		s += tok.curToken;
		match(tok.lookahead);

		s += abstractDeclarator();

		if (StrCmpW(tok.curToken, L")") == 0)
		{
			s += tok.curToken;
			match(tok.lookahead);
		}

		else
		{
			CString error;
			error.Format(L"라인 %d: %s 앞쪽에서 토큰 에러입니다.!!!", tok.line, tok.curToken);
			AfxMessageBox(error);

			exit(0);
		}

	}

	if (!s.IsEmpty())
	{
		while (1)
		{
			if (StrCmpW(tok.curToken, L"(") == 0)
			{
				match(tok.lookahead);

				s += parameterDeclarationClause();

				if (StrCmpW(tok.curToken, L")") == 0)
					match(tok.lookahead);

				else
				{
					CString error;
					error.Format(L"라인 %d: %s 앞쪽에서 토큰 에러입니다.!!!", tok.line, tok.curToken);
					AfxMessageBox(error);

					exit(0);
				}


				s += cvQualifierSeq();			
			}

			else if (StrCmpW(tok.curToken, L"[") == 0)
			{
				match(tok.lookahead);

				s += parameterDeclarationClause();

				if (StrCmpW(tok.curToken, L"]") == 0)
					match(tok.lookahead);

				else
				{
					CString error;
					error.Format(L"라인 %d: %s 앞쪽에서 토큰 에러입니다.!!!", tok.line, tok.curToken);
					AfxMessageBox(error);

					exit(0);
				}

			}

			else
				break;
		}
	}

	return s;
}

CString shExpr::parameterDeclarationClause()
{
	CString s = parameterDeclarationList();
	
	if (StrCmpW(tok.curToken, L"...") == 0)
	{
		s += tok.curToken;
		match(tok.lookahead);
	}

	else if (StrCmpW(tok.curToken, L",") == 0)
	{
		s += tok.curToken;
		match(tok.lookahead);

		if (StrCmpW(tok.curToken, L"...") == 0)
		{
			s += tok.curToken;
			match(tok.lookahead);
		}
	}

	return s;
}

CString shExpr::parameterDeclarationList()
{
	CString s = parameterDeclaration();

	while (1)
	{
		if (StrCmpW(tok.curToken, L",") == 0)
		{
			s += L"\r\n";
			match(tok.lookahead);
			s += parameterDeclaration();
			continue;
		}

		else
			break;
	}

	return s;
}

CString shExpr::parameterDeclaration()
{
	CString s;
	CString type = declSpecifierSeq();

	if (!type.IsEmpty())
	{
		if (tok.isStatic)
			s += L"var ";

		else if (!tok.isConst)
			s += L"let ";

		else if (tok.isConst)
			s += L"const ";

		CString var = declarator();

		LocalVarCont* vc = new LocalVarCont;
		StrCpyW(vc->name, (LPWSTR)varName.GetString());
		
		s += var;

		if (tok.isConst)
			vc->isConst = TRUE;
		else
			vc->isConst = FALSE;

		tok.isConst = FALSE;
		tok.isStatic = FALSE;		
		
		CString r = NULL;
				
		vc->ptr = tok.stackHead->next->szBuffPos;

		StrCpyW(vc->type, tok.currType);
		
		s += r;		

		//StrCpyW(tok.currType, L"");

		tok.putLCVarStack(vc);		

		vc->dimLimit = dimLimitVar;

		tok.stackHead->next->szBuffPos += ((vc->dimLimit + 1) * 8);

		//s += "\r\n";
		if (StrCmpW(tok.curToken, L"=") == 0)
		{
			s += tok.curToken;
			match(tok.lookahead);
			
			double second;
			r = assignmentExpr(&second);			

			if (dimLimitVar == 0)
			{
				if (tok.isExecuting)
					memcpy(tok.stackHead->next->szBuff + vc->ptr + dimLimitVar * 8, &second, sizeof(double));				
			}
		}

		else if(StrCmpW(tok.curToken, L",") == 0 || StrCmpW(tok.curToken, L")")==0)
		{
			s += L"= pop()";
		}
	}

	///////////////////////////////////////////////
	
	if (!s.IsEmpty())
		paraVarName = s + L"\r\n" + paraVarName;
	
	///////////////////////////////////////////////////////////
	s = paraVar = paraVarName;
	//paraVarName.Empty();

	return s;
}

CString shExpr::functionDefinition()
{
	CString s = declSpecifierSeq();
	s += declarator();

	//////////////////////////////////////

	s += functionBody();

	return s;
}

CString shExpr::functionBody()
{
	CString s = compoundState();

	return s;
}
////////////////////////////////////////////////////
///////////////////////////////////////////////////
CString shExpr::initializer(double* result)
{
	CString s;

	if (StrCmpW(tok.curToken, L"=") == 0)
	{
		//s += tok.curToken;
		if (dimLimitVar == 0)
		{
			s += tok.curToken;
		}

		else
			s += L"\r\n";

		match(tok.lookahead);

		s += initializerClause(result);
	}
	////////////////////////////////////////////////////////
	else if (StrCmpW(tok.curToken, L"(") == 0)
	{		
		s += tok.curToken;
		match(tok.lookahead);

		s += expressionList(result);

		if (StrCmpW(tok.curToken, L")") == 0)
		{
			s += tok.curToken;
			match(tok.lookahead);
		}

		else
		{
			CString error;
			error.Format(L"라인 %d: %s 앞쪽에서 토큰 에러입니다.!!!", tok.line, tok.curToken);
			AfxMessageBox(error);

			exit(0);
		}

	}
	
	return s;
}

CString shExpr::initializerClause(double* result)
{
	CString s;
	
	if (StrCmpW(tok.curToken, L"{") == 0)
	{
		//s += tok.curToken;

		match(tok.lookahead);

		if (StrCmpW(tok.curToken, L"}") != 0)
		{
			//s += tok.curToken;
			//match(tok.lookahead);

			s += initializerList(result);

			if (StrCmpW(tok.curToken, L"}") == 0)
			{
				//s += tok.curToken;
				match(tok.lookahead);
			}

			else
			{
				CString error;
				error.Format(L"라인 %d: %s 앞쪽에서 토큰 에러입니다.!!!", tok.line, tok.curToken);
				AfxMessageBox(error);

				exit(0);
			}

		}

		else if (StrCmpW(tok.curToken, L"}") == 0)
		{
			s += tok.curToken;
			match(tok.lookahead);
		}
	}

	s += assignmentExpr(result);
	
	return s;
}

CString shExpr::initializerList(double* result)
{
	CString s;
	int count = 0;
	
	if (dimLimitVar != 0 && dimLimitVar != -100)
	{
		CString countStr;
		countStr.Format(L"%d", count);

		s += varName + L"[" + countStr + L"]" + L"=";

		count++;
	}

	if (dimLimitVar == -100)
	{
		CString error;
		error.Format(L"라인 %d : 배열 변수 %s 를 초기화 하기 위해서 배열 수가 숫자이어야 합니다!!!", tok.line, varName.GetString());
		AfxMessageBox(error);

		exit(0);
	}

	double second;

	s += initializerClause(&second);

	while (1)
	{
		if (StrCmpW(tok.curToken, L",") == 0)
		{
			if (count > dimLimitVar)
			{
				CString error;
				error.Format(L"라인 %d : 배열 변수인 %s 의 배열 할당 개수가 %d로 %d를 초과하였습니다!!!", tok.line, varName.GetString(), count, dimLimitVar);
				AfxMessageBox(error);

				exit(0);
			}

			s += L"\r\n";
			match(tok.lookahead);

			if (dimLimitVar != 0 && dimLimitVar != -100)
			{
				CString countStr;
				countStr.Format(L"%d", count);

				s += varName + L"[" + countStr + L"]" + L"=";

				count++;
			}

			s += initializerClause(&second);

			continue;
		}

		else
			break;
	}
	
	return s;
}

CString shExpr::parsePart(WCHAR* s, double* second)
{	
	int prev = tok.curPos;
	WCHAR* prevCont = &tok.source[tok.curPos];

	CString r = expr(second);
	tok.curPos = prev;

	return r;
}

CString shExpr::addTempVariable(CString prefix)
{
	CString s;

	CString Prefix;
	Prefix.Format(L"temp_%d", addNumber);
	addNumber++;

	s += Prefix;

	return s;
}
