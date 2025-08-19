#pragma once

#include <QtWidgets/QMainWindow>
#include "ui_BaseDemo.h"

#include <QMessageBox>
#include <QStringList>
#include <QString>
#include <QThread>

#include "IDViewerSDK.h"
#include "IPConfigWidget.h"

#if defined(_WIN32) || defined(_WIN64)
#include <WS2tcpip.h>
#include <iphlpapi.h>
#pragma comment(lib, "Ws2_32.lib")
#pragma comment(lib, "wsock32.lib")
#pragma comment(lib, "IPHlpApi.Lib")
#else
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <unistd.h>
#include <netdb.h>
#include <ifaddrs.h>
#endif

#include "Utils.h"

#include <QDebug>

using namespace IDVIEWER;
using namespace std;

class BaseDemo : public QMainWindow, public IDCallback
{
	Q_OBJECT

public:
	BaseDemo(QWidget *parent = Q_NULLPTR);
	~BaseDemo();

private slots:
	// 搜索设备
	void on_pushButton_Search_clicked();
	// 打开设备
    void on_pushButton_Open_clicked();
	// 关闭设备
	void on_pushButton_Close_clicked();
	// 开始采集
	void on_pushButton_StartGrabbing_clicked();
	// 停止采集
	void on_pushButton_StopGrabbing_clicked();
	// 参数获取
	void on_pushButton_GetParameters_clicked();
	// 参数设置
	void on_pushButton_SetParameters_clicked();
	// 显示图片
	void on_displayImg(QImage img);
	// 保存图片
	void on_pushButton_SaveImg_clicked();
	// IP设置
	void on_pushButton_IPConfig_clicked();
	
private:
	// 刷新界面控件
	void RefreshUI();

private:
	// 刷新参数信息
	void RefreshParameters();
	// ch:结果回调通知
	void resultNotify(IDDevice *device, IDImage *image, IDDecodeInfo &decodeInfo) override;
	void resultNotify(IDDevice *device, IDImage *image) override;
	// ch:事件信息回调
	void eventNotify(IDDevice *device, long eventID) override;
	// 图像转换
	QImage CreateQImageFromRawData(IDImage& img);

private:
	// 设置曝光时间
	unsigned int SetExposureTime(const QString value);
	// 设置增益
	unsigned int SetGain(const QString value);
	// 设置帧率
	unsigned int SetFrameRate(const QString value);

private:
	QString i4tos(uint32_t ip);

private:
	list<IDDeviceInfo> m_stDevList;				// ch:设备列表 | en:Device List
	IDDevice *m_curDevice;				// 当前设备句柄
	IDImage m_curImage;
	IDImage m_curImage2;

	bool m_bStartGrabbing;
	bool m_devIsOpen;

private:
	Ui::BaseDemoClass ui;
};
