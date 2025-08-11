
#include "IDViewerSDK.h"
#include <iostream>

#include <thread>
#include <regex>
#include <string>
#include <bitset>
#include <sstream>
#include <fstream>
#include <set>
#include <thread>
#include <chrono>
#include <atomic>
#if defined(_WIN32) || defined(_WIN64)
#include <conio.h>
#include <windows.h>
#include <WinSock.h>
#include <iphlpapi.h>
#pragma comment(lib,"ws2_32.lib")
#pragma comment(lib,"iphlpapi.lib")
#endif
using namespace IDVIEWER;
using namespace std;

#define IMG_SAVE_PATH	"./"

// ch:采集回调接口 | en:Grab Callback interface
class IDDecodeCallback : public IDCallback
{
public:
	IDDecodeCallback() = default;
	~IDDecodeCallback() = default;

	void resultNotify(IDDevice *device, IDImage *image, IDDecodeInfo &decodeInfo)
	{
		std::cout << "[IDDecodeCallback]resultNotify,status:" << decodeInfo.decodeStatus << ",successCount:" << decodeInfo.successCount
			<< ",failedCount:" << decodeInfo.failedCount << ",decodeCount:" << decodeInfo.decodeCount << endl;

		vector<IDDecodeROIInfo> decodeROIVec = decodeInfo.decodeROI;

		for (IDDecodeROIInfo curDecodeROI : decodeROIVec)
		{
			cout << "[IDDecodeCallback]Current decode ROI:" << curDecodeROI.roiIndex << endl;
			vector<IDDecodeResult> decodeResultVec = curDecodeROI.decodeReuslt;
			for (IDDecodeResult curDecodeResult : decodeResultVec)
			{
				cout << "\tCurrent decode conbination:" << curDecodeResult.conbination << endl;
				vector<IDQRCodeResult> qrDecodeVec = curDecodeResult.qrResults;
				for (IDQRCodeResult curQR : qrDecodeVec)
				{
					cout << "\t QR Reuslt:" << curQR.codeString << endl;
				}

				vector<IDDMCodeResult> dmDecodeVec = curDecodeResult.dmResults;
				for (IDDMCodeResult curDM : dmDecodeVec)
				{
					cout << "\t DM Reuslt:" << curDM.codeString << endl;
				}

				vector<IDBarCodeResult> barcodeDecodeVec = curDecodeResult.barcodeResults;
				for (IDBarCodeResult curBarcode : barcodeDecodeVec)
				{
					cout << "\t Barcode Reuslt:" << curBarcode.codeString << endl;
				}

				vector<IDPDF417CodeResult> pdf417DecodeVec = curDecodeResult.pdf417Results;
				for (IDPDF417CodeResult curPDF417 : pdf417DecodeVec)
				{
					cout << "\t PDF417 Reuslt:" << curPDF417.codeString << endl;
				}
			}
		}
		resultNotify(device, image);
	}

	int index_num = 0;
	void resultNotify(IDDevice *device, IDImage *image)
	{
		string saveImagePath = string(IMG_SAVE_PATH).append("img_").append(to_string(index_num)).append(".bmp");
		cout << "[IDDecodeCallback]save image:" << saveImagePath << endl;;
		bool saveRet = image->SaveImage(saveImagePath.c_str());
		cout << "[IDDecodeCallback]save image ret:" << saveRet << endl;
		index_num++;
	}

	void eventNotify(IDDevice *device, long eventID)
	{
		std::cout << "[IDDecodeCallback]eventNotify eventID:" << eventID << endl;
	}
};

// ch:等待按键输入 | en:Wait for key press
void WaitForKeyPress(void)
{
#if defined(_WIN32) || defined(_WIN64)
	while (!_kbhit())
	{
		Sleep(10);
	}
	_getch();
#else
	int c;
	while ((c = getchar()) != '\n' && c != EOF);
	getchar();
#endif
}

// ch:打印设备信息 | en:Print Device Info
bool PrintDeviceInfo(const std::list<IDDeviceInfo>& deviceList)
{
	int index = 0;
	for (const auto& device : deviceList)
	{
		cout << "[" << index << "]" << "SN:" << device.cameraSN << ",IP:" << device.cameraIP << ",Model:" << device.cameraModel
			<< ",Version:" << device.cameraSoftwareVersion << endl;
		index++;
	}
	return true;
}

int main(int argc, char *argv[])
{
	long nRet = ID_OK;
	// ch:初始化SDK | en:Init SDK
	IDVIEWER_Init();
	do {
		// ch:查询设备 | en:search device
		list<IDDeviceInfo> deviceList;
		nRet = IDVIEWER_DiscoveryDevices(deviceList, 3000);
		if (ID_OK != nRet)
		{
			printf("Enum Devices fail! nRet [%d]\n", nRet);
			break;
		}

		if (!deviceList.empty())
		{
			PrintDeviceInfo(deviceList);
		}
		else
		{
			printf("Find No Devices!\n");
			break;
		}
	
		printf("Please Input device index(0-%d):", (deviceList.size()) - 1);
		unsigned int nIndex = 0;
#if defined (_WIN32) || defined(_WIN64)
		scanf_s("%d", &nIndex);
#else
		scanf("%d", &nIndex);
#endif

		if (nIndex >= deviceList.size() || nIndex < 0)
		{
			printf("Input error!\n");
			break;
		}

		// ch:选择设备并创建句柄 | en:Select device and create handle
		std::list<IDDeviceInfo>::iterator deviceIt = deviceList.begin();
		std::advance(deviceIt, nIndex);
		cout << "select device info" << ",SN:" << deviceIt->cameraSN << ",IP:" << deviceIt->cameraIP << ",Model:" << deviceIt->cameraModel
			<< ",Version:" << deviceIt->cameraSoftwareVersion << endl;

		IDDevice *curDevice = nullptr;
		nRet = IDVIEWER_CreateDevice(*deviceIt, &curDevice);
		if (ID_OK != nRet)
		{
			printf("Create Handle fail! nRet [%d]\n", nRet);
			break;
		}

		// ch:注册抓图回调 | en:Register image callback
		curDevice->registCallBackClass(new IDDecodeCallback);

		// ch:打开设备 | en:Open device
		nRet = curDevice->open();
		if (ID_OK != nRet)
		{
			printf("Open Device fail! nRet [%d]\n", nRet);
			break;
		}

		// ch:调试 | en:debug device
		nRet = curDevice->startDebugging();
		if (ID_OK != nRet)
		{
			printf("start debugging fail! nRet [%d]\n", nRet);
			break;
		}

		// ch:软触发采图 | en:Start grab image
		nRet = curDevice->captureImage(nullptr);
		if (ID_OK != nRet)
		{
			printf("Start Grabbing fail! nRet [%d]\n", nRet);
			break;
		}

		// ch:停止调试 | en:stop debug
		nRet = curDevice->stop();
		if (ID_OK != nRet)
		{
			printf("stop debugging fail! nRet [%d]\n", nRet);
			break;
		}

		// ch:关闭设备 | en:Close device
		nRet = curDevice->close();
		if (ID_OK != nRet)
		{
			printf("Close Device fail! nRet [%d]\n", nRet);
			break;
		}

		// ch:销毁设备 | en:Destroy Device
		curDevice->release();
		curDevice = nullptr;
	} while (1);
	// ch:清理SDK资源| en:UnInit SDK
	IDVIEWER_UnInit();
	printf("Press a key to exit.\n");
	WaitForKeyPress();
	return 0;
}
