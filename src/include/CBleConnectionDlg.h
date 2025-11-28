#pragma once


// CBleConnectionDlg 对话框

class CBleConnectionDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CBleConnectionDlg)

public:
	CBleConnectionDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~CBleConnectionDlg();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_BLE_CONNECTION_DLG };
#endif

public:
	CString PortName() const {return m_portName; }
	CString SlaveAddress() const {return m_slaveAddress; }
protected:
	CListCtrl m_slaveList;
	CString m_portName;
	CString m_slaveAddress;


	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	afx_msg void OnBnClickedRefresh();

	CComboBox m_portNames;
	virtual void OnOK();
};
