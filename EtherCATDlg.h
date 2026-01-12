// EtherCATDlg.h : header file
//

#pragma once

// CEtherCATDlg dialog
class CEtherCATDlg : public CDialogEx
{
public:
	CEtherCATDlg(CWnd* pParent = nullptr);	// standard constructor

#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ETHERCAT_DIALOG };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support

	// ===================== VIEW / GRID MODE =====================
	void EnterGridMode();
	void ExitGridMode();
	void HideAllGridText();


	afx_msg void OnViewGrid();
	afx_msg void OnViewNormal();

	// ===================== PAGINATION =====================
	afx_msg void OnBnClickedPrevPage();
	afx_msg void OnBnClickedNextPage();

	// ===================== STATE =====================
	bool m_bGridMode = false;
	int  m_nCurrentPage = 0;

protected:
	HICON m_hIcon;

	// Generated message map functions
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();

	DECLARE_MESSAGE_MAP()

public:
	// ===================== EXISTING UI HANDLERS =====================
	afx_msg void OnTvnSelchangedTree1(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnLvnItemchangedList1(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnStnClickedGridContainer();
	afx_msg void OnBnClickedNodeTile12();
	afx_msg void OnBnClickedNodeTile4();
	afx_msg void OnBnClickedNodeTile2();
	afx_msg void OnBnClickedNodeTile1();
	afx_msg void OnBnClickedNodeTile10();
	afx_msg void OnBnClickedNodeTile6();
	afx_msg void OnStnClickedNodeProperties();
};
