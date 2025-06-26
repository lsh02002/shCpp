#pragma once

#include "shToken.h"

class shExpr
{

public:
	int addNumber;

	shToken tok;

	int dimLimitVar;

	CString switchCondition;

	CString paraVar;

	BOOL bvoidMainFunc;
	BOOL isPara;

	CString firstStructingVar;

	CString structPrimaryVarName;
	CString primaryVarName;

	CString pointerMark;

	CString varType;
	CString varName;
	
	CString strucName;
	CString strucEndName;

	CString procName;
	CString procEndName;
	CString paraVarName;
	CString fn;

	BOOL isClassDeclParen;

public:
	shExpr();
	CString addTempVariable(CString prefix);
	
	void match(int t);
	CString parsePart(WCHAR* s, double* second);
	CString primaryExpr(double* result);
	CString postfixExpr(double* result);
	CString multiplicativeExpr(double* result);
	CString pmExpr(double* result);
	CString additiveExpr(double* result);
	CString shiftExpr(double* result);
	CString relationalExpr(double* result);
	CString equalityExpr(double* result);
	CString andExpr(double* result);
	CString exclusiveOrExpr(double* result);
	CString inclusiveOrExpr(double* result);
	CString logicalAndExpr(double* result);
	CString logicalOrExpr(double* result);
	CString conditionalExpr(double* result);
	CString assignmentExpr(double* result);
	CString expr(double* result);
	CString constantExpr(double* result);
	CString expressionList(double* result);
	CString unaryExpr(double* result);
	CString castExpr(double* result);	
	CString idExpression();
	CString unqualifiedId();
	CString qualifiedId();

	//******************************************
	//I added this!!!!!
	CString expressionListReverse(double* result);
	//******************************************

public:
	CString stat();
	CString labeledStat();
	CString expressionStat(double* result);
	CString compoundState();
	CString selectionStat();
	CString iterationStat();
	CString jumpStat();
	CString declarationStat();
	CString tryBlock();
	CString statSeq();
	CString condition();
	CString forInitStat();	

public:
	CString initDeclaratorList();
	CString initDeclarator();
	CString declarator();
	CString directDeclarator();
	CString ptrOperator();
	CString cvQualifierSeq();
	CString cvQaulifier();
	CString declaratorId();
	CString typeId();
	CString typeSpecifierSeq();
	CString abstractDeclarator();
	CString directAbstractDeclarator();
	CString parameterDeclarationClause();
	CString parameterDeclarationList();
	CString parameterDeclaration();
	CString functionDefinition();
	CString functionBody();
	CString initializer(double* result);
	CString initializerClause(double* result);
	CString initializerList(double* result);

public:
	CString declarationSeq();
	CString declaration();
	CString blockDeclar();
	CString simpleDeclar();
	CString declSpecifier();
	CString declSpecifierSeq();
	CString storageClassIdentifier();
	CString funcSpecifier();
	CString typedefName();
	CString typeSpecifier();
	CString simpleTypeSpecifier();
	CString typeName();
	CString elaboratedTypeSpecifier();
	CString enumName();
	CString enumSpecifier();
	CString enumList();
	CString enumDefinition();
	CString enumerator();
	CString namespaceName();
	CString originalNamespaceName();
	CString namespaceDefinition();
	CString namedNamespaceDefinition();
	CString originalNamespaceDefinition();
	CString extensionNamespaceDefinition();
	CString unnamedNamespaceDefinition();
	CString namespaceBody();
	CString namespaceAlias();
	CString namespaceAliasDefinition();
	CString qualifiedNamespaceSpecifier();
	CString usingDeclar();
	CString usingDirective();
	CString asmDefinition();
	CString linkageSpecification();
	CString className();
	CString classOrNamespaceName();
	CString nestedNameSpecifier();

/////////////////////////////////////////////

	CString classKey();
	CString classHead();
	CString constantInitializer();
	CString pureSpecifier();
	CString memberDeclarator();
	CString memberDeclaratorList();
	CString memberDeclaration();
	CString memberSpecification();
	CString accessSpecifier();
	CString classSpecifier();
};

