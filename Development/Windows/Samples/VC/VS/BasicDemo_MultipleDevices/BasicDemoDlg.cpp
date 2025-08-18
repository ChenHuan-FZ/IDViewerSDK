
// BasicDemoDlg.cpp : 实现文件
//

#include "stdafx.h"

#include "BasicDemo.h"
#include "BasicDemoDlg.h"
#include "afxdialogex.h"

#include <atlconv.h>
#include <memory>

//#ifdef _DEBUG
//#define new DEBUG_NEW
//#endif

#define VERSION_1320 "1.3.2.0"
#define VERSION_1330 "1.3.3.0"
#define VERSION_1400 "1.4.0.0"

// 用于应用程序“关于”菜单项的 CAboutDlg 对话框

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

// 对话框数据
	enum { IDD = IDD_ABOUTBOX };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

// 实现
protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnCbnSelchangeDeviceCombo();
};

CAboutDlg::CAboutDlg() : CDialogEx(CAboutDlg::IDD)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)

END_MESSAGE_MAP()

// CBasicDemoDlg 对话框


CBasicDemoDlg::CBasicDemoDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(CBasicDemoDlg::IDD, pParent)
	, m_bDeviceReady(FALSE)
	, m_bStartGrabbing(FALSE)
	, m_imageSaveType(Type_NONE)
	, m_pixelFormatComboVal(_T(""))
	, m_exposureEditValue(0)
	, m_gainEditValue(0)
	, m_frameRateEditValue(0)
	, m_focusLocationEditValue(0)
	,m_openedcount(0)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
	m_isopenedCamSN.push_back("empty");
	m_isopenedCamSN.push_back("empty");
	m_bStartGrabbing.push_back(false);
	m_bStartGrabbing.push_back(false);
	m_bThreadState.push_back(true);
	m_bThreadState.push_back(true);
}

void CBasicDemoDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_DEVICE_COMBO, m_ctrlDeviceCombo);
	DDX_Control(pDX, IDC_DISPLAY_STATIC, m_ImageControl);
	DDX_Control(pDX, IDC_DISPLAY_STATIC2, m_ImageControl_1);
	DDX_Control(pDX, IDC_SOFTWARE_TRIGGER_CHECK, m_STCheck);
	DDX_Control(pDX, IDC_CODTYPE_COMBO, m_ctrlDeviceCodeType);
	DDX_Control(pDX, IDC_EXPOSURE_EDIT, m_exposureEditControl);
	DDX_Text(pDX, IDC_EXPOSURE_EDIT, m_exposureEditValue);
	DDX_Control(pDX, IDC_GAIN_EDIT, m_gainEditControl);
	DDX_Text(pDX, IDC_GAIN_EDIT, m_gainEditValue);
	DDX_Control(pDX, IDC_FRAME_RATE_EDIT, m_frameRateEditControl);
	DDX_Text(pDX, IDC_FRAME_RATE_EDIT, m_frameRateEditValue);
	DDX_Control(pDX, IDC_FOCUS_LOCATION_EDIT2, m_focusLocationEditControl);
	DDX_Text(pDX, IDC_FOCUS_LOCATION_EDIT2, m_focusLocationEditValue);
	DDX_Control(pDX, IDC_ROI_EDIT, m_ROIEditControl);
	DDX_Text(pDX, IDC_ROI_EDIT, m_ROIEditValue);
}

BEGIN_MESSAGE_MAP(CBasicDemoDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDC_SEARCH_BUTTON, &CBasicDemoDlg::OnBnClickedSearchButton)
	ON_BN_CLICKED(IDC_OPEN_BUTTON, &CBasicDemoDlg::OnBnClickedOpenButton)
	ON_BN_CLICKED(IDC_CLOSE_BUTTON, &CBasicDemoDlg::OnBnClickedCloseButton)
	ON_BN_CLICKED(IDC_START_GRABBING_BUTTON, &CBasicDemoDlg::OnBnClickedStartGrabbingButton)
	ON_BN_CLICKED(IDC_STOP_GRABBING_BUTTON, &CBasicDemoDlg::OnBnClickedStopGrabbingButton)
	ON_BN_CLICKED(IDC_SOFTWARE_TRIGGER_CHECK, &CBasicDemoDlg::OnBnClickedSoftwareTriggerCheck)
	ON_BN_CLICKED(IDC_SOFTWARE_ONCE_BUTTON, &CBasicDemoDlg::OnBnClickedSoftwareOnceButton)
	ON_BN_CLICKED(IDC_GET_PARAMETER_BUTTON, &CBasicDemoDlg::OnBnClickedGetParameterButton)
	ON_BN_CLICKED(IDC_SET_PARAMETER_BUTTON, &CBasicDemoDlg::OnBnClickedSetParameterButton)
	ON_WM_CLOSE()
	ON_CBN_SELCHANGE(IDC_DEVICE_COMBO, &CBasicDemoDlg::OnCbnSelchangeDeviceCombo)
	ON_BN_CLICKED(IDC_AUTO_FOCUS_BUTTON2, &CBasicDemoDlg::OnBnClickedAutoFocusButton2)
	ON_BN_CLICKED(IDC_SET_PARAMETER_BUTTON2, &CBasicDemoDlg::OnBnClickedSetParameterButton2)
	ON_BN_CLICKED(IDC_SAVE_SOLUTION_BUTTON, &CBasicDemoDlg::OnBnClickedSaveSolutionButton)
	ON_CBN_SELCHANGE(IDC_CODTYPE_COMBO, &CBasicDemoDlg::OnCbnSelchangeCodtypeCombo)
END_MESSAGE_MAP()

// CBasicDemoDlg 消息处理程序
BOOL CBasicDemoDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// 将“关于...”菜单项添加到系统菜单中。

	// IDM_ABOUTBOX 必须在系统命令范围内。
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != NULL)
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

	// 设置此对话框的图标。  当应用程序主窗口不是对话框时，框架将自动
	//  执行此操作
	SetIcon(m_hIcon, TRUE);			// 设置大图标
	SetIcon(m_hIcon, FALSE);		// 设置小图标

	m_STCheck.SetCheck(BST_CHECKED);

	// ch:初始化SDK | en:Init SDK
	IDVIEWER_Init();

	// TODO:  在此添加额外的初始化代码
	InitializeCriticalSection(&m_hSaveImageMux);
	OnBnClickedSearchButton();

	return TRUE;  // 除非将焦点设置到控件，否则返回 TRUE
}

void CBasicDemoDlg::OnSysCommand(UINT nID, LPARAM lParam)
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

// 全局或静态变量，用于保存启动令牌
static ULONG_PTR g_GdiPlusToken = 0;

// 程序启动时（WinMain 或 DllMain 的 PROCESS_ATTACH 阶段）：
void InitGdiPlus()
{
	GdiplusStartupInput startupInput;
	// 如果你需要自定义参数，也可以设置 startupInput.GdiplusVersion = 1;
	Status status = GdiplusStartup(&g_GdiPlusToken, &startupInput, nullptr);
	if (status != Ok)
	{
		// 处理失败…
	}
}

Gdiplus::Bitmap* CreateBitmapFromRawData(IDImage& img)
{
	if (img.Width() <= 0 || img.Height() <= 0 || img.Channels() <= 0)
		return nullptr;

	// 确定像素格式
	PixelFormat pixelFormat = PixelFormatUndefined;
	switch (img.Channels())
	{
	case 1: // 灰度图
		pixelFormat = PixelFormat8bppIndexed;
		break;
	case 3: // BGR彩色图
		pixelFormat = PixelFormat24bppRGB;
		break;
	case 4: // BGRA彩色图
		pixelFormat = PixelFormat32bppARGB;
		break;
	default:
		return nullptr;
	}

	// 创建GDI+位图
	unsigned char* data = img.ImageData();
	Gdiplus::Bitmap* bitmap = new Gdiplus::Bitmap(img.Width(), img.Height(), img.Step(), pixelFormat, data);

	// 灰度图需要设置调色板
	if (pixelFormat == PixelFormat8bppIndexed)
	{
		Gdiplus::ColorPalette* palette = (Gdiplus::ColorPalette*)new BYTE[sizeof(Gdiplus::ColorPalette) + 255 * sizeof(Gdiplus::ARGB)];
		palette->Count = 256;
		for (int i = 0; i < 256; i++)
		{
			palette->Entries[i] = Gdiplus::Color(i, i, i).GetValue();
		}
		bitmap->SetPalette(palette);
		delete[] palette;
	}

	// 初始化图片
	int w = bitmap->GetWidth();
	int h = bitmap->GetHeight();
	Gdiplus::Bitmap* colorBmp = bitmap->Clone(
		0, 0,
		w, h,
		PixelFormat32bppARGB
	);
	delete bitmap;
	bitmap = nullptr;

	return colorBmp;
}

// 如果向对话框添加最小化按钮，则需要下面的代码
//  来绘制该图标。  对于使用文档/视图模型的 MFC 应用程序，
//  这将由框架自动完成。

void CBasicDemoDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // 用于绘制的设备上下文

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// 使图标在工作区矩形中居中
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// 绘制图标
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
	}
}

//当用户拖动最小化窗口时系统调用此函数取得光标
//显示。
HCURSOR CBasicDemoDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

// ch:按下搜索设备按钮，搜索读码器操作 | en:Press the Discovery device button to Discovery for camera operation
void CBasicDemoDlg::OnBnClickedSearchButton()
{
	CString strMsg;
	long nRet = ID_OK;
	m_ctrlDeviceCombo.ResetContent();

	// ch:搜索读码器 | en:Discovery Camera
	nRet = IDVIEWER_DiscoveryDevices(m_stDevList, 1000);
	if (ID_OK != nRet)
	{
		ShowMsg(TEXT("Discovery devices failed, "), nRet);
		m_bDeviceReady = FALSE;
		RefreshWindow();
		return;
	}


	if (m_stDevList.size() == 0)
	{
		ShowMsg(TEXT("Discovery devices Success, but found 0 device."), 0);
		m_bDeviceReady = FALSE;
		RefreshWindow();
		return;
	}

	// ch:读码器列表显示到界面 | en:The Camera list is displayed on the Form
	int i = 0;
	for (const auto& info : m_stDevList)
	{
		wchar_t* pShowName = NULL;
		char strName[256] = { 0 };
		sprintf_s(strName, 256, "%s(%s)----[%s]",
			info.cameraModel.c_str(),
			info.cameraSN.c_str(),
			info.cameraIP.c_str());

		DWORD dwLenName = MultiByteToWideChar(CP_ACP, 0, (LPCSTR)(strName), -1, NULL, 0);
		pShowName = new wchar_t[dwLenName];
		MultiByteToWideChar(CP_ACP, 0, (LPCSTR)(strName), -1, pShowName, dwLenName);
		strMsg.Format(_T("[%d] GigE:	%s"), i++, pShowName);
		m_ctrlDeviceCombo.AddString(strMsg);
		
		if (pShowName)
		{
			delete pShowName;
			pShowName = nullptr;
		}
	}

	m_ctrlDeviceCombo.SetCurSel(0);
	m_bDeviceReady = TRUE;
	RefreshWindow();
}

// ch:按下打开读码器按钮 | en:Press Open Camera Button
void CBasicDemoDlg::OnBnClickedOpenButton()
{
	if (m_openedcount < 2) {

		UpdateData(TRUE);
		CComboBox* pComBox = (CComboBox*)GetDlgItem(IDC_DEVICE_COMBO);
		if (pComBox == nullptr)
		{
			return;
		}

		int currentCamIndex = pComBox->GetCurSel();

		if (currentCamIndex != CB_ERR)
		{
			// ch:创建读码器句柄 | en:Create Camera Handle
			std::list<IDDeviceInfo>::iterator deviceIt = m_stDevList.begin();
			std::advance(deviceIt, currentCamIndex);
			IDDevice *curDevice = nullptr;
			long nRet = IDVIEWER_CreateDevice(*deviceIt, &curDevice);
			if (ID_OK != nRet)
			{
				ShowMsg(TEXT("Create device failed"), nRet);
				return;
			}

			// ch:注册抓图回调 | en:Register image callback
			curDevice->registCallBackClass(this);

			// ch:打开读码器 | en:Open Camera
			nRet = curDevice->open();
			if (ID_OK != nRet)
			{
				ShowMsg(TEXT("Open device failed"), nRet);
				return;
			}

			if (m_isopenedCamSN[0] == "empty") {


				m_isopenedCamSN[0] = GetSN();
			}
			else {
				m_isopenedCamSN[1] = GetSN();
			}
			m_openedcount++;
			m_DevHandel.insert(std::make_pair(GetSN(), curDevice));
			RefreshWindow();
			RefreshTriggerModeStatus();
			GetPixelFormat();
			OnBnClickedGetParameterButton();
		}
		else
		{
			ShowMsg(TEXT("Two cameras have been opened"), 0);
		}

		UpdateData(FALSE);
	}
}

// ch:按下关闭读码器按钮 | en:Press Close Camera Button
void CBasicDemoDlg::OnBnClickedCloseButton()
{
	int index = GetCurrentIndex();
	if (index < 0) { return; }
	if (m_bStartGrabbing[index])
	{
		OnBnClickedStopGrabbingButton();
	}
	// ch:关闭读码器 | en:Create Camera
	IDDevice *curDevice = (IDDevice*)m_DevHandel.at(m_isopenedCamSN[index]);
	long nRet = curDevice->close();
	if (ID_OK != nRet)
	{
		ShowMsg(TEXT("Close device failed"), nRet);
	}

	// ch:释放读码器句柄 | en:Free Camera Handle
	curDevice->release();
	curDevice = nullptr;

	m_DevHandel.at(m_isopenedCamSN[index]) = nullptr;
	m_DevHandel.erase(m_isopenedCamSN[index]);
	m_isopenedCamSN[index] = "empty";
	m_bStartGrabbing[index] = FALSE;
	RefreshWindow();
	m_openedcount--;
}

// ch:按下采集按钮 | en:Press Grab Button
void CBasicDemoDlg::OnBnClickedStartGrabbingButton()
{
	int index = GetCurrentIndex();
	IDDevice *curDevice = (IDDevice*)m_DevHandel.at(m_isopenedCamSN[index]);
	if (!curDevice)
	{
		ShowMsg(TEXT("Camera device is not initialized"), -1);
		return;
	}

	// ch:自由触发 | en:auto trigger
	IDGeneralParam enableParam(false);
	long nRet = curDevice->setParamValue(ID_PARAM_TRIGGER_STATUS, enableParam);
	if (nRet != ID_OK)
	{
		ShowMsg(TEXT("set trigger status Param failed"), nRet);
	}

	// ch:调试 | en:debug device
	nRet = curDevice->startDebugging();
	if (ID_OK != nRet)
	{
		ShowMsg(TEXT("start debugging failed"), nRet);
	}

	m_bStartGrabbing[index] = TRUE;
	RefreshWindow();
}

// ch:按下停止采集按钮 | en:Press Stop Grab Button
void CBasicDemoDlg::OnBnClickedStopGrabbingButton()
{
	int index = GetCurrentIndex();
	IDDevice *curDevice = (IDDevice*)m_DevHandel.at(m_isopenedCamSN[index]);
	if (!curDevice)
	{
		ShowMsg(TEXT("Camera device is not initialized"), -1);
		return;
	}

	// ch:停止 | en:stop device
	long nRet = curDevice->stop();
	if (ID_OK != nRet)
	{
		ShowMsg(TEXT("stop debugging failed"), nRet);
	}

	// ch:触发模式 | en: enable trigger mode
	IDGeneralParam enableParam(true);
	nRet = curDevice->setParamValue(ID_PARAM_TRIGGER_STATUS, enableParam);
	if (nRet != ID_OK)
	{
		ShowMsg(TEXT("set trigger status Param failed"), nRet);
	}

	m_bStartGrabbing[index] = FALSE;
	RefreshWindow();
}

// ch:勾选软触发复选框 | en:Check TriggerSoftware CheckBox
void CBasicDemoDlg::OnBnClickedSoftwareTriggerCheck()
{
	int index = GetCurrentIndex();
	BOOL isCheck = m_STCheck.GetCheck();

	RefreshWindow();
}

// ch:按下软触发按钮 | en:Press Software Signal Button
void CBasicDemoDlg::OnBnClickedSoftwareOnceButton()
{
	int index = GetCurrentIndex();
	IDDevice *curDevice = (IDDevice*)m_DevHandel.at(m_isopenedCamSN[index]);
	if (!curDevice)
	{
		ShowMsg(TEXT("Camera device is not initialized"), -1);
		return;
	}

	// ch:调试 | en:debug device
	long nRet = curDevice->startDebugging();
	if (ID_OK != nRet)
	{
		ShowMsg(TEXT("start debugging failed"), nRet);
	}

	// ch:软触发 | en:software trigger
	IDImage image;
	nRet = curDevice->captureImage(&image);
	if (ID_OK != nRet)
	{
		ShowMsg(TEXT("Excuse TriggerSoftware failed"), nRet);
	}

	// ch:停止调试 | en:stop debug
	nRet = curDevice->stop();
	if (ID_OK != nRet)
	{
		ShowMsg(TEXT("stop debugging failed"), nRet);
	}
}

// ch:把转换后的图像显示到界面上 | en:Display the converted image on the Form
void CBasicDemoDlg::DisplayImage(Gdiplus::Bitmap* pDstBitmap)
{
	if (pDstBitmap == nullptr)
	{
		return;
	}

		CDC* pDC = m_ImageControl.GetDC();
		Gdiplus::Graphics graphics(pDC->GetSafeHdc());
		CRect rect;
		m_ImageControl.GetClientRect(&rect);
		graphics.DrawImage(pDstBitmap, 0, 0, rect.Width(), rect.Height());
		m_ImageControl.ReleaseDC(pDC);
}

void CBasicDemoDlg::DisplayImage_1(Gdiplus::Bitmap* pDstBitmap)
{
	if (pDstBitmap == nullptr)
	{
		return;
	}

		CDC* pDC = m_ImageControl_1.GetDC();
		Gdiplus::Graphics graphics(pDC->GetSafeHdc());

		CRect rect;
		m_ImageControl_1.GetClientRect(&rect);
		graphics.DrawImage(pDstBitmap, 0, 0, rect.Width(), rect.Height());
		m_ImageControl_1.ReleaseDC(pDC);
	

}

// ch:设置显示调色板（Mono8）| en:Set Palette
void CBasicDemoDlg::SetPalette(Gdiplus::Bitmap* bmap)
{
	// ch:设置调色板 | en:Set Palette
	ColorPalette   *pPalette = NULL;
	pPalette = (ColorPalette*)new unsigned char[sizeof(ColorPalette) + 255 * sizeof(ARGB)];
	pPalette->Flags = PaletteFlagsGrayScale;
	pPalette->Count = 256;
	ARGB   *pColor = pPalette->Entries;
	for (int i = 0; i< 256; i++)
	{
		pColor[i] = Color(0xff, i, i, i).GetValue();
	}

	bmap->SetPalette(pPalette);

	// ch:调色板内存释放 | en:Free Palette memory
	if (NULL != pPalette)
	{
		delete[]pPalette;
	}
}

// ch:显示弹窗信息 | en:Show Dialog Message
void CBasicDemoDlg::ShowMsg(CString msg, unsigned int nErrorNum)
{
	CString errorMsg;
	if (nErrorNum == 0)
	{
		errorMsg.Format(_T("%s"), msg);
	}
	else
	{
		errorMsg.Format(_T("%s, Error code = %u: "), msg, nErrorNum);
	}

	switch (nErrorNum)
	{
	case ID_ERROR_ALREADY_INIT: errorMsg += _T("Already initialized."); break;
	case ID_ERROR_NOT_INIT: errorMsg += _T("Not initialized."); break;
	case ID_ERROR_CREATE_DEVICE_INFO_NOT_EXSIST: errorMsg += _T("Device info does not exist."); break;
	case ID_ERROR_SET_IP_DEVICE_ALREADY_CREATED: errorMsg += _T("Device with IP already created."); break;
	case ID_ERROR_DEVICE_HAVE_OPENED: errorMsg += _T("Device already opened."); break;
	case ID_ERROR_OPEN_DEVICE_CONNECT_PARAMS_ERROR: errorMsg += _T("Device connection parameter error."); break;
	case ID_ERROR_OPEN_DEVICE_CONNECT_IS_CREATE: errorMsg += _T("Device connection already created."); break;
	case ID_ERROR_OPEN_DEVICE_CONNECT_SOCKET_FAILED: errorMsg += _T("Device socket creation failed."); break;
	case ID_ERROR_OPEN_DEVICE_CONNECT_FAILED: errorMsg += _T("Device connection failed."); break;
	case ID_ERROR_DEVICE_NOT_OPEN: errorMsg += _T("Device not open."); break;
	case ID_ERROR_DEVICE_IS_RUNNING: errorMsg += _T("Device is in running mode."); break;
	case ID_ERROR_DEVICE_IS_DEBUGGING: errorMsg += _T("Device is in debugging mode."); break;
	case ID_ERROR_DEVICE_QUERY_HARDWARE_INFO_FAILED: errorMsg += _T("Query hardware info failed."); break;
	case ID_ERROR_OPEN_DEVICE_CREATE_DATA_RECEIVED_FAILED: errorMsg += _T("Failed to create data receiving service."); break;
	case ID_ERROR_OPEN_DEVICE_SOLUTION_MANAGER_CONNECTION_FAILED: errorMsg += _T("Failed to connect to solution manager."); break;
	case ID_ERROR_SOLUTION_MANAGER_TIMEOUT: errorMsg += _T("Solution manager timeout."); break;
	case ID_ERROR_SOLUTION_MANAGER_CAN_NOT_DELETE_CURRENT_SOLUTION: errorMsg += _T("Cannot delete current solution."); break;
	case ID_ERROR_SOLUTION_MANAGER_CURRENT_SOLUTION_NOT_EXISTED: errorMsg += _T("Current solution does not exist."); break;
	case ID_ERROR_SET_IP_ADDRESS_INVALID: errorMsg += _T("Invalid IP address."); break;
	case ID_ERROR_SET_IP_MASK_INVALID: errorMsg += _T("Invalid subnet mask."); break;
	case ID_ERROR_SET_IP_GATEWAY_INVALID: errorMsg += _T("Invalid gateway address."); break;
	case ID_ERROR_SET_IP_ADDRESS_GATEWAY_NOT_IN_SAME_SUBNET: errorMsg += _T("IP and gateway not in same subnet."); break;
	case ID_ERROR_SET_IP_ADDRESS_ALREADY_EXISTED: errorMsg += _T("IP address already exists."); break;
	case ID_ERROR_SOLUTION_MANAGER_SOLUTION_NAME_INVALID: errorMsg += _T("Invalid solution name (contains special characters)."); break;
	case ID_ERROR_SET_PARAMS_CAN_NOT_WHEN_RUNNING: errorMsg += _T("Cannot set this parameter while running."); break;
	case ID_ERROR_SET_PARAMS_ROI_NOT_EXISTED: errorMsg += _T("ROI to delete does not exist."); break;
	case ID_ERROR_DEBUG_RESPONSE_TYPE_ERROR: errorMsg += _T("Debug response type mismatch."); break;
	case ID_ERROR_DEVICE_TYPE_NO_SUCH_FUNCTION: errorMsg += _T("Function not supported by this device type."); break;
	case ID_ERROR_DEBUG_GET_FOCUS_FAILED: errorMsg += _T("Get focus failed."); break;
	case ID_ERROR_DEBUG_AUTO_FOCUS_FAILED: errorMsg += _T("Auto focus failed."); break;
	case ID_ERROR_SOLUTION_LOAD_CONTENT_ERROR: errorMsg += _T("Solution content parsing failed."); break;
	case ID_ERROR_SOLUTION_PARAMS_INDEX_ERROR: errorMsg += _T("Solution parameter group error."); break;
	case ID_ERROR_SOLUTION_ILLUMINAN_INDEX_ERROR: errorMsg += _T("Light channel index error."); break;
	case ID_ERROR_SOLUTION_ILLUMINAN_BRIGHTNESS_VALUE_ERROR: errorMsg += _T("Light brightness value error."); break;
	case ID_ERROR_SOLUTION_DOWNLOAD_ERROR: errorMsg += _T("Solution download failed."); break;
	case ID_ERROR_IMAGE_CAPTURE_TIMEOUT: errorMsg += _T("Image capture timeout."); break;
	case ID_ERROR_ROI_ADD_LIMIT_REACHED: errorMsg += _T("ROI addition limit reached."); break;
	case ID_ERROR_SET_PARAMS_CODETYPE_NOT_EXISTED: errorMsg += _T("Code type to delete does not exist."); break;
	case ID_ERROR_DEVICE_NOT_IN_FREE_ACQUISITION_MODE: errorMsg += _T("Camera not in free acquisition mode."); break;
	case ID_ERROR_SET_PARAMS_OCR_NOT_EXISTED: errorMsg += _T("OCR to delete does not exist."); break;
	case ID_ERROR_CONFIG_LOAD_CONTENT_ERROR: errorMsg += _T("Configuration content parsing failed."); break;
	case ID_ERROR_CONFIG_ITEM_NOT_EXISTED: errorMsg += _T("Configuration item does not exist."); break;
	case ID_ERROR_CONFIG_ITEM_SET_FAILED: errorMsg += _T("Failed to set configuration item."); break;
	case ID_ERROR_CONFIG_ITEM_GET_FAILED: errorMsg += _T("Failed to get configuration item."); break;
	case ID_ERROR_DO_ADD_LIMIT_RECHED: errorMsg += _T("DO channel addition limit reached."); break;
	case ID_ERROR_TRIGGER_SOURCE_NO_EXISTED: errorMsg += _T("Trigger source does not exist."); break;
	case ID_ERROR_PARAM_NO_FOUND: errorMsg += _T("Parameter not found."); break;
	case ID_ERROR_PARAM_POSITION_INVALID: errorMsg += _T("Parameter coordinate invalid."); break;
	case ID_ERROR_SET_PARAMS_CAN_NOT_WHEN_DEBUGING: errorMsg += _T("Cannot set this parameter during debugging."); break;
	case ID_ERROR_DI_ADD_LIMIT_RECHED: errorMsg += _T("DI channel addition limit reached."); break;
	case ID_ERROR_CANNOT_DISABLE_LAST_ENABLED_PARAMS_GROUP: errorMsg += _T("Cannot disable the last enabled parameter group."); break;
	case ID_ERROR_DEVICE_NOT_DEBUGGING: errorMsg += _T("Device is not in debugging mode."); break;
	case ID_ERROR_ENVIRONMENT_VARIABLE_EXISTS: errorMsg += _T("Environment variable already exists."); break;
	case ID_ERROR_ENVIRONMENT_VARIABLE_NOT_FOUND: errorMsg += _T("Environment variable not found."); break;
	case ID_ERROR_INVALID_PARAM: errorMsg += _T("Invalid parameter value."); break;
	default: errorMsg += _T("Unknown error."); break;
	}

	MessageBox(errorMsg, TEXT("PROMPT"), MB_OK | MB_ICONWARNING);
}

void CBasicDemoDlg::RefreshWindow()
{
	int index = GetCurrentIndex();
	bool m_bDevOpened = true;
	if (GetSN() != m_isopenedCamSN[0] && GetSN() != m_isopenedCamSN[1]) m_bDevOpened = false;

	// ch:读码器列表 | en:Camera List
	GetDlgItem(IDC_DEVICE_COMBO)->EnableWindow(m_bDeviceReady);
	// ch:打开设备按钮 | en:Open Camera Button
	GetDlgItem(IDC_OPEN_BUTTON)->EnableWindow(m_bDeviceReady && !m_bDevOpened);
	// ch:关闭读码器按钮 | en:Close Camera Button
	GetDlgItem(IDC_CLOSE_BUTTON)->EnableWindow(m_bDevOpened && !m_bStartGrabbing[index]);
	// ch:开始采集按钮 | en:Start Grab Button
	GetDlgItem(IDC_START_GRABBING_BUTTON)->EnableWindow(m_bDevOpened && !m_bStartGrabbing[index]);
	// ch:停止采集按钮 | en:Stop Grab Button
	GetDlgItem(IDC_STOP_GRABBING_BUTTON)->EnableWindow(m_bDevOpened && m_bStartGrabbing[index]);
	// ch:软触发选项 | en:Trigger Software CheckBox
	GetDlgItem(IDC_SOFTWARE_TRIGGER_CHECK)->EnableWindow(m_bDevOpened && !m_bStartGrabbing[index]);
	// ch:执行按钮 | en:Trigger Software Signal Button 
	GetDlgItem(IDC_SOFTWARE_ONCE_BUTTON)->EnableWindow(m_bDevOpened && m_STCheck.GetCheck() && !m_bStartGrabbing[index]);
	// ch:曝光 | en:ExposuTime Edit
	GetDlgItem(IDC_EXPOSURE_EDIT)->EnableWindow(m_bDevOpened);
	// ch:增益 | en:Gain Edit
	GetDlgItem(IDC_GAIN_EDIT)->EnableWindow(m_bDevOpened);
	// ch:帧率 | en:Fps Edit
	 GetDlgItem(IDC_FRAME_RATE_EDIT)->EnableWindow(m_bDevOpened);
	// ch:焦距 | en:focuslocation
	 GetDlgItem(IDC_FOCUS_LOCATION_EDIT2)->EnableWindow(m_bDevOpened);
	// ch:参数获取 | en:Get Param
	GetDlgItem(IDC_GET_PARAMETER_BUTTON)->EnableWindow(m_bDevOpened);
	// ch:参数设置 | en:Set Param
	GetDlgItem(IDC_SET_PARAMETER_BUTTON)->EnableWindow(m_bDevOpened);
	// ch:自动对焦 | en: auto focus
	GetDlgItem(IDC_AUTO_FOCUS_BUTTON2)->EnableWindow(m_bDevOpened && !m_bStartGrabbing[index]);
	// ch:算法设置 | en: algorithm setting
	GetDlgItem(IDC_SET_PARAMETER_BUTTON2)->EnableWindow(m_bDevOpened);
	// ch:保存方案 | en: save solution
	GetDlgItem(IDC_SAVE_SOLUTION_BUTTON)->EnableWindow(m_bDevOpened);
	// ch:码制列表 | en: code type list
	GetDlgItem(IDC_CODTYPE_COMBO)->EnableWindow(m_bDevOpened);
	// ch:ROI区域 | en: ROI area
	GetDlgItem(IDC_ROI_EDIT)->EnableWindow(m_bDevOpened);	
}

// ch:获取触发模式，更新界面 | en:Get TriggerMode and update Form
void CBasicDemoDlg::RefreshTriggerModeStatus()
{
}

// ch:获取读码器曝光 | en:Get ExposureTime
unsigned int CBasicDemoDlg::GetExposureTime()
{
	return 0;
}
// ch:设置读码器曝光 | en:Set Exposure
unsigned int CBasicDemoDlg::SetExposureTime()
{
	int index = GetCurrentIndex();
	IDDevice *curDevice = (IDDevice*)m_DevHandel.at(m_isopenedCamSN[index]);
	if (!curDevice)
	{
		ShowMsg(TEXT("Camera device is not initialized"), -1);
		return -1;
	}

	// ch:设置曝光 | en: set expoure
	long nRet = curDevice->setExposure(0, m_exposureEditValue);
	if (nRet != ID_OK)
	{
		ShowMsg(TEXT("set exposure params failed"), nRet);
	}

	return nRet;
}

// ch:获取读码器增益| en:Get Gain
unsigned int CBasicDemoDlg::GetGain()
{
	return 0;
}

// ch:设置读码器增益| en:Set Gain
unsigned int CBasicDemoDlg::SetGain()
{
	int index = GetCurrentIndex();
	IDDevice *curDevice = (IDDevice*)m_DevHandel.at(m_isopenedCamSN[index]);
	if (!curDevice)
	{
		ShowMsg(TEXT("Camera device is not initialized"), -1);
		return -1;
	}

	// ch:设置增益 | en:set gain
	long nRet = curDevice->setGain(0, m_gainEditValue);
	if (nRet != ID_OK)
	{
		ShowMsg(TEXT("set gain params failed"), nRet);
	}

	return nRet;
}

// ch:获取读码器帧率| en:Get FrameRate
unsigned int CBasicDemoDlg::GetFrameRate()
{
	return 0;
}

// ch:设置读码器帧率| en:Set FrameRate
unsigned int CBasicDemoDlg::SetFrameRate()
{
	int index = GetCurrentIndex();
	IDDevice *curDevice = (IDDevice*)m_DevHandel.at(m_isopenedCamSN[index]);
	if (!curDevice)
	{
		ShowMsg(TEXT("Camera device is not initialized"), -1);
		return -1;
	}

	// ch:设置珈玛 | en:set gamaa
	long nRet = curDevice->setGamma(0, m_frameRateEditValue);
	if (nRet != ID_OK)
	{
		ShowMsg(TEXT("setGamma params failed"), nRet);
	}

	return nRet;
}

// ch:获取图像格式| en:Get PixelFormat
unsigned int CBasicDemoDlg::GetPixelFormat()
{
	return 0;
}

// ch:设置图像格式| en:Set PixelFormat
unsigned int CBasicDemoDlg::SetPixelFormat()
{
	return 0;
}

// ch:ip解析成string类型 | en:Parse IP to string type
std::string CBasicDemoDlg::i4tos(uint32_t ip)
{
	struct in_addr addr = { 0 };
	addr.S_un.S_addr = ip;
	char buf[32] = { 0 };
	inet_ntop(AF_INET, &addr, buf, 32);
	return buf;
}

// ch:参数获取 | en:Get Param
void CBasicDemoDlg::OnBnClickedGetParameterButton()
{
	int index = GetCurrentIndex();
	IDDevice *curDevice = (IDDevice*)m_DevHandel.at(m_isopenedCamSN[index]);	
	if (!curDevice)
	{
		ShowMsg(TEXT("Camera device is not initialized"), -1);
		return;
	}

	// ch:获取当前方案图像设置页参数 | en:get image params
	IDSolutionImage solutionImage;
	long nRet = curDevice->getSolutionImageParams(solutionImage);
	if (nRet != ID_OK)
	{
		ShowMsg(TEXT("Get Image Params failed"), nRet);
	}

	for (IDSolutionImageParams curImageParas : solutionImage.solutionImageParams)
	{
		m_exposureEditValue = curImageParas.exposure;
		m_gainEditValue = curImageParas.gain;
		m_frameRateEditValue = curImageParas.gamma;
		m_focusLocationEditValue = curImageParas.focusLocation;
		break;
	}

	// ch:获取默认ROI区域 | en:get default ROI area
	IDDeviceHarewareParams deviceInfo = curDevice->getHardWareParams();
	CString strROI;
	strROI.Format(_T("0,0,%u,%u"), deviceInfo.imageWidth, deviceInfo.imageHight);
	m_ROIEditValue = strROI;

	// ch:获取默认码制 | en: get default area
	CString strCodeType;
	strCodeType.Format(_T("所有"));
	m_ctrlDeviceCodeType.ResetContent();
	m_ctrlDeviceCodeType.AddString(strCodeType);
	m_ctrlDeviceCodeType.SetCurSel(0);

	UpdateData(FALSE);
}

// ch:参数设置 | en:Set Param
void CBasicDemoDlg::OnBnClickedSetParameterButton()
{
	UpdateData(TRUE);

	// ch:设置曝光 | en: set exposure
	unsigned int nReVal = SetExposureTime();
	if (nReVal != ID_OK)
	{
		ShowMsg(TEXT("Set ExposureTime failed"), nReVal);
	}

	// ch:设置增益 | en:set gain
	nReVal = SetGain();
	if (nReVal != ID_OK)
	{
		ShowMsg(TEXT("Set Gain failed"), nReVal);
	}

	// ch:设置伽玛 | en:set gamma
	nReVal = SetFrameRate();
	if (nReVal != ID_OK)
	{
		ShowMsg(TEXT("Set FrameRate failed"), nReVal);
	}
}

// ch:图像格式切换 | en:Change PixelFormat
void CBasicDemoDlg::OnCbnSelchangePixelFormatCombo()
{
	UpdateData(TRUE);
	SetPixelFormat();
}

// ch:窗口消息处理 | en:Window Message Process
BOOL CBasicDemoDlg::PreTranslateMessage(MSG* pMsg)
{
	if (pMsg->message == WM_KEYDOWN&&pMsg->wParam == VK_ESCAPE)
	{
		return TRUE;
	}

	if (pMsg->message == WM_KEYDOWN && pMsg->wParam == VK_RETURN)
	{
		return TRUE;
	}

	return CDialog::PreTranslateMessage(pMsg);
}

// ch:程序退出 | en:Program exited
void CBasicDemoDlg::OnClose()
{
	PostQuitMessage(0);

	OnBnClickedCloseButton();

	DeleteCriticalSection(&m_hSaveImageMux);

	IDVIEWER_UnInit();

	CDialogEx::OnClose();
}

// ch:获取当前读码器序列号 | en:Get Current Camera SN
std::string CBasicDemoDlg::GetSN() {
	CComboBox* pComBox = (CComboBox*)GetDlgItem(IDC_DEVICE_COMBO);
	if (pComBox == nullptr)
	{
		return "-1";
	}

	int currentCamIndex = pComBox->GetCurSel();
	CString currentCamInfo;
	pComBox->GetLBText(currentCamIndex, currentCamInfo);
	std::string input;
	std::wstring_convert<std::codecvt_utf8_utf16<wchar_t>> converter;
	input = converter.to_bytes(currentCamInfo.GetString());
	return input.substr(input.find("(") + 1, input.find(")") - input.find("(")-1);
}

// ch:获取当前读码器下标 | en:Get Current Camera Index
int CBasicDemoDlg::GetCurrentIndex() {
	CComboBox* pComBox = (CComboBox*)GetDlgItem(IDC_DEVICE_COMBO);
	if (pComBox == nullptr)
	{
		return -1;
	}
	int currentCamIndex = pComBox->GetCurSel();
	CString currentCamInfo;
	pComBox->GetLBText(currentCamIndex, currentCamInfo);
	if (m_isopenedCamSN[0] == GetSN()) {


		return 0;
	}
	else if(m_isopenedCamSN[1] == GetSN()) {
		return 1;
	}
	else {
		return -1;
	}
}

// ch:获取当前读码器下标 | en:Get Current Camera Index
int CBasicDemoDlg::GetCurrentIndexByDevice(IDDevice *device) {
	if (m_isopenedCamSN[0] == device->getDeviceInfo().cameraSN) {
		return 0;
	}
	else if (m_isopenedCamSN[1] == device->getDeviceInfo().cameraSN) {
		return 1;
	}
	else {
		return -1;
	}
}

// ch:读码器切换 | en:Change Camera
void CBasicDemoDlg::OnCbnSelchangeDeviceCombo()
{

	int index = GetCurrentIndex();
	bool m_bDevOpened = true;
	if (GetSN() != m_isopenedCamSN[0] && GetSN() != m_isopenedCamSN[1]) m_bDevOpened = false;
	if (m_bDevOpened) {
		RefreshWindow();
		RefreshTriggerModeStatus();
		GetPixelFormat();
		OnBnClickedGetParameterButton();
	}
	else {
		RefreshWindow();
	}
}



void CBasicDemoDlg::OnBnClickedAutoFocusButton2()
{
	OnBnClickedStopGrabbingButton();

	int index = GetCurrentIndex();
	IDDevice *curDevice = (IDDevice*)m_DevHandel.at(m_isopenedCamSN[index]);
	if (!curDevice)
	{
		ShowMsg(TEXT("Camera device is not initialized"), -1);
		return;
	}

	// ch:自动对焦 | en: auto focus
	int focusLocation = 0;
	long nRet = curDevice->autoFocus(0, &focusLocation);
	if (nRet != ID_OK)
	{
		ShowMsg(TEXT("auto focus failed"), nRet);
	}

	m_focusLocationEditValue = focusLocation;

	UpdateData(FALSE);
}

void DrawBarcodePolygon(Gdiplus::Graphics& g, const std::vector<IDPoint>& points,
	const std::string& codeString, const Gdiplus::Pen& pen,
	const Gdiplus::Font& font, const Gdiplus::Brush& textBrush)
{
	if (points.empty()) return;

	// Create polygon from points
	std::vector<Gdiplus::PointF> poly;
	poly.reserve(points.size());
	for (const auto& pt : points)
		poly.emplace_back((REAL)pt.x, (REAL)pt.y);

	// Draw polygon
	g.DrawPolygon(&pen, poly.data(), (INT)points.size());

	// Draw text label
	const auto& p0 = points[0];
	std::wstring label(codeString.begin(), codeString.end());
	Gdiplus::PointF ptText((REAL)p0.x + 5, (REAL)p0.y + 5);
	g.DrawString(label.c_str(), -1, &font, ptText, &textBrush);
}

void CBasicDemoDlg::resultNotify(IDDevice *device, IDImage *image, IDDecodeInfo &decodeInfo)
{
	GdiplusStartupInput gdiplusStartupInput;
	ULONG_PTR gdiplusToken;
	GdiplusStartup(&gdiplusToken, &gdiplusStartupInput, NULL);

	{
		Gdiplus::Bitmap* bitmap = CreateBitmapFromRawData(*image);
		Gdiplus::Graphics g(bitmap);
		g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);

		Pen pen(Color(0, 255, 0), 2); 
		FontFamily  fontFamily(L"Arial");
		Gdiplus::Font      font(&fontFamily, 40, FontStyleBold, UnitPixel);
		Gdiplus::SolidBrush textBrush(Gdiplus::Color(255, 0, 255, 0));

		vector<IDDecodeROIInfo> decodeROIVec = decodeInfo.decodeROI;
		for (IDDecodeROIInfo curDecodeROI : decodeROIVec)
		{
			vector<IDDecodeResult> decodeResultVec = curDecodeROI.decodeReuslt;
			for (IDDecodeResult curDecodeResult : decodeResultVec)
			{
				// Process QR codes
				const vector<IDQRCodeResult>& qrDecodeVec = curDecodeResult.qrResults;
				for (const IDQRCodeResult& curQR : qrDecodeVec)
				{
					DrawBarcodePolygon(g, curQR.points, curQR.codeString, pen, font, textBrush);
				}

				// Process DataMatrix codes
				const vector<IDDMCodeResult>& dmDecodeVec = curDecodeResult.dmResults;
				for (const IDDMCodeResult& curDM : dmDecodeVec)
				{
					DrawBarcodePolygon(g, curDM.points, curDM.codeString, pen, font, textBrush);
				}

				// Process Barcodes
				const vector<IDBarCodeResult>& barcodeDecodeVec = curDecodeResult.barcodeResults;
				for (const IDBarCodeResult& curBarcode : barcodeDecodeVec)
				{
					DrawBarcodePolygon(g, curBarcode.points, curBarcode.codeString, pen, font, textBrush);
				}

				// Process PDF417 codes
				const vector<IDPDF417CodeResult>& pdf417DecodeVec = curDecodeResult.pdf417Results;
				for (const IDPDF417CodeResult& curPDF417 : pdf417DecodeVec)
				{
					DrawBarcodePolygon(g, curPDF417.points, curPDF417.codeString, pen, font, textBrush);
				}
			}
		}

		if (GetCurrentIndexByDevice(device) == 0) DisplayImage(bitmap);
		if (GetCurrentIndexByDevice(device) == 1) DisplayImage_1(bitmap);
		delete bitmap;
	}

	GdiplusShutdown(gdiplusToken);
}

void CBasicDemoDlg::resultNotify(IDDevice *device, IDImage *image)
{
	GdiplusStartupInput gdiplusStartupInput;
	ULONG_PTR gdiplusToken;
	GdiplusStartup(&gdiplusToken, &gdiplusStartupInput, NULL);

	{
		Gdiplus::Bitmap* bitmap = CreateBitmapFromRawData(*image);
		if(GetCurrentIndexByDevice(device)==0) DisplayImage(bitmap);
		if(GetCurrentIndexByDevice(device)==1) DisplayImage_1(bitmap);
		delete bitmap;
	}

	GdiplusShutdown(gdiplusToken);
}

//事件信息回调
void CBasicDemoDlg::eventNotify(IDDevice *device, long eventID)
{
	if (ID_MSG_DEVICE_CONNECTION_CLOSED  == eventID)
	{
		//if (!device) { ShowMsg(TEXT("device connect closed!"), -1); }
	}
}

void CBasicDemoDlg::OnBnClickedSetParameterButton2()
{
	int index = GetCurrentIndex();
	IDDevice *curDevice = (IDDevice*)m_DevHandel.at(m_isopenedCamSN[index]);
	if (!curDevice)
	{
		ShowMsg(TEXT("Camera device is not initialized"), -1);
		return;
	}

	UINT x1 = 0, y1 = 0, x2 = 0, y2 = 0;
	_stscanf_s(m_ROIEditValue, _T("%u,%u,%u,%u"), &x1, &y1, &x2, &y2);

	if (curDevice->getDeviceInfo().cameraSoftwareVersion.find(VERSION_1330) != std::string::npos 
		|| curDevice->getDeviceInfo().cameraSoftwareVersion.find(VERSION_1320) != std::string::npos)
	{
		// ch:清除所有ROI区域 | en:clear roi
		long nRet = curDevice->clearROI();
		if (ID_OK != nRet)
		{
			ShowMsg(TEXT("clear roi failed"), nRet);
		}

		// ch:ROI区域添加所有码制 | en: roi add all code type
		IDCodeType allCodeTypes[] = {
			ID_CODETYPE_CODE39,
			ID_CODETYPE_CODE128,
			ID_CODETYPE_EAN8,
			ID_CODETYPE_EAN13,
			ID_CODETYPE_UPC_A,
			ID_CODETYPE_UPC_E,
			ID_CODETYPE_CODE93,
			ID_CODETYPE_ITF,
			ID_CODETYPE_GS1_128,
			ID_CODETYPE_GS1_DATABAR_EXPANDED,
			ID_CODETYPE_GS1_DATABAR,
			ID_CODETYPE_GS1_DATABAR_STACKED,
			ID_CODETYPE_GS1_DATABAR_EXPANDED_STACKED,
			ID_CODETYPE_GS1_DATABAR_LINITED,
			ID_CODETYPE_PHARMACODE,
			ID_CODETYPE_MSI,
			ID_CODETYPE_PLESSEY,
			ID_CODETYPE_CODEBAR,
			ID_CODETYPE_INT2OF5,
			ID_CODETYPE_STD2OF5,
			ID_CODETYPE_MTX2OF5,
			ID_CODETYPE_DATAMATRIX,
			ID_CODETYPE_QRCODE,
			ID_CODETYPE_PDF417,
			ID_CODETYPE_MICROQR,
			ID_CODETYPE_AZTEC,
			ID_CODETYPE_VERICODE
		};

		int codeTypeCount = sizeof(allCodeTypes) / sizeof(allCodeTypes[0]);
		for (int i = 0; i < codeTypeCount; i++)
		{
			IDROIInfo curRoi;
			curRoi.codeType = allCodeTypes[i];
			curRoi.codeNum = 1;
			curRoi.topLeftPoint.x = x1;
			curRoi.topLeftPoint.y = y1;
			curRoi.bottomRightPoint.x = x2;
			curRoi.bottomRightPoint.y = y2;
			nRet = curDevice->addROI(curRoi);
			if (ID_OK != nRet)
			{
				ShowMsg(TEXT("add roi failed"), nRet);
			}
		}
	}
	else
	{
		// ch:清除所有ROI | en:clear ROI
		long nRet = curDevice->clearAlgorithmROI();
		if (ID_OK != nRet)
		{
			ShowMsg(TEXT("clear roi failed"), nRet);
		}

		// ch:添加ROI | en: add ROI
		IDAlgorithmROI curRoi;
		curRoi.topLeftPoint.x = x1;
		curRoi.topLeftPoint.y = y1;
		curRoi.bottomRightPoint.x = x2;
		curRoi.bottomRightPoint.y = y2;
		nRet = curDevice->addAlgorithmROI(curRoi);
		if (ID_OK != nRet)
		{
			ShowMsg(TEXT("add roi failed"), nRet);
		}

		// ch:清除所有码制 | en:clear all code type
		nRet = curDevice->clearCodeType();
		if (ID_OK != nRet)
		{
			ShowMsg(TEXT("clear CodeType failed"), nRet);
		}

		// ch:添加所有码制 | en:add all code type
		IDCodeType allCodeTypes[] = {
			ID_CODETYPE_CODE39,
			ID_CODETYPE_CODE128,
			ID_CODETYPE_EAN8,
			ID_CODETYPE_EAN13,
			ID_CODETYPE_UPC_A,
			ID_CODETYPE_UPC_E,
			ID_CODETYPE_CODE93,
			ID_CODETYPE_ITF,
			ID_CODETYPE_GS1_128,
			ID_CODETYPE_GS1_DATABAR_EXPANDED,
			ID_CODETYPE_GS1_DATABAR,
			ID_CODETYPE_GS1_DATABAR_STACKED,
			ID_CODETYPE_GS1_DATABAR_EXPANDED_STACKED,
			ID_CODETYPE_GS1_DATABAR_LINITED,
			ID_CODETYPE_PHARMACODE,
			ID_CODETYPE_MSI,
			ID_CODETYPE_PLESSEY,
			ID_CODETYPE_CODEBAR,
			ID_CODETYPE_INT2OF5,
			ID_CODETYPE_STD2OF5,
			ID_CODETYPE_MTX2OF5,
			ID_CODETYPE_DATAMATRIX,
			ID_CODETYPE_QRCODE,
			ID_CODETYPE_PDF417,
			ID_CODETYPE_MICROQR,
			ID_CODETYPE_AZTEC,
			ID_CODETYPE_VERICODE
		};

		int codeTypeCount = sizeof(allCodeTypes) / sizeof(allCodeTypes[0]);
		for (int i = 0; i < codeTypeCount; i++)
		{
			nRet = curDevice->addCodeType(allCodeTypes[i]);
			if (ID_OK != nRet)
			{
				CString errorMsg;
				errorMsg.Format(TEXT("add CodeType %d failed"), allCodeTypes[i]);
				ShowMsg(errorMsg, nRet);
			}
		}

		// ch:添加一维码相关码制 | en:Add linear barcode type
		IDCodeType barCodeTypes[] = {
			ID_CODETYPE_CODE39,
			ID_CODETYPE_CODE128,
			ID_CODETYPE_EAN8,
			ID_CODETYPE_EAN13,
			ID_CODETYPE_UPC_A,
			ID_CODETYPE_UPC_E,
			ID_CODETYPE_CODE93,
			ID_CODETYPE_ITF,
			ID_CODETYPE_GS1_128,
			ID_CODETYPE_GS1_DATABAR_EXPANDED,
			ID_CODETYPE_GS1_DATABAR,
			ID_CODETYPE_CODEBAR
		};

		// ch:设置一维码算法相关参数 | en:Set linear barcode algorithm parameters
		ID_BARCODE_PARAM barCodeParam;
		IDCodeParam codeParam;

		// ch:配置一维码参数 | en:Configure linear barcode parameters
		VarFlags varFlags;
		for (int i = 0; i < codeTypeCount; i++)
		{
			varFlags.set(barCodeTypes[i]);
		}

		barCodeParam.Type = varFlags.get();
		codeParam.setBarCodeParam(barCodeParam);

		nRet = curDevice->setCodeCategoryParam(ID_CATEGORY_LINEAR_BARCODE, codeParam);
		if (nRet != ID_OK) {
			CString errorMsg;
			errorMsg.Format(TEXT("设置一维码算法参数失败 %d failed"), nRet);
			ShowMsg(errorMsg, nRet);
		}
	}
}

void CBasicDemoDlg::OnBnClickedSaveSolutionButton()
{
	int index = GetCurrentIndex();
	IDDevice *curDevice = (IDDevice*)m_DevHandel.at(m_isopenedCamSN[index]);
	if (!curDevice)
	{
		ShowMsg(TEXT("Camera device is not initialized"), -1);
		return;
	}

	// ch:保存方案 | en: save solution
	long nRet = curDevice->downLoadCurrentSolution();
	if (ID_OK != nRet)
	{
		ShowMsg(TEXT("save solution failed"), nRet);
	}
}


void CBasicDemoDlg::OnCbnSelchangeCodtypeCombo()
{
	// TODO: 在此添加控件通知处理程序代码
}
