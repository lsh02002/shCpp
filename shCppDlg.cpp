
// shCppDlg.cpp: 구현 파일
//

#include "pch.h"
#include "framework.h"
#include "shCpp.h"
#include "shCppDlg.h"
#include "afxdialogex.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// 응용 프로그램 정보에 사용되는 CAboutDlg 대화 상자입니다.

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ABOUTBOX };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

// 구현입니다.
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialogEx(IDD_ABOUTBOX)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()


// CshCppDlg 대화 상자



CshCppDlg::CshCppDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_SHCPP_DIALOG, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CshCppDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_STR_EDIT, m_ctrEdit);
	DDX_Control(pDX, IDC_RESULT_EDIT, strResutl);
}

BEGIN_MESSAGE_MAP(CshCppDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDC_RUN, &CshCppDlg::OnBnClickedRun)
	ON_EN_CHANGE(IDC_STR_EDIT, &CshCppDlg::OnEnChangeStrEdit)
	ON_EN_CHANGE(IDC_RESULT_EDIT, &CshCppDlg::OnEnChangeResultEdit)
	ON_BN_CLICKED(IDC_OPEN_EXE, &CshCppDlg::OnClickedOpenExe)
END_MESSAGE_MAP()


// CshCppDlg 메시지 처리기

BOOL CshCppDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// 시스템 메뉴에 "정보..." 메뉴 항목을 추가합니다.

	// IDM_ABOUTBOX는 시스템 명령 범위에 있어야 합니다.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != nullptr)
	{
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		ASSERT(bNameValid);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// 이 대화 상자의 아이콘을 설정합니다.  응용 프로그램의 주 창이 대화 상자가 아닐 경우에는
	//  프레임워크가 이 작업을 자동으로 수행합니다.
	SetIcon(m_hIcon, TRUE);			// 큰 아이콘을 설정합니다.
	SetIcon(m_hIcon, FALSE);		// 작은 아이콘을 설정합니다.

	// TODO: 여기에 추가 초기화 작업을 추가합니다.
	WCHAR fname[255];
	CString f;
	
	CString temp = GetCommandLine();

	AfxExtractSubString(f, temp, 1, ' ');
	StrCpyW(fname, f.GetString());
	
	if (StrCmpW(fname, L"") == 0)
		return TRUE;

	CFile fi;
	if (0 != fi.Open(fname, CFile::modeRead | CFile::typeUnicode))
	{
		size_t wcharCount = (size_t)(fi.GetLength() / sizeof(WCHAR));

		expr.tok.source = new WCHAR[wcharCount + 1];
		fi.Read(expr.tok.source, fi.GetLength());

		expr.tok.source[wcharCount] = L'\0';

		fi.Close();
	}

	m_ctrEdit.SetWindowText(expr.tok.source);
	m_ctrEdit.UpdateData(TRUE);

	return TRUE;  // 포커스를 컨트롤에 설정하지 않으면 TRUE를 반환합니다.
}

void CshCppDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialogEx::OnSysCommand(nID, lParam);
	}
}

// 대화 상자에 최소화 단추를 추가할 경우 아이콘을 그리려면
//  아래 코드가 필요합니다.  문서/뷰 모델을 사용하는 MFC 애플리케이션의 경우에는
//  프레임워크에서 이 작업을 자동으로 수행합니다.

void CshCppDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // 그리기를 위한 디바이스 컨텍스트입니다.

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// 클라이언트 사각형에서 아이콘을 가운데에 맞춥니다.
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// 아이콘을 그립니다.
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
	}
}

// 사용자가 최소화된 창을 끄는 동안에 커서가 표시되도록 시스템에서
//  이 함수를 호출합니다.
HCURSOR CshCppDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}



void CshCppDlg::OnBnClickedRun()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	static TCHAR BASED_CODE szFilter[] = _T("C 파일(*.c) | *.c;*.c |모든파일(*.*)|*.*||");
	CFileDialog dlg(TRUE, _T("*.c"), _T("C File"), OFN_HIDEREADONLY, szFilter);

	if (IDOK == dlg.DoModal())
	{
		CString pathName = dlg.GetPathName();

		CFile fi;
		if (0 != fi.Open(pathName, CFile::modeRead | CFile::typeUnicode))
		{
			size_t wcharCount = (size_t)(fi.GetLength() / sizeof(WCHAR));

			expr.tok.source = new WCHAR[wcharCount + 1];
			fi.Read(expr.tok.source, fi.GetLength());
			
			expr.tok.source[wcharCount] = L'\0';

			fi.Close();
		}

		CString source = expr.tok.source;

		//	expr.tok.setSource(L"int add(int df=333, int tt=444){ int d=4444; } int sub(){ int b=4444; }");
		expr.tok.curPos = 0;
		expr.tok.lookahead = expr.tok.getToken();
////////////////////////////////////////////////////////////////////////////////				
		if (expr.tok.lookahead == Unicode_Mark)
			expr.match(Unicode_Mark);
		
		CString s;
		LocalVarCont rootVar;
		StrCpyW(rootVar.name, L"global");
		expr.tok.structInfo.SetRoot(rootVar);		

		expr.tok.insertLCVarStackTable();
		StrCpyW(expr.tok.stackHead->next->currFuncName, L"global");
		s += expr.statSeq();
		s += "ENDALL\r\n";
		expr.tok.deleteRecentLCVarStackTable();

		//expr.tok.popClassDeclStack();
		expr.tok.structInfo.PrintChild();
		
///////////////////////////////////////////////////////////////////////////////////		
		m_ctrEdit.SetWindowText(source);
		m_ctrEdit.UpdateWindow();

		strResutl.SetWindowTextW(s);
		strResutl.UpdateData(TRUE);

		if (_putenv("TMP=") != 0) {
			AfxMessageBox(L"Could not remove TMP environment variable.\n");
		}

		fname=_wtempnam(L"D:\\tmp", L"temp_lsh");
		
		CFile fi1;
		USHORT nShort = 0xfeff;
		if (0 != fi1.Open(fname, CFile::modeCreate | CFile::modeWrite))
		{
			fi1.Write(&nShort, 2);
			fi1.Write(s, s.GetLength() * 2);
			fi1.Close();
		}
	}
}

void CshCppDlg::OnEnChangeStrEdit()
{
	// TODO:  RICHEDIT 컨트롤인 경우, 이 컨트롤은
	// CDialogEx::OnInitDialog() 함수를 재지정 
	//하고 마스크에 OR 연산하여 설정된 ENM_CHANGE 플래그를 지정하여 CRichEditCtrl().SetEventMask()를 호출하지 않으면
	// 이 알림 메시지를 보내지 않습니다.

	// TODO:  여기에 컨트롤 알림 처리기 코드를 추가합니다.
}

void CshCppDlg::OnEnChangeResultEdit()
{
	// TODO:  RICHEDIT 컨트롤인 경우, 이 컨트롤은
	// CDialogEx::OnInitDialog() 함수를 재지정 
	//하고 마스크에 OR 연산하여 설정된 ENM_CHANGE 플래그를 지정하여 CRichEditCtrl().SetEventMask()를 호출하지 않으면
	// 이 알림 메시지를 보내지 않습니다.

	// TODO:  여기에 컨트롤 알림 처리기 코드를 추가합니다.
}

void CshCppDlg::OnClickedOpenExe()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	ShellExecute(NULL, L"open", L"C:\\Users\\seho\\OneDrive\\문서\\source\\repos\\shRunner\\x64\\Debug\\shRunner.exe", fname, NULL, SW_NORMAL);
}

