#include <stdio.h>
#include <iostream>
#if defined(_WIN32) || defined(_WIN64)
#include <Windows.h>
#include <conio.h>
#else
#include<unistd.h>
#endif
#include "IDViewerSDK.h"
#include <thread>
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
		cout << "[IDDecodeCallback]save image nRet:" << saveRet << endl;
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
		std::cout << "[" << index << "]" << "SN:" << device.cameraSN << ",IP:" << device.cameraIP << ",Model:" << device.cameraModel
			<< ",Version:" << device.cameraSoftwareVersion << endl;
		index++;
	}
	return true;
}

// ch:TCP服务参数配置 | en:TCP Server Parameter Configuration 
bool onTcpServerConfig(IDDevice *device)
{
    long nRet = ID_OK;

    // ch:设置TCP触发服务端口(1-65535) | en:Set TCP trigger server port(1-65535)
    unsigned int tcpserverTriggerPort = 1024;
    IDGeneralParam tcpserverTriggerPortParam(tcpserverTriggerPort);
    nRet = device->setParamValue(ID_PARAM_TCPSEVER_TRIGGER_PORT, tcpserverTriggerPortParam);
    if (nRet != ID_OK) {
        cout << "Failed to set trigger server port, error code:" << nRet << endl;
        return false;
    }

    // ch:设置是否使用十六进制方式通信 | en:Set whether to use hexadecimal communication
    bool hexEnable = false;
    IDGeneralParam hexEnableParam(hexEnable);
    nRet = device->setParamValue(ID_PARAM_TCPSEVER_TRIGGER_HEX_ENABLE, hexEnableParam);
    if (nRet != ID_OK) {
        cout << "Failed to set communication mode, error code:" << nRet << endl;
        return false;
    }

    // ch:设置是否使用指令模糊匹配 | en:Set whether to use fuzzy command matching
    bool fuzzyMatchEnable = false;
    IDGeneralParam fuzzyMatchEnableParam(fuzzyMatchEnable);
    nRet = device->setParamValue(ID_PARAM_TCPSEVER_TRIGGER_IS_FUZZY_MATCH_ENABLE_CMD, fuzzyMatchEnableParam);
    if (nRet != ID_OK) {
        cout << "Failed to set fuzzy command matching, error code: " << nRet << endl;
        return false;
    }

    // ch:设置触发开始命令字符串 | en:Set trigger start command string
    string triggerStartCmd = "start";
    IDGeneralParam triggerStartCmdParam(triggerStartCmd);
    nRet = device->setParamValue(ID_PARAM_TCPSEVER_TRIGGER_START_CMD, triggerStartCmdParam);
    if (nRet != ID_OK) {
        cout << "Failed to set trigger start command, error code:" << nRet << endl;
        return false;
    }

    // ch:设置触发停止命令字符串 | en:Set trigger stop command string
    string triggerStopCmd = "stop";
    IDGeneralParam triggerStopCmdParam(triggerStopCmd);
    nRet = device->setParamValue(ID_PARAM_TCPSEVER_TRIGGER_STOP_CMD, triggerStopCmdParam);
    if (nRet != ID_OK) {
        cout << "Failed to set trigger stop command, error code:" << nRet << endl;
        return false;
    }

    // ch:设置是否启用TCP结果输出 | en:Set whether to enable TCP result output
    bool triggerOutPutEnable = true;
    IDGeneralParam triggerOutPutEnableParam(triggerOutPutEnable);
    nRet = device->setParamValue(ID_PARAM_OUTPUT_TCPSEVER_ENABLE, triggerOutPutEnableParam);
    if (nRet != ID_OK) {
        cout << "Failed to enable result output, error code:" << nRet << endl;
        return false;
    }

    // ch:设置TCP结果输出端口(1-65535) | en:Set TCP result output port(1-65535)
    unsigned int triggerOutPutPort = 1024;
    IDGeneralParam triggerOutPutPortParam(triggerOutPutPort);
    nRet = device->setParamValue(ID_PARAM_OUTPUT_TCPSEVER_PORT, triggerOutPutPortParam);
    if (nRet != ID_OK) {
        cout << "Failed to set result output port, error code:" << nRet << endl;
        return false;
    }
    
    cout << "TCP server configuration completed successfully!" << endl;
    return true;
}

// ch:硬件触发参数配置 | en:Hardware Trigger Parameter Configuration
bool onHardwareTriggerConfig(IDDevice *device)
{
    long nRet = ID_OK;

ID_INPUT_TRIGGER_MODE:
    cout << "Please select trigger mode:" << endl;
    cout << "1. Low level" << endl;
    cout << "2. High level" << endl;
    cout << "3. Rising edge" << endl;
    cout << "4. Falling edge" << endl;
    cout << "Enter option number: ";
    char subInput;
    cin >> subInput;

    if (subInput == '1')
    {
        // ch:设置极性 | en:Set polarity
        unsigned int polarity = ID_HARDWARE_TRRIGER_LOW_LEVEL;
        IDGeneralParam polarityParam(polarity);
        nRet = device->setParamValue(ID_PARAM_HARDWARE_TRIGGER_POLARITY, polarityParam);
        if (nRet != ID_OK) {
            cout << "Failed to set hardware trigger polarity, error code:" << nRet << endl;
            return false;
        }

        // ch:设置最大解码数使能 | en:Set max decode number enable
        bool enableCodeNum = false;
        IDGeneralParam enableCodeNumParam(enableCodeNum);
        nRet = device->setParamValue(ID_PARAM_HARDWARE_TRIGGER_CODE_NUM_ENABLE, enableCodeNumParam);
        if (nRet != ID_OK) {
            cout << "Failed to set max decode number enable, error code:" << nRet << endl;
            return false;
        }

        // ch:设置高低电平数目统计使能 | en:Set statistic by number enable
        bool statisticByNumEnable = false;
        IDGeneralParam statisticByNumEnableParam(statisticByNumEnable);
        nRet = device->setParamValue(ID_PARAM_HARDWARE_TRIGGER_STATISTIC_BY_NUM_ENABLE, statisticByNumEnableParam);
        if (nRet != ID_OK) {
            cout << "Failed to set statistic by number enable, error code:" << nRet << endl;
            return false;
        }

        // ch:设置码数目 | en:Set code number
        unsigned int codeNum = 1;
        IDGeneralParam codeNumParam(codeNum);
        nRet = device->setParamValue(ID_PARAM_HARDWARE_TRIGGER_CODE_NUM, codeNumParam);
        if (nRet != ID_OK) {
            cout << "Failed to set code number, error code:" << nRet << endl;
            return false;
        }

        // ch:设置超时时间 | en:Set timeout(ms)
        unsigned int timeout = 0;
        IDGeneralParam timeoutParam(timeout);
        nRet = device->setParamValue(ID_PARAM_HARDWARE_TRIGGER_TIMEOUT, timeoutParam);
        if (nRet != ID_OK) {
            cout << "Failed to set timeout(ms), error code:" << nRet << endl;
            return false;
        }
    }
    else if (subInput == '2')
    {
        // ch:设置极性 | en:Set polarity
        unsigned int polarity = ID_HARDWARE_TRRIGER_HIGH_LEVEL;
        IDGeneralParam polarityParam(polarity);
        nRet = device->setParamValue(ID_PARAM_HARDWARE_TRIGGER_POLARITY, polarityParam);
        if (nRet != ID_OK) {
            cout << "Failed to set hardware trigger polarity, error code:" << nRet << endl;
            return false;
        }

        // ch:设置最大解码数使能 | en:Set max decode number enable
        bool enableCodeNum = false;
        IDGeneralParam enableCodeNumParam(enableCodeNum);
        nRet = device->setParamValue(ID_PARAM_HARDWARE_TRIGGER_CODE_NUM_ENABLE, enableCodeNumParam);
        if (nRet != ID_OK) {
            cout << "Failed to set max decode number enable, error code:" << nRet << endl;
            return false;
        }

        // ch:设置高低电平数目统计使能 | en:Set statistic by number enable
        bool statisticByNumEnable = false;
        IDGeneralParam statisticByNumEnableParam(statisticByNumEnable);
        nRet = device->setParamValue(ID_PARAM_HARDWARE_TRIGGER_STATISTIC_BY_NUM_ENABLE, statisticByNumEnableParam);
        if (nRet != ID_OK) {
            cout << "Failed to set statistic by number enable, error code:" << nRet << endl;
            return false;
        }

        // ch:设置码数目 | en:Set code number
        unsigned int codeNum = 1;
        IDGeneralParam codeNumParam(codeNum);
        nRet = device->setParamValue(ID_PARAM_HARDWARE_TRIGGER_CODE_NUM, codeNumParam);
        if (nRet != ID_OK) {
            cout << "Failed to set code number, error code:" << nRet << endl;
            return false;
        }

        // ch:设置超时时间 | en:Set timeout(ms)
        unsigned int timeout = 0;
        IDGeneralParam timeoutParam(timeout);
        nRet = device->setParamValue(ID_PARAM_HARDWARE_TRIGGER_TIMEOUT, timeoutParam);
        if (nRet != ID_OK) {
            cout << "Failed to set timeout(ms), error code:" << nRet << endl;
            return false;
        }
    }
    else if (subInput == '3')
    {
        // ch:设置极性 | en:Set polarity
        unsigned int polarity = ID_HARDWARE_TRRIGER_RISING_EDEG;
        IDGeneralParam polarityParam(polarity);
        nRet = device->setParamValue(ID_PARAM_HARDWARE_TRIGGER_POLARITY, polarityParam);
        if (nRet != ID_OK) {
            cout << "Failed to set hardware trigger polarity, error code:" << nRet << endl;
            return false;
        }

        // ch:设置消抖时间 | en:Set debounce time(ms)
        unsigned int debouncetime = 2000;
        IDGeneralParam debouncetimeParam(debouncetime);
        nRet = device->setParamValue(ID_PARAM_HARDWARE_TRIGGER_DEBOUNCETIME, debouncetimeParam);
        if (nRet != ID_OK) {
            cout << "Failed to set debounce time(ms), error code:" << nRet << endl;
            return false;
        }
    }
    else if (subInput == '4')
    {
        // ch:设置极性 | en:Set polarity
        unsigned int polarity = ID_HARDWARE_TRRIGER_FALLING_EDEG;
        IDGeneralParam polarityParam(polarity);
        nRet = device->setParamValue(ID_PARAM_HARDWARE_TRIGGER_POLARITY, polarityParam);
        if (nRet != ID_OK) {
            cout << "Failed to set hardware trigger polarity, error code:" << nRet << endl;
            return false;
        }

        // ch:设置消抖时间 | en:Set debounce time(ms)
        unsigned int debouncetime = 2000;
        IDGeneralParam debouncetimeParam(debouncetime);
        nRet = device->setParamValue(ID_PARAM_HARDWARE_TRIGGER_DEBOUNCETIME, debouncetimeParam);
        if (nRet != ID_OK) {
            cout << "Failed to set debounce time(ms), error code:" << nRet << endl;
            return false;
        }
    }
    else {
        cout << "Invalid option number. please input again!" << endl;
        goto ID_INPUT_TRIGGER_MODE;
    }

	// ch:DI引脚设置为触发模式 | en:Set DI pins to trigger mode
	for (int pin = 0; pin < 3; pin++)
	{
		IDDIParams param;
		param.inputSource = IDDiInputSource::INPUT_SOURCE_TRIGGER;
		// ch:设置DI参数 | en:Set DI parameters
		long nRet = device->setDIParam(pin, param);
		if (nRet != ID_OK)
		{
			printf("Set DI param for pin %u failed, error code: %u\n", pin, nRet);
			return false;
		}
	}

    cout << "Hardware trigger configuration completed successfully!" << endl;
    return true;
}

int main(int argc, char **argv)
{
	long nRet = ID_OK;
	bool bRet = false;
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

		// ch:启用触发模式 | en: enable trigger mode
		bool triggerModeEnable = true;
		IDGeneralParam triggerModeEnableParam(triggerModeEnable);
		nRet = curDevice->setParamValue(ID_PARAM_TRIGGER_STATUS, triggerModeEnableParam);
		if (nRet != ID_OK)
		{
			printf("set trigger status Param failed nRet [%d]\n", nRet);
			break;
		}

		// ch:设置触发模式 | en: set single frame
		unsigned int triggerModel = ID_TRIGGER_HOLD_MODEL_SINGLE_FRAME; 
		IDGeneralParam triggerModelParam(triggerModel);
		nRet = curDevice->setParamValue(ID_PARAM_TRIGGER_MODLE, triggerModelParam);
		if (nRet != ID_OK)
		{
			printf("set trigger trigger Modle Param failed nRet [%d]\n", nRet);
			break;
		}

ID_INPUT_GRAB_STRATEGY:
		printf("\n**********************************\n");
		printf("* 0.ID_TRIGGER_SOURCE_HARDWARE;  *\n");
		printf("* 1.ID_TRIGGER_SOURCE_TCP_SERVER;  *\n");
		printf("************************************\n");
		printf("Please Input Grab Strategy:");

		unsigned int nGrabStrategy = 0;
#if defined (_WIN32) || defined(_WIN64)
		scanf_s("%d", &nGrabStrategy);
#else
		scanf("%d", &nGrabStrategy);
#endif
		switch (nGrabStrategy)
		{
		case 0:
		{
			// ch:硬件触发采集策略 | en:Hardware trigger grab strategy
			printf("Grab using strategy ID_TRIGGER_SOURCE_HARDWARE\n");
			unsigned int triggerSource = ID_TRIGGER_SOURCE_HARDWARE;
			IDGeneralParam triggerSourceParam(triggerSource);
			// ch:设置采集触发源为硬件 | en:Set grab trigger source to hardware
			nRet = curDevice->setParamValue(ID_PARAM_TRIGGER_SOURCE, triggerSourceParam);
			if (nRet != ID_OK) {
				printf("Failed to set trigger source to ID_TRIGGER_SOURCE_HARDWARE, error code: %d\n", nRet);
				break;
			}
			// ch:配置硬件触发参数 | en:Configure hardware trigger parameters
			if (!onHardwareTriggerConfig(curDevice)) {
				printf("Hardware trigger configuration failed!\n");
				break;
			}
			printf("Trigger source set to ID_TRIGGER_SOURCE_HARDWARE successfully.\n");
		}
		break;
		case 1:
		{
			// ch:TCP服务采集策略 | en:TCP server grab strategy
			printf("Grab using strategy ID_TRIGGER_SOURCE_TCP_SERVER\n");
			unsigned int triggerSource = ID_TRIGGER_SOURCE_TCP_SERVER;
			IDGeneralParam triggerSourceParam(triggerSource);
			// ch:设置采集触发源为TCP服务 | en:Set grab trigger source to TCP server
			nRet = curDevice->setParamValue(ID_PARAM_TRIGGER_SOURCE, triggerSourceParam);
			if (nRet != ID_OK) {
				printf("Failed to set trigger source to ID_TRIGGER_SOURCE_TCP_SERVER, error code: %d\n", nRet);
				break;
			}
			// ch:配置TCP服务参数 | en:Configure TCP server parameters
			if (!onTcpServerConfig(curDevice)) {
				printf("TCP server configuration failed!\n");
				break;
			}
			printf("Trigger source set to ID_TRIGGER_SOURCE_TCP_SERVER successfully.\n");
		}
		break;
		default:
			printf("Input error!, please input again!\n");
			goto ID_INPUT_GRAB_STRATEGY;
		}

		// ch:运行设备 | en:Start device running
		nRet = curDevice->startRunning();
		if (ID_OK != nRet) {
			printf("Failed to start device running! Error code: %d\n", nRet);
			return -1;
		}

		// ch:等待退出触发模式 | en:Wait to exit trigger mode
		printf("Press any key to exit trigger mode...\n");
		WaitForKeyPress();

		// ch:停止 | en:stop device
		nRet = curDevice->stop();
		if (ID_OK != nRet)
		{
			printf("stop startRunning failed! nRet [%d]\n", nRet);
			break;
		}

		// ch:保存方案 | en: save solution
		nRet = curDevice->downLoadCurrentSolution();
		if (ID_OK != nRet)
		{
			printf("save solution failed, nRet [%d]\n", nRet);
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
