#include "BaseDemo.h"

BaseDemo::BaseDemo(QWidget *parent)
	: QMainWindow(parent),
	m_curDevice(nullptr),
	m_devIsOpen(false),
	m_bStartGrabbing(false)
{
	ui.setupUi(this);
	ui.label_DisplayImg->setStyleSheet("border: 1px solid black");

	on_pushButton_Search_clicked();
	RefreshUI();
}

BaseDemo::~BaseDemo()
{
    if (m_curDevice)
    {
        if (m_devIsOpen)
        {
            if (m_bStartGrabbing)
            {
                m_curDevice->stop();
            }
            m_curDevice->close();
        }
        m_curDevice->release();
        m_curDevice = nullptr;
    }
}

void BaseDemo::on_pushButton_Search_clicked()
{
	// ch:搜索读码器 | en:Discovery Camera
	long nRet = IDVIEWER_DiscoveryDevices(m_stDevList, 1000);
	if (ID_OK != nRet)
	{
		Utils::showMsg(this, QString("SearchCameras"), nRet);
		return;
	}

	if (m_stDevList.size() == 0)
	{
		Utils::showMsg(this, QString("Discovery devices Success, but found 0 device."), 0);
		return;
	}

	// ch:读码器列表显示到界面 | en:The Camera list is displayed on the Form
	int i = 0;
	QStringList devList;
	for (const auto& info : m_stDevList)
	{
		QString devModelName = info.cameraModel.c_str();
		QString devSerialNumber = info.cameraSN.c_str();
		QString devIp = info.cameraIP.c_str();
		QString stDev = QString("[%1] GigE: %2(%3)----[%4]").arg(i++).arg(devModelName).arg(devSerialNumber).arg(devIp);
		devList.append(stDev);
	}

	ui.comboBox_DevList->clear();
	ui.comboBox_DevList->addItems(devList);
	ui.comboBox_DevList->setCurrentIndex(0);
}

void BaseDemo::on_pushButton_Open_clicked()
{
	int index = ui.comboBox_DevList->currentIndex();
	if (index < 0 || index > m_stDevList.size())
	{
		return;
	}

	// ch:创建读码器句柄 | en:Create Camera Handle
	std::list<IDDeviceInfo>::iterator deviceIt = m_stDevList.begin();
	std::advance(deviceIt, index);
	long nRet = IDVIEWER_CreateDevice(*deviceIt, &m_curDevice);
	if (ID_OK != nRet)
	{
		Utils::showMsg(this, QString("Create device failed"), nRet);
		return;
	}

	// ch:注册抓图回调 | en:Register image callback
	m_curDevice->registCallBackClass(this);

	// ch:打开读码器 | en:Open Camera
	nRet = m_curDevice->open();
	if (ID_OK != nRet)
	{
		Utils::showMsg(this, QString("Open device failed"), nRet);
		return;
	}

	m_devIsOpen = true;
	RefreshUI();
	RefreshParameters();
}

void BaseDemo::on_pushButton_Close_clicked()
{
	// ch:关闭读码器 | en:Create Camera
	long nRet = m_curDevice->close();
	if (ID_OK != nRet)
	{
		Utils::showMsg(this, QString("Close device failed"), nRet);
		return;
	}

	// ch:释放读码器句柄 | en:Free Camera Handle
	m_curDevice->release();
	m_curDevice = nullptr;

	m_devIsOpen = false;
	RefreshUI();
}

void BaseDemo::on_pushButton_StartGrabbing_clicked()
{
	// ch:自由触发 | en:auto trigger
	IDGeneralParam enableParam(false);
	long nRet = m_curDevice->setParamValue(ID_PARAM_TRIGGER_STATUS, enableParam);
	if (nRet != ID_OK)
	{
		Utils::showMsg(this, QString("set trigger status Param failed"), nRet);
		return;
	}

	// ch:调试 | en:debug device
	nRet = m_curDevice->startDebugging();
	if (ID_OK != nRet)
	{
		Utils::showMsg(this, QString("start debugging failed"), nRet);
		return;
	}

	m_bStartGrabbing = true;
	RefreshUI();
}

void BaseDemo::on_pushButton_StopGrabbing_clicked()
{
	// ch:停止 | en:stop device
	long nRet = m_curDevice->stop();
	if (ID_OK != nRet)
	{
		Utils::showMsg(this, QString("stop debugging failed"), nRet);
		return;
	}

	// ch:触发模式 | en: enable trigger mode
	IDGeneralParam enableParam(true);
	nRet = m_curDevice->setParamValue(ID_PARAM_TRIGGER_STATUS, enableParam);
	if (nRet != ID_OK)
	{
		Utils::showMsg(this, QString("set trigger status Param failed"), nRet);
		return;
	}

	m_bStartGrabbing = false;

	RefreshUI();
}

void BaseDemo::on_pushButton_GetParameters_clicked()
{
	// ch:获取当前方案图像设置页参数 | en:get image params
	IDSolutionImage solutionImage;
	long nRet = m_curDevice->getSolutionImageParams(solutionImage);
	if (nRet != ID_OK)
	{
		Utils::showMsg(this, QString("Get Image Params failed"), nRet);
		return;
	}

	for (IDSolutionImageParams curImageParas : solutionImage.solutionImageParams)
	{
		ui.lineEdit_Exposure->setText(QString::number(curImageParas.exposure));
		ui.lineEdit_Gain->setText(QString::number(curImageParas.gain));
		ui.lineEdit_FrameRate->setText(QString::number(curImageParas.gamma));
		return;
	}
}

void BaseDemo::on_pushButton_SetParameters_clicked()
{
	QString exposureTime = ui.lineEdit_Exposure->text();
	QString gain = ui.lineEdit_Gain->text();
	QString gamma = ui.lineEdit_FrameRate->text();

	unsigned int nReVal = SetExposureTime(exposureTime);
	if (nReVal != ID_OK)
	{
		Utils::showMsg(this, QString("Set exposureTime failed"), nReVal);
		return;
	}

	nReVal = SetGain(gain);
	if (nReVal != ID_OK)
	{
		Utils::showMsg(this, QString("Set Gain failed"), nReVal);
		return;
	}

	nReVal = SetFrameRate(gamma);
	if (nReVal != ID_OK)
	{
		Utils::showMsg(this, QString("Set gamma failed"), nReVal);
		return;
	}
}

void BaseDemo::on_displayImg(QImage img)
{
	//ui.label_DisplayImg->setPixmap(QPixmap::fromImage(img));
	ui.label_DisplayImg->setPixmap(QPixmap::fromImage(img.scaled(QSize(300, 300), Qt::KeepAspectRatio, Qt::SmoothTransformation)));
}

#include <iostream>
#include <windows.h>  // 头文件
#include <regex>
#include <string>
#include <bitset>
#include <sstream>
#include <fstream>
#include <set>
#include <thread>
#include <chrono>
#include <atomic>
#include <windows.h>
#include <WinSock.h>
#include <iphlpapi.h>
void checkMem()
{
	MEMORYSTATUSEX memInfo;
	memInfo.dwLength = sizeof(memInfo);
	GlobalMemoryStatusEx(&memInfo);

	DWORDLONG totalMemory = memInfo.ullTotalPhys;
	DWORDLONG freeMemory = memInfo.ullAvailPhys;
	DWORDLONG usedMemory = totalMemory - freeMemory;

	std::cout << "Total Memory: " << totalMemory << " bytes" << std::endl;
	std::cout << "Free Memory: " << freeMemory << " bytes" << std::endl;
	std::cout << "Used Memory: " << usedMemory << " bytes" << std::endl;


	std::ostringstream oss;
	oss << "Total Memory: " << totalMemory << " bytes\n";
	oss << "Free Memory: " << freeMemory << " bytes\n";
	oss << "Used Memory: " << usedMemory << " bytes\n";
	OutputDebugStringA(oss.str().c_str());
}


void BaseDemo::on_pushButton_SaveImg_clicked()
{
	IDImageFormat imageFormat =  (IDImageFormat)ui.comboBox_ImgType->currentIndex();
	string saveImagePath = string("./").append("img");

	if (ID_IMAGE_FORMAT_JPG == imageFormat)
	{
		saveImagePath.append(".jpg");
	}
	else if (ID_IMAGE_FORMAT_PNG == imageFormat)
	{
		saveImagePath.append(".png");
	}
	else
	{
		saveImagePath.append(".bmp");
	}
	
	bool saveRet = m_curImage.SaveImage(saveImagePath.c_str());
	if (saveRet)
	{
		Utils::showMsg(this, QString("Save image Scuess"));

		for (int i = 0; i < 50000; i++)
		{
			m_curImage2 = m_curImage.DeepCopy();
#ifdef WIN32
			checkMem();
#endif
		}
	}
	else
	{
		Utils::showMsg(this, QString("Save image failed."));
	}

}

void BaseDemo::on_pushButton_IPConfig_clicked()
{
    int index = ui.comboBox_DevList->currentIndex();
    if (index < 0 || index > m_stDevList.size())
    {
        return;
    }

    std::list<IDDeviceInfo>::iterator deviceIt = m_stDevList.begin();
    std::advance(deviceIt, index);
    IPConfigWidget* dlg = new IPConfigWidget(this, *deviceIt);
    int result = dlg->exec();

    if (result == QDialog::Accepted)
    {
        m_devIsOpen = false;
        RefreshUI();
        on_pushButton_Search_clicked();
    }
}

void BaseDemo::RefreshParameters()
{
	on_pushButton_GetParameters_clicked();
}

unsigned int BaseDemo::SetExposureTime(const QString value)
{
	// ch:设置曝光 | en: set expoure
	long nRet = m_curDevice->setExposure(0, value.toInt());
	if (nRet != ID_OK)
	{
		Utils::showMsg(this, QString("set exposure params failed"), nRet);
	}
	return nRet;
}

unsigned int BaseDemo::SetGain(const QString value)
{
	// ch:设置增益 | en:set gain
	long nRet = m_curDevice->setGain(0, value.toDouble());
	if (nRet != ID_OK)
	{
		Utils::showMsg(this, QString("set gain params failed"), nRet);
	}

	return nRet;
}

unsigned int BaseDemo::SetFrameRate(const QString value)
{
	// ch:设置珈玛 | en:set gamaa
	long nRet = m_curDevice->setGamma(0, value.toDouble());
	if (nRet != ID_OK)
	{
		Utils::showMsg(this, QString("setGamma params failed"), nRet);
	}
	return nRet;
}

QString BaseDemo::i4tos(uint32_t ip)
{
#if defined(_WIN32) || defined(_WIN64)
	struct in_addr addr;
	addr.s_addr = ip;
	char buf[INET_ADDRSTRLEN]; // INET_ADDRSTRLEN is defined to be 16

	if (inet_ntop(AF_INET, &addr, buf, INET_ADDRSTRLEN) == nullptr) {
		// Handle error case if inet_ntop fails
		return QString();
	}

	return QString("%1").arg(buf);
#else
	struct in_addr addr = { 0 };
	addr.s_addr = ip;
	char buf[INET_ADDRSTRLEN] = { 0 };

	if (inet_ntop(AF_INET, &addr, buf, INET_ADDRSTRLEN) == nullptr)
	{
		return QString();
	}

	return QString::fromLocal8Bit(reinterpret_cast<char*>(buf));
#endif
}

void BaseDemo::RefreshUI()
{
	ui.pushButton_Open->setEnabled(!m_devIsOpen);
	ui.pushButton_Close->setEnabled(m_devIsOpen);

	ui.groupBox_GrabbingImage->setEnabled(m_devIsOpen);
	ui.groupBox_SaveImg->setEnabled(m_devIsOpen);
	ui.groupBox_Parameter->setEnabled(m_devIsOpen);

	ui.pushButton_StartGrabbing->setEnabled(m_devIsOpen && !m_bStartGrabbing);
	ui.pushButton_StopGrabbing->setEnabled(m_devIsOpen && m_bStartGrabbing);

	ui.comboBox_DevList->setEnabled(!m_devIsOpen);

	ui.groupBox_SaveImg->setEnabled(m_devIsOpen);
}

QImage BaseDemo::CreateQImageFromRawData(IDImage& img)
{
	if (img.Width() <= 0 || img.Height() <= 0 || img.Channels() <= 0)
		return QImage(); 

	int width = img.Width();
	int height = img.Height();
	int channels = img.Channels();
	unsigned char* data = img.ImageData();

	QImage::Format format = QImage::Format_Invalid;

	switch (channels)
	{
	case 1: 
		format = QImage::Format_Grayscale8;
		break;
	case 3:
		format = QImage::Format_RGB888;
		break;
	case 4:
		format = QImage::Format_RGBA8888;
		break;
	default:
		return QImage(); 
	}

	QImage qImage(data, width, height, img.Step(), format);

	if (format == QImage::Format_Grayscale8)
	{
		QImage convertedImage = qImage.convertToFormat(QImage::Format_RGB888);
		return convertedImage;
	}

	return qImage;
}


void BaseDemo::resultNotify(IDDevice *device, IDImage *image, IDDecodeInfo &decodeInfo)
{
	m_curImage = image->DeepCopy();
	on_displayImg(CreateQImageFromRawData(*image));
}

void BaseDemo::resultNotify(IDDevice *device, IDImage *image)
{
	m_curImage = image->DeepCopy();
	on_displayImg(CreateQImageFromRawData(*image));
}

//事件信息回调
void BaseDemo::eventNotify(IDDevice *device, long eventID)
{
	if (ID_MSG_DEVICE_CONNECTION_CLOSED == eventID)
	{
		//if (!device) { ShowMsg(TEXT("device connect closed!"), -1); }
	}
}