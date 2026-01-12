// EtherCATDlg.cpp : implementation file
//

#include "pch.h"
#include "framework.h"
#include "EtherCAT.h"
#include "EtherCATDlg.h"
#include "afxdialogex.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// ================= ABOUT DIALOG =================

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ABOUTBOX };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialogEx(IDD_ABOUTBOX) {}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()

// ================= MAIN DIALOG =================

CEtherCATDlg::CEtherCATDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_ETHERCAT_DIALOG, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CEtherCATDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CEtherCATDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_QUERYDRAGICON()

	// ===== VIEW SWITCHING =====
	ON_COMMAND(ID_VIEW_GRID, &CEtherCATDlg::OnViewGrid)
	ON_COMMAND(ID_VIEW_NORMAL, &CEtherCATDlg::OnViewNormal)

	// ===== TILE HANDLER =====
	ON_BN_CLICKED(IDC_NODE_TILE2, &CEtherCATDlg::OnBnClickedNodeTile2)
END_MESSAGE_MAP()

// =================================================
// ===== ADDED: GLOBAL GRID-TEXT HIDE HELPER =====
// =================================================
void CEtherCATDlg::HideAllGridText()
{
	// Hide all status texts
	for (int n = 0; n < 12; ++n)
	{
		if (CWnd* p = this->GetDlgItem(IDC_NODE_STATUS_BASE + n))
			p->ShowWindow(SW_HIDE);
	}

	// Hide all AI, DI, DO controls using n*10 pattern (same as EnterGridMode)
	for (int n = 0; n < 12; ++n)
	{
		for (int i = 0; i < 4; ++i)
		{
			if (CWnd* p = this->GetDlgItem(IDC_NODE_AI_BASE + n * 10 + i))
				p->ShowWindow(SW_HIDE);

			if (CWnd* p = this->GetDlgItem(IDC_NODE_DI_BASE + n * 10 + i))
				p->ShowWindow(SW_HIDE);

			if (CWnd* p = this->GetDlgItem(IDC_NODE_DO_BASE + n * 10 + i))
				p->ShowWindow(SW_HIDE);
		}
	}

	// Hide Node 11 & 12 specific controls
	GetDlgItem(IDC_NODE11_AI1)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_NODE11_AI2)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_NODE11_AO1)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_NODE11_AO2)->ShowWindow(SW_HIDE);

	GetDlgItem(IDC_NODE11_DI1)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_NODE11_DI2)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_NODE11_DI3)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_NODE11_DI4)->ShowWindow(SW_HIDE);

	GetDlgItem(IDC_NODE12_AI1)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_NODE12_AI2)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_NODE12_AO1)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_NODE12_AO2)->ShowWindow(SW_HIDE);

	GetDlgItem(IDC_NODE12_DI1)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_NODE12_DI2)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_NODE12_DI3)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_NODE12_DI4)->ShowWindow(SW_HIDE);
}


// ================= INIT =================

BOOL CEtherCATDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// About menu
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu)
	{
		CString strAboutMenu;
		if (strAboutMenu.LoadString(IDS_ABOUTBOX))
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	SetIcon(m_hIcon, TRUE);
	SetIcon(m_hIcon, FALSE);

	// ===== INITIAL STATE =====
	GetDlgItem(IDC_GRID_CONTAINER)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_BTN_PREV)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_BTN_NEXT)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STATIC_PAGE)->ShowWindow(SW_HIDE);
	// ===== Force-hide Node 11 & 12 AI + DI at startup =====
	GetDlgItem(IDC_NODE11_AI1)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_NODE11_AI2)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_NODE11_AO1)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_NODE11_AO2)->ShowWindow(SW_HIDE);

	GetDlgItem(IDC_NODE11_DI1)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_NODE11_DI2)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_NODE11_DI3)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_NODE11_DI4)->ShowWindow(SW_HIDE);

	GetDlgItem(IDC_NODE12_AI1)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_NODE12_AI2)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_NODE12_AO1)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_NODE12_AO2)->ShowWindow(SW_HIDE);

	GetDlgItem(IDC_NODE12_DI1)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_NODE12_DI2)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_NODE12_DI3)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_NODE12_DI4)->ShowWindow(SW_HIDE);

	// Hide all tiles (1-12) in default mode
	for (int i = 1; i <= 12; ++i)
	{
		if (CWnd* p = GetDlgItem(IDC_NODE_TILE1 + (i - 1)))
			p->ShowWindow(SW_HIDE);
	}

	// Hide all grid text
	HideAllGridText();

	// Show default UI
	if (CWnd* p = GetDlgItem(IDC_TREE1))
		p->ShowWindow(SW_SHOW);

	if (CWnd* p = GetDlgItem(IDC_LIST1))
		p->ShowWindow(SW_SHOW);

	if (CWnd* p = GetDlgItem(IDC_NODE_PROPERTIES))
		p->ShowWindow(SW_SHOW);

	return TRUE;
}

// ================= SYSTEM =================

void CEtherCATDlg::OnSysCommand(UINT nID, LPARAM lParam)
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

void CEtherCATDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this);

		SendMessage(WM_ICONERASEBKGND,
			reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
	}
}

HCURSOR CEtherCATDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

// ================= GRID / NORMAL VIEW =================

void CEtherCATDlg::OnViewGrid()
{
	m_bGridMode = true;
	EnterGridMode();
}

void CEtherCATDlg::OnViewNormal()
{
	m_bGridMode = false;
	ExitGridMode();
}

void CEtherCATDlg::EnterGridMode()
{
	// Hide normal UI
	if (CWnd* p = GetDlgItem(IDC_TREE1))
		p->ShowWindow(SW_HIDE);

	if (CWnd* p = GetDlgItem(IDC_LIST1))
		p->ShowWindow(SW_HIDE);

	if (CWnd* p = GetDlgItem(IDC_NODE_PROPERTIES))
		p->ShowWindow(SW_HIDE);

	// Show grid container
	if (CWnd* p = GetDlgItem(IDC_GRID_CONTAINER))
		p->ShowWindow(SW_SHOW);

	// Show all 12 tiles
	for (int i = 1; i <= 12; ++i)
	{
		if (CWnd* p = GetDlgItem(IDC_NODE_TILE1 + (i - 1)))
			p->ShowWindow(SW_SHOW);
	}

	// Show pagination
	if (CWnd* p = GetDlgItem(IDC_BTN_PREV))
		p->ShowWindow(SW_SHOW);

	if (CWnd* p = GetDlgItem(IDC_BTN_NEXT))
		p->ShowWindow(SW_SHOW);

	if (CWnd* p = GetDlgItem(IDC_STATIC_PAGE))
		p->ShowWindow(SW_SHOW);

	// Show all grid text
	for (int n = 0; n < 12; ++n)
	{
		if (CWnd* p = GetDlgItem(IDC_NODE_STATUS_BASE + n))
			p->ShowWindow(SW_SHOW);

		for (int i = 0; i < 4; ++i)
		{
			if (CWnd* p = GetDlgItem(IDC_NODE_AI_BASE + n * 10 + i))
				p->ShowWindow(SW_SHOW);

			if (CWnd* p = GetDlgItem(IDC_NODE_DI_BASE + n * 10 + i))
				p->ShowWindow(SW_SHOW);

			if (CWnd* p = GetDlgItem(IDC_NODE_DO_BASE + n * 10 + i))
				p->ShowWindow(SW_SHOW);
		}
	}

	// ===== Show Status text for Node 11 & 12 =====
	GetDlgItem(IDC_NODE_STATUS_BASE + 10)->ShowWindow(SW_SHOW);
	GetDlgItem(IDC_NODE_STATUS_BASE + 11)->ShowWindow(SW_SHOW);

	// ===== Show AI + DI text for Node 11 =====
	GetDlgItem(IDC_NODE11_AI1)->ShowWindow(SW_SHOW);
	GetDlgItem(IDC_NODE11_AI2)->ShowWindow(SW_SHOW);
	GetDlgItem(IDC_NODE11_AO1)->ShowWindow(SW_SHOW);
	GetDlgItem(IDC_NODE11_AO2)->ShowWindow(SW_SHOW);

	GetDlgItem(IDC_NODE11_DI1)->ShowWindow(SW_SHOW);
	GetDlgItem(IDC_NODE11_DI2)->ShowWindow(SW_SHOW);
	GetDlgItem(IDC_NODE11_DI3)->ShowWindow(SW_SHOW);
	GetDlgItem(IDC_NODE11_DI4)->ShowWindow(SW_SHOW);

	// ===== Show AI + DI text for Node 12 =====
	GetDlgItem(IDC_NODE12_AI1)->ShowWindow(SW_SHOW);
	GetDlgItem(IDC_NODE12_AI2)->ShowWindow(SW_SHOW);
	GetDlgItem(IDC_NODE12_AO1)->ShowWindow(SW_SHOW);
	GetDlgItem(IDC_NODE12_AO2)->ShowWindow(SW_SHOW);

	GetDlgItem(IDC_NODE12_DI1)->ShowWindow(SW_SHOW);
	GetDlgItem(IDC_NODE12_DI2)->ShowWindow(SW_SHOW);
	GetDlgItem(IDC_NODE12_DI3)->ShowWindow(SW_SHOW);
	GetDlgItem(IDC_NODE12_DI4)->ShowWindow(SW_SHOW);
}

void CEtherCATDlg::ExitGridMode()
{
	// Hide grid container
	GetDlgItem(IDC_GRID_CONTAINER)->ShowWindow(SW_HIDE);

	// Hide all 12 tiles
	for (int i = 1; i <= 12; ++i)
	{
		if (CWnd* p = GetDlgItem(IDC_NODE_TILE1 + (i - 1)))
			p->ShowWindow(SW_HIDE);
	}

	// Hide pagination
	GetDlgItem(IDC_BTN_PREV)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_BTN_NEXT)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STATIC_PAGE)->ShowWindow(SW_HIDE);

	// Hide all grid text
	HideAllGridText();

	// Show default UI
	GetDlgItem(IDC_TREE1)->ShowWindow(SW_SHOW);
	GetDlgItem(IDC_LIST1)->ShowWindow(SW_SHOW);
	GetDlgItem(IDC_NODE_PROPERTIES)->ShowWindow(SW_SHOW);
}

// ================= TILE HANDLER =================

void CEtherCATDlg::OnBnClickedNodeTile2()
{
	// Placeholder – preserved behavior
}
