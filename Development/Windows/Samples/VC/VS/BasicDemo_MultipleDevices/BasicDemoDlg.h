
// BasicDemoDlg.h : 头文件
//

#pragma once

#include "afxwin.h"

#include <gdiplus.h>
#pragma comment(lib, "gdiplus.lib")

#include<iostream>
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include "IDViewerSDK.h"
#include<vector>
#include<map>
#include <codecvt>
#include <WS2tcpip.h>
#pragma comment(lib, "Ws2_32.lib")
#pragma comment(lib, "wsock32.lib")
#include <iphlpapi.h>
#pragma comment(lib, "IPHlpApi.Lib")

using namespace Gdiplus;
using namespace IDVIEWER;
using namespace std;

// CBasicDemoDlg 对话框
class CBasicDemoDlg : public CDialogEx, public IDCallback
{
// 构造
public:
	CBasicDemoDlg(CWnd* pParent = NULL);	// 标准构造函数

// 对话框数据
	enum { IDD = IDD_BASICDEMO_DIALOG };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 支持


// 实现
protected:
	HICON m_hIcon;

	// 生成的消息映射函数
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedSearchButton();
	afx_msg void OnBnClickedOpenButton();
	afx_msg void OnBnClickedCloseButton();
	afx_msg void OnBnClickedStartGrabbingButton();
	afx_msg void OnBnClickedStopGrabbingButton();
	afx_msg void OnBnClickedSoftwareTriggerCheck();
	afx_msg void OnBnClickedSoftwareOnceButton();
	afx_msg void OnBnClickedGetParameterButton();
	afx_msg void OnBnClickedSetParameterButton();
	afx_msg void OnCbnSelchangePixelFormatCombo();
	afx_msg void OnClose();

	virtual BOOL PreTranslateMessage(MSG* pMsg);

public:
	CComboBox m_ctrlDeviceCombo;
	CStatic m_ImageControl;
	CStatic m_ImageControl_1;
	CButton m_STCheck;
	CComboBox m_pixelFormatComboControl;
	CString m_pixelFormatComboVal;
	CEdit m_exposureEditControl;
	int m_exposureEditValue;
	CEdit m_gainEditControl;
	int m_gainEditValue;
	CEdit m_frameRateEditControl;
	float m_frameRateEditValue;
	CEdit m_focusLocationEditControl;
	float m_focusLocationEditValue;
	CComboBox m_ctrlDeviceCodeType;
	CEdit m_ROIEditControl;
	CString m_ROIEditValue;

public:
	// ch:把转换后的图像显示到界面上 | en:Display the converted image on the Form
	void DisplayImage(Gdiplus::Bitmap* pDstBitmap);
	void DisplayImage_1(Gdiplus::Bitmap* pDstBitmap);
	// ch:设置显示调色板（Mono8） | en:Set Palette
	void SetPalette(Gdiplus::Bitmap* bmap);
	// ch:获取当前读码器序列号 | en:Get Current Camera SN
	std::string GetSN();
	// ch:获取当前读码器下标 | en:Get Current Camera Index
	int GetCurrentIndex();
	int GetCurrentIndexByDevice(IDDevice *device);
    // ch:结果回调通知
	void resultNotify(IDDevice *device, IDImage *image, IDDecodeInfo &decodeInfo) override;
	void resultNotify(IDDevice *device, IDImage *image) override;
	// ch:事件信息回调
	void eventNotify(IDDevice *device, long eventID) override;
private:
	// ch:显示弹窗信息 | en:Show Dialog Message
	void ShowMsg(CString csMessage, unsigned int nErrorNum);
	// ch:更新界面控件禁用状态 | en:Update Form control disable state
	void RefreshWindow();
	// ch:更新触发模式状态到界面 | en:Update triggermode status to Form
	void RefreshTriggerModeStatus();

	// ch:获取曝光时间 | en:Get ExposureTime Value
	unsigned int GetExposureTime();
	// ch:设置曝光时间 | en:Set ExposureTime Value
	unsigned int SetExposureTime();
	// ch:获取增益 | en:Get Gain Value
	unsigned int GetGain();
	// ch:设置增益 | en:Set Gain Value
	unsigned int SetGain();
	// ch:获取帧率 | en:Get FPS Value
	unsigned int GetFrameRate();
	// ch:设置帧率 | en:Set FPS Value
	unsigned int SetFrameRate();
	// ch:获取图像格式 | en:Get PixelFormat
	unsigned int GetPixelFormat();
	// ch:设置图像格式 | en:Set PixelFormat
	unsigned int SetPixelFormat();

	// ch:ip解析成string类型 | en:Parse IP to string type
	std::string i4tos(uint32_t ip);

private:
	list<IDDeviceInfo> m_stDevList;				// ch:设备列表 | en:Device List

	void* m_hGrabThread;						// ch:取流线程句柄 | en:Grab thread handle
	void* m_hGrabThread_1;				
	std::vector<bool> m_bThreadState;			// ch:线程状态 | en:Thread Status
	BOOL m_bDeviceReady;						// ch:是否存在读码器 | en:Judge Camera exists 
	
	std::vector<std::string> m_isopenedCamSN;	// ch:已打开读码器SN | en:Camera SN has been opened.
	std::vector<bool> m_bStartGrabbing;			// ch:读码器采集状态 | en:Camera Start Grab Status
	std::map<std::string, void*> m_DevHandel;	// ch:读码器句柄容器 | en:Camera handle container
	unsigned int m_openedcount;					// ch:已打开读码器数目 | en:count of Opened Camera
	enum ImageSaveType
	{
		Type_NONE = 0,
		Type_BMP,
		Type_JPG,
		Type_TIFF,
		Type_PNG,
	};
	ImageSaveType m_imageSaveType;				// ch:保存图像类型 | en:Save Image Type

	CRITICAL_SECTION m_hSaveImageMux;			// ch:线程互斥 | en:Thread mutual exclusion
public:
	afx_msg void OnCbnSelchangeDeviceCombo();
	afx_msg void OnBnClickedAutoFocusButton2();
	afx_msg void OnBnClickedSetParameterButton2();
	afx_msg void OnBnClickedSaveSolutionButton();
	afx_msg void OnCbnSelchangeCodtypeCombo();
};
