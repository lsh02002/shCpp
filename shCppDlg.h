
// shCppDlg.h: 헤더 파일
//

#pragma once

#include "shExpr.h"
// CshCppDlg 대화 상자
class CshCppDlg : public CDialogEx
{
// 생성입니다.
public:
	CshCppDlg(CWnd* pParent = nullptr);	// 표준 생성자입니다.

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_SHCPP_DIALOG };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 지원입니다.

public:
	WCHAR* fname;
	CString s;
	shExpr expr;
	CEdit m_ctrEdit;
	CEdit strResutl;
// 구현입니다.
protected:
	HICON m_hIcon;

	// 생성된 메시지 맵 함수
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedRun();
	afx_msg void OnEnChangeStrEdit();
	afx_msg void OnEnChangeResultEdit();
	afx_msg void OnClickedOpenExe();
};
