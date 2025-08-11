#include "SdkOperate.h"

void menuItem_OpenDevice()
{
	// ch:打开设备 | en:Open device
	long nRet = m_currentDeviceHandle->open();
	if (ID_OK != nRet)
	{
		printf("Open device failed, return error code: %u: %s\n", nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("Open device success!\n");
	}
}

void menuItem_CloseDevice()
{
	// ch:关闭设备 | en:Close device
	long nRet = m_currentDeviceHandle->close();
	if (ID_OK != nRet)
	{
		printf("Close device failed, return error code: %u: %s\n", nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("Close device success!\n");
	}
}

void menuItem_startRunning()
{
	// ch:运行 | en:running device
	long nRet = m_currentDeviceHandle->startRunning();
	if (ID_OK != nRet)
	{
		printf("startRunning device failed, return error code: %u: %s\n", nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("startRunning device success!\n");
	}
}

void menuItem_startDebugging()
{
	// ch:调试 | en:debug device
	long nRet = m_currentDeviceHandle->startDebugging();
	if (ID_OK != nRet)
	{
		printf("startDebugging device failed, return error code: %u: %s\n", nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("startDebugging device success!\n");
	}
}
void menuItem_Stop()
{
	// ch:停止设备运行/调试 | en:Stop device
	long nRet = m_currentDeviceHandle->stop();
	if (ID_OK != nRet)
	{
		printf("Stop device failed, return error code: %u: %s\n", nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("Stop device success!\n");
	}
}

void menuItem_IsOpen()
{
	// ch:获取设备是否打开状态 | en:Get device open status
	bool isOpen = m_currentDeviceHandle->isOpen();
	printf("Device is %s\n", isOpen ? "open" : "closed");
}

void menuItem_IsRunning()
{
	// ch:获取当前设备是否已在运行 | en:Get device running status
	bool isRunning = m_currentDeviceHandle->isRunning();
	printf("Device is %s\n", isRunning ? "running" : "not running");
}

void menuItem_IsDebugging()
{
	// ch:获取当前设备是否已在调试 | en:Get device debugging status
	bool isDebugging = m_currentDeviceHandle->isDebugging();
	printf("Device is %s\n", isDebugging ? "debugging" : "not debugging");
}

void menuItem_IsConnected()
{
	// ch:获取当前设备心跳是否连接 | en:Get device connection status
	bool isConnected = m_currentDeviceHandle->isConnected();
	printf("Device is %s\n", isConnected ? "connected" : "disconnected");
}

void menuItem_SetLasersightEnable()
{
    // ch:设置激光瞄准器开关 | en:Enable or disable laser sight
    bool status = WaitForBoolInput();
    long nRet = m_currentDeviceHandle->setLasersightEnable(status);
    if (nRet != ID_OK)
    {
        printf("Set laser sight [%s] failed, error code: %u: %s\n",
            status ? "enable" : "disable", nRet, GetErrorCodeStr(nRet));
    }
    else
    {
        printf("Set laser sight [%s] success!\n", status ? "enable" : "disable");
    }
}

void menuItem_CaptureImage()
{
    // ch:采集一张图片并保存到本地（覆盖旧文件） | en:Capture an image and save to local (overwrite old file)
    IDImage image;
    long nRet = m_currentDeviceHandle->captureImage(&image);
    if (ID_OK != nRet)
    {
        printf("Capture image failed, return error code: %u: %s\n", nRet, GetErrorCodeStr(nRet));
    }
    else
    {
        printf("Capture image success!\n");
        const std::string fileName = "id.bmp";
#ifdef WIN32
        std::string filePath = "./"; // ch:Windows下保存到当前目录 | en:Save to current directory on Windows
#else
        std::string filePath = "/tmp/"; // ch:非Windows下保存到/tmp | en:Save to /tmp on non-Windows
#endif
        filePath += fileName;

        // ch:如果已存在旧图片，则先删除 | en:Delete old image file if exists
        std::ifstream file(filePath.c_str());
        if (file.good())
        {
            file.close();
            if (std::remove(filePath.c_str()) != 0)
            {
                std::cerr << "Failed to delete old image file." << std::endl;
            }
        }

        // ch:保存新图片 | en:Save new image
        bool bStatus = image.SaveImage(filePath.c_str());
        if (bStatus)
        {
            printf("Image saved successfully to fallback location: %s\n", filePath.c_str());
        }
        else
        {
            printf("Fallback save also failed: %s\n", filePath.c_str());
        }
    }
}

void menuItem_GetDeviceInfo()
{
	// ch:获取设备信息 | en:Get device info
	IDDeviceInfo deviceInfo = m_currentDeviceHandle->getDeviceInfo();
	printf("Device info retrieved successfully!\n");
	printf("==================== 设备信息 ====================\n");
	printf("【网络适配器信息】\n");
	printf("  适配器IP:           %s\n", deviceInfo.networkIP.c_str());
	printf("  适配器子网掩码:     %s\n", deviceInfo.networkMask.c_str());
	printf("  适配器网关:         %s\n", deviceInfo.networkGateway.c_str());
	printf("  适配器友好名称:     %s\n", deviceInfo.networkAdapterFriendName.c_str());
	printf("  适配器Mac地址:      %s\n", deviceInfo.networkMac.c_str());
	printf("【相机网络信息】\n");
	printf("  相机IP:             %s\n", deviceInfo.cameraIP.c_str());
	printf("  相机子网掩码:       %s\n", deviceInfo.cameraNetMask.c_str());
	printf("  相机网关:           %s\n", deviceInfo.cameraGateWay.c_str());
	printf("  相机Mac地址:        %s\n", deviceInfo.cameraMac.c_str());
	printf("【相机基本信息】\n");
	printf("  相机SN码:           %s\n", deviceInfo.cameraSN.c_str());
	printf("  相机型号:           %s\n", deviceInfo.cameraModel.c_str());
	printf("  相机制造商:         %s\n", deviceInfo.cameraManufucturer.c_str());
	printf("  相机别名:           %s\n", deviceInfo.cameraAlias.c_str());
	printf("  相机类型:           %s\n", deviceInfo.cameraType.c_str());
	printf("  设备完整型号:       %s\n", deviceInfo.deviceFullType.c_str());
	printf("  相机芯片类型:       %s\n", deviceInfo.cameraChipType.c_str());
	printf("【版本信息】\n");
	printf("  软件版本:           %s\n", deviceInfo.cameraSoftwareVersion.c_str());
	printf("  固件版本:           %s\n", deviceInfo.cameraFirmwareVersion.c_str());
	printf("【图像参数】\n");
	printf("  图像宽度:           %u 像素\n", deviceInfo.cameraImageWidth);
	printf("  图像高度:           %u 像素\n", deviceInfo.cameraImageHeight);
	printf("  分辨率:             %u x %u\n", deviceInfo.cameraImageWidth, deviceInfo.cameraImageHeight);
	printf("【设备特性】\n");
	printf("  实时设备:           %s\n", deviceInfo.isRTDevice ? "是" : "否");
	printf("  全局曝光:           %s\n", deviceInfo.globalExposure ? "支持" : "不支持");
	printf("  自动对焦:           %s\n", deviceInfo.autoFocus ? "支持" : "不支持");
	printf("  忙碌状态:           %s\n", deviceInfo.busyState ? "忙碌" : "空闲");
	printf("【硬件接口】\n");
	printf("  光源通道数:         %u\n", deviceInfo.lightChannelNum);
	printf("  DI引脚数:           %u\n", deviceInfo.diNum);
	printf("  DO引脚数:           %u\n", deviceInfo.doNum);
	printf("【连接接口】\n");
	printf("  蓝牙接口:           %s\n", deviceInfo.blueToothInterface ? "支持" : "不支持");
	printf("  串口接口:           %s\n", deviceInfo.serialPortInterface ? "支持" : "不支持");
	printf("  USB接口:            %s\n", deviceInfo.usbInterface ? "支持" : "不支持");
	printf("  WIFI接口:           %s\n", deviceInfo.wirelessInterface ? "支持" : "不支持");
	printf("  以太网接口:         %s\n", deviceInfo.ethernetInterface ? "支持" : "不支持");
	printf("================================================\n");
}

void menuItem_GetHardwareParams()
{
	// ch:获取设备硬件信息 | en:Get hardware parameters
	IDDeviceHarewareParams hardwareParams = m_currentDeviceHandle->getHardWareParams();
	printf("Hardware parameters retrieved successfully!\n");
	printf("==================== 硬件参数 ====================\n");
	printf("图像尺寸:\n");
	printf("  宽度: %d 像素\n", hardwareParams.imageWidth);
	printf("  高度: %d 像素\n", hardwareParams.imageHight);
	printf("曝光步长:\n");
	printf("  最大值: %.2f\n", hardwareParams.exposureStep.maxValue);
	printf("  最小值: %.2f\n", hardwareParams.exposureStep.minValue);
	printf("  当前值: %.2f\n", hardwareParams.exposureStep.value);
	printf("  类型: %d\n", hardwareParams.exposureStep.type);
	printf("曝光:\n");
	printf("  最大值: %.2f\n", hardwareParams.exposure.maxValue);
	printf("  最小值: %.2f\n", hardwareParams.exposure.minValue);
	printf("  当前值: %.2f\n", hardwareParams.exposure.value);
	printf("  类型: %d\n", hardwareParams.exposure.type);
	printf("伽马:\n");
	printf("  最大值: %.2f\n", hardwareParams.gamma.maxValue);
	printf("  最小值: %.2f\n", hardwareParams.gamma.minValue);
	printf("  当前值: %.2f\n", hardwareParams.gamma.value);
	printf("  类型: %d\n", hardwareParams.gamma.type);
	printf("增益:\n");
	printf("  最大值: %.2f\n", hardwareParams.gain.maxValue);
	printf("  最小值: %.2f\n", hardwareParams.gain.minValue);
	printf("  当前值: %.2f\n", hardwareParams.gain.value);
	printf("  类型: %d\n", hardwareParams.gain.type);
	printf("照明间隔:\n");
	printf("  最大值: %.2f\n", hardwareParams.illuminanatInerval.maxValue);
	printf("  最小值: %.2f\n", hardwareParams.illuminanatInerval.minValue);
	printf("  当前值: %.2f\n", hardwareParams.illuminanatInerval.value);
	printf("  类型: %d\n", hardwareParams.illuminanatInerval.type);
	printf("照明亮度列表:\n");
	if (hardwareParams.illuminanatbrightness.empty()) {
		printf("  暂无亮度值\n");
	}
	else {
		int index = 0;
		for (const auto& brightness : hardwareParams.illuminanatbrightness) {
			printf("  亮度[%d]:\n", index++);
			printf("    最大值: %.2f\n", brightness.maxValue);
			printf("    最小值: %.2f\n", brightness.minValue);
			printf("    当前值: %.2f\n", brightness.value);
			printf("    类型: %d\n", brightness.type);
		}
	}
	printf("聚焦位置:\n");
	printf("  最大值: %.2f\n", hardwareParams.focusingLocation.maxValue);
	printf("  最小值: %.2f\n", hardwareParams.focusingLocation.minValue);
	printf("  当前值: %.2f\n", hardwareParams.focusingLocation.value);
	printf("  类型: %d\n", hardwareParams.focusingLocation.type);
	printf("DI数量:\n");
	printf("  最大值: %.2f\n", hardwareParams.DICount.maxValue);
	printf("  最小值: %.2f\n", hardwareParams.DICount.minValue);
	printf("  当前值: %.2f\n", hardwareParams.DICount.value);
	printf("  类型: %d\n", hardwareParams.DICount.type);
	printf("DO数量:\n");
	printf("  最大值: %.2f\n", hardwareParams.DOCount.maxValue);
	printf("  最小值: %.2f\n", hardwareParams.DOCount.minValue);
	printf("  当前值: %.2f\n", hardwareParams.DOCount.value);
	printf("  类型: %d\n", hardwareParams.DOCount.type);
	printf("瞄准设备状态:\n");
	printf("  最大值: %.2f\n", hardwareParams.isOpenSightingDevice.maxValue);
	printf("  最小值: %.2f\n", hardwareParams.isOpenSightingDevice.minValue);
	printf("  当前值: %.2f (%s)\n", hardwareParams.isOpenSightingDevice.value,
		hardwareParams.isOpenSightingDevice.value > 0 ? "已开启" : "已关闭");
	printf("  类型: %d\n", hardwareParams.isOpenSightingDevice.type);
	printf("========================================\n");
}


void menuItem_GetCurrentHardwareParams()
{
	// ch:获取当前设备硬件信息 | en:Get current hardware parameters
	IDDeviceHarewareParams hardwareParams;
	long nRet = m_currentDeviceHandle->getCurrentHardWareParams(hardwareParams);
	if (ID_OK != nRet)
	{
		printf("Get current hardware params failed, return error code: %u: %s\n", nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("Get current hardware params success!\n");
		printf("==================== 硬件参数 ====================\n");
		printf("图像尺寸:\n");
		printf("  宽度: %d 像素\n", hardwareParams.imageWidth);
		printf("  高度: %d 像素\n", hardwareParams.imageHight);
		printf("曝光步长:\n");
		printf("  最大值: %.2f\n", hardwareParams.exposureStep.maxValue);
		printf("  最小值: %.2f\n", hardwareParams.exposureStep.minValue);
		printf("  当前值: %.2f\n", hardwareParams.exposureStep.value);
		printf("  类型: %d\n", hardwareParams.exposureStep.type);
		printf("曝光:\n");
		printf("  最大值: %.2f\n", hardwareParams.exposure.maxValue);
		printf("  最小值: %.2f\n", hardwareParams.exposure.minValue);
		printf("  当前值: %.2f\n", hardwareParams.exposure.value);
		printf("  类型: %d\n", hardwareParams.exposure.type);
		printf("伽马:\n");
		printf("  最大值: %.2f\n", hardwareParams.gamma.maxValue);
		printf("  最小值: %.2f\n", hardwareParams.gamma.minValue);
		printf("  当前值: %.2f\n", hardwareParams.gamma.value);
		printf("  类型: %d\n", hardwareParams.gamma.type);
		printf("增益:\n");
		printf("  最大值: %.2f\n", hardwareParams.gain.maxValue);
		printf("  最小值: %.2f\n", hardwareParams.gain.minValue);
		printf("  当前值: %.2f\n", hardwareParams.gain.value);
		printf("  类型: %d\n", hardwareParams.gain.type);
		printf("照明间隔:\n");
		printf("  最大值: %.2f\n", hardwareParams.illuminanatInerval.maxValue);
		printf("  最小值: %.2f\n", hardwareParams.illuminanatInerval.minValue);
		printf("  当前值: %.2f\n", hardwareParams.illuminanatInerval.value);
		printf("  类型: %d\n", hardwareParams.illuminanatInerval.type);
		printf("照明亮度列表:\n");
		if (hardwareParams.illuminanatbrightness.empty()) {
			printf("  暂无亮度值\n");
		}
		else {
			int index = 0;
			for (const auto& brightness : hardwareParams.illuminanatbrightness) {
				printf("  亮度[%d]:\n", index++);
				printf("    最大值: %.2f\n", brightness.maxValue);
				printf("    最小值: %.2f\n", brightness.minValue);
				printf("    当前值: %.2f\n", brightness.value);
				printf("    类型: %d\n", brightness.type);
			}
		}
		printf("聚焦位置:\n");
		printf("  最大值: %.2f\n", hardwareParams.focusingLocation.maxValue);
		printf("  最小值: %.2f\n", hardwareParams.focusingLocation.minValue);
		printf("  当前值: %.2f\n", hardwareParams.focusingLocation.value);
		printf("  类型: %d\n", hardwareParams.focusingLocation.type);
		printf("DI数量:\n");
		printf("  最大值: %.2f\n", hardwareParams.DICount.maxValue);
		printf("  最小值: %.2f\n", hardwareParams.DICount.minValue);
		printf("  当前值: %.2f\n", hardwareParams.DICount.value);
		printf("  类型: %d\n", hardwareParams.DICount.type);
		printf("DO数量:\n");
		printf("  最大值: %.2f\n", hardwareParams.DOCount.maxValue);
		printf("  最小值: %.2f\n", hardwareParams.DOCount.minValue);
		printf("  当前值: %.2f\n", hardwareParams.DOCount.value);
		printf("  类型: %d\n", hardwareParams.DOCount.type);
		printf("瞄准设备状态:\n");
		printf("  最大值: %.2f\n", hardwareParams.isOpenSightingDevice.maxValue);
		printf("  最小值: %.2f\n", hardwareParams.isOpenSightingDevice.minValue);
		printf("  当前值: %.2f (%s)\n", hardwareParams.isOpenSightingDevice.value,
			hardwareParams.isOpenSightingDevice.value > 0 ? "已开启" : "已关闭");
		printf("  类型: %d\n", hardwareParams.isOpenSightingDevice.type);
		printf("========================================\n");
	}
}

void menuItem_GetSolutionList()
{
	// ch:获取方案列表 | en:Get solution list
	list<string> solutions;
	long nRet = m_currentDeviceHandle->getSolutionList(solutions);
	if (ID_OK != nRet)
	{
		printf("Get solution list failed, return error code: %u: %s\n", nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("Get solution list success! Found %zu solutions\n", solutions.size());
		for (const auto& solution : solutions)
		{
			printf("Solution: %s\n", solution.c_str());
		}
	}
}

void menuItem_SetRunningSolution()
{
	// ch:获取当前运行方案 | en:Get running solution
	string solutionName;
	long nRet = m_currentDeviceHandle->getRunningSolution(solutionName);
	if (ID_OK != nRet)
	{
		printf("Get running solution failed, return error code: %u: %s\n", nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("Get running solution success! Current solution: %s\n", solutionName.c_str());
	}

	// ch:设置当前运行方案 | en:Set running solution
	nRet = m_currentDeviceHandle->setRunningSolution(solutionName);
	if (ID_OK != nRet)
	{
		printf("Set running solution failed, return error code: %u: %s\n", nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("Set running solution success!\n");
	}
}

void menuItem_GetRunningSolution()
{
	// ch:获取当前运行方案 | en:Get running solution
	string solutionName;
	long nRet = m_currentDeviceHandle->getRunningSolution(solutionName);
	if (ID_OK != nRet)
	{
		printf("Get running solution failed, return error code: %u: %s\n", nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("Get running solution success! Current solution: %s\n", solutionName.c_str());
	}
}

void menuItem_UploadSolution()
{
	// ch:获取当前运行方案 | en:Get running solution
	string solutionName;
	long nRet = m_currentDeviceHandle->getRunningSolution(solutionName);
	if (ID_OK != nRet)
	{
		printf("Get running solution failed, return error code: %u: %s\n", nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("Get running solution success! Current solution: %s\n", solutionName.c_str());
	}

	// ch:下载方案 | en:Download solution
	string solutionData;
	nRet = m_currentDeviceHandle->downLoadSolution(solutionData, solutionName);
	if (ID_OK != nRet)
	{
		printf("Download solution failed, return error code: %u: %s\n", nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("Download solution success! Data size: %zu\n", solutionData.size());
	}

	// ch:上传方案 | en:Upload solution
	nRet = m_currentDeviceHandle->uploadSolution(solutionData, solutionName);
	if (ID_OK != nRet)
	{
		printf("Upload solution failed, return error code: %u: %s\n", nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("Upload solution success!\n");
	}
}

void menuItem_DownloadSolution()
{
	// ch:获取当前运行方案 | en:Get running solution
	string solutionName;
	long nRet = m_currentDeviceHandle->getRunningSolution(solutionName);
	if (ID_OK != nRet)
	{
		printf("Get running solution failed, return error code: %u: %s\n", nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("Get running solution success! Current solution: %s\n", solutionName.c_str());
	}

	// ch:下载方案 | en:Download solution
	string solutionData;
	nRet = m_currentDeviceHandle->downLoadSolution(solutionData, solutionName);
	if (ID_OK != nRet)
	{
		printf("Download solution failed, return error code: %u: %s\n", nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("Download solution success! Data size: %zu，Data info:%s \n", solutionData.size(), solutionData.c_str());
	}
}

void menuItem_DeleteSolution()
{
	// ch:删除方案 | en:Delete solution
	string solutionName = "Initial.xml";
	long nRet = m_currentDeviceHandle->deleteSolution(solutionName);
	if (ID_OK != nRet)
	{
		printf("Delete solution failed, return error code: %u: %s\n", nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("Delete solution success!\n");
	}
}

void menuItem_GetROIInfo()
{
	// ch:获取ROI信息 | en:Get ROI info
	list<IDROIInfo> roiInfos;
	long nRet = m_currentDeviceHandle->getROIInfo(roiInfos);
	if (ID_OK != nRet)
	{
		printf("Get ROI info failed, return error code: %u: %s\n", nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("Get ROI info success! Found %zu ROIs\n", roiInfos.size());
		std::list<IDROIInfo>::iterator roiIt = roiInfos.begin();
		while (roiIt != roiInfos.end())
		{
			cout << "Index:" << roiIt->roiIndex << ",topLeftPoints:" << roiIt->topLeftPoint.x << "," << roiIt->topLeftPoint.y
				<< ",bottomRigthPoints:" << roiIt->bottomRightPoint.x << "," << roiIt->bottomRightPoint.y << ",codeNum:" << roiIt->codeNum
				<< ",timeout:" << roiIt->timeout << endl;
			++roiIt;
		}
	}
}

void menuItem_AddROI()
{
	IDROIInfo curRoi;
	string pointLocation;

	curRoi.codeType = ID_CODETYPE_CODE39;

	cout << "请输入要添加的ROI左上角x坐标：" << endl;
	curRoi.topLeftPoint.x =  WaitForDoubleNumInput();
	cout << "请输入要添加的ROI左上角y坐标：" << endl;
	curRoi.topLeftPoint.y = WaitForDoubleNumInput();
	cout << "请输入要添加的ROI右下角x坐标：" << endl;
	curRoi.bottomRightPoint.x = WaitForDoubleNumInput();
	cout << "请输入要添加的ROI右下角y坐标：" << endl;
	curRoi.bottomRightPoint.y = WaitForDoubleNumInput();

	// ch:添加ROI | en:Add ROI
	long nRet = m_currentDeviceHandle->addROI(curRoi);
	if (ID_OK != nRet)
	{
		printf("Add ROI failed, return error code: %u: %s\n", nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("Add ROI success!\n");
	}
}

void menuItem_DeleteROI()
{
	cout << "请输入要删除的ROI编号：" << endl;
	int inputIndex = WaitForNumInput(true, 0, 9999);
	// ch:删除ROI | en:Delete ROI
	long nRet = m_currentDeviceHandle->deleteROI(inputIndex);
	if (ID_OK != nRet)
	{
		printf("Delete ROI failed, return error code: %u: %s\n", nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("Delete ROI success!\n");
	}
}

void menuItem_ModifyROI()
{
	// ch:修改ROI大小 | en:Modify ROI
	cout << "请输入要修改的ROI编号：" << endl;
	int roiIndex;
	roiIndex = WaitForNumInput(true, 0, 9999);
	IDPoint topLeftPoint, bottomRightPoint;
	cout << "请输入新的左上角x坐标：" << endl;
	topLeftPoint.x = WaitForDoubleNumInput();
	cout << "请输入新的左上角y坐标：" << endl;
	topLeftPoint.y = WaitForDoubleNumInput();
	cout << "请输入新的右下角x坐标：" << endl;
	bottomRightPoint.x = WaitForDoubleNumInput();
	cout << "请输入新的右下角y坐标：" << endl;
	bottomRightPoint.y = WaitForDoubleNumInput();
	long nRet = m_currentDeviceHandle->modifyROI(roiIndex, topLeftPoint, bottomRightPoint);
	if (ID_OK != nRet)
	{
		printf("Modify ROI failed, return error code: %u: %s\n", nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("Modify ROI success!\n");
	}
}

void menuItem_ClearROI()
{
	// ch:清除所有ROI | en:Clear all ROI
	long nRet = m_currentDeviceHandle->clearROI();
	if (ID_OK != nRet)
	{
		printf("Clear ROI failed, return error code: %u: %s\n", nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("Clear ROI success!\n");
	}
}

void menuItem_SetROICodeNum()
{
	int roiIndex = 0;
	int codeNum = 0;
	
	cout << "请输入要设置的 ROI 编号：" << endl;
	roiIndex = WaitForNumInput(true, 0, 9999);
	
	cout << "请输入要设置的 ROI 码数目：" << endl;
	codeNum = WaitForNumInput(true, 1, 9999);

	// ch:设置指定ROI的码数目 | en:Set ROI code number
	long nRet = m_currentDeviceHandle->setROICodeNum(roiIndex, codeNum);
	if (ID_OK != nRet)
	{
		printf("Set ROI code number failed, return error code: %u: %s\n", nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("Set ROI code number success!\n");
	}
}

void menuItem_GetAlgorithmROIInfo()
{
	// ch:获取算法ROI信息 | en:Get algorithm ROI info
	list<IDAlgorithmROI> roiInfos;
	long nRet = m_currentDeviceHandle->getAlgorithmROIInfo(roiInfos);
	if (ID_OK != nRet)
	{
		printf("Get algorithm ROI info failed, return error code: %u: %s\n", nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("Get algorithm ROI info success! Found %zu algorithm ROIs\n", roiInfos.size());
		std::list<IDAlgorithmROI>::iterator roiIt = roiInfos.begin();
		while (roiIt != roiInfos.end())
		{
			cout << "Index:" << roiIt->roiIndex << ",topLeftPoints:" << roiIt->topLeftPoint.x << "," << roiIt->topLeftPoint.y
				<< ",bottomRigthPoints:" << roiIt->bottomRightPoint.x << "," << roiIt->bottomRightPoint.y
				<< endl;
			++roiIt;
		}
	}
}

void menuItem_AddAlgorithmROI()
{
	// ch:添加算法ROI | en:Add algorithm ROI
	cout << "请输入要添加的ROI左上角x坐标：" << endl;
	IDAlgorithmROI roiInfo;
	string pointLocation;
	roiInfo.topLeftPoint.x = WaitForDoubleNumInput();

	cout << "请输入要添加的ROI左上角y坐标：" << endl;
	roiInfo.topLeftPoint.y = WaitForDoubleNumInput();

	cout << "请输入要添加的ROI右下角x坐标：" << endl;
	roiInfo.bottomRightPoint.x = WaitForDoubleNumInput();

	cout << "请输入要添加的ROI右下角y坐标：" << endl;
	roiInfo.bottomRightPoint.y = WaitForDoubleNumInput();

	// 设置算法ROI信息
	long nRet = m_currentDeviceHandle->addAlgorithmROI(roiInfo);
	if (ID_OK != nRet)
	{
		printf("Add algorithm ROI failed, return error code: %u: %s\n", nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("Add algorithm ROI success!\n");
	}
}

void menuItem_ClearAlgorithmROI()
{
	// ch:清除所有算法ROI | en:Clear all algorithm ROI
	long nRet = m_currentDeviceHandle->clearAlgorithmROI();
	if (ID_OK != nRet)
	{
		printf("Clear algorithm ROI failed, return error code: %u: %s\n", nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("Clear algorithm ROI success!\n");
	}
}

void menuItem_DeleteAlgorithmROI()
{
	// ch:删除算法ROI | en:Delete algorithm ROI
	cout << "请输入要删除的ROI编号：" << endl;
	int roiIndex = WaitForNumInput(true, 0, 9999);
	long nRet = m_currentDeviceHandle->deleteAlgorithmROI(roiIndex);
	if (ID_OK != nRet)
	{
		printf("Delete algorithm ROI failed, return error code: %u: %s\n", nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("Delete algorithm ROI success!\n");
	}
}

void menuItem_ModifyAlgorithmROI()
{
	// ch:修改算法ROI | en:Modify algorithm ROI
	cout << "请输入要修改的算法ROI编号：" << endl;
	int roiIndex;
	roiIndex = WaitForNumInput(true, 0, 9999);
	IDPoint topLeftPoint, bottomRightPoint;
	cout << "请输入新的左上角x坐标：" << endl;
	topLeftPoint.x = WaitForDoubleNumInput();
	cout << "请输入新的左上角y坐标：" << endl;
	topLeftPoint.y = WaitForDoubleNumInput();
	cout << "请输入新的右下角x坐标：" << endl;
	bottomRightPoint.x = WaitForDoubleNumInput();
	cout << "请输入新的右下角y坐标：" << endl;
	bottomRightPoint.y = WaitForDoubleNumInput();
	long nRet = m_currentDeviceHandle->modifyAlgorithmROI(roiIndex, topLeftPoint, bottomRightPoint);
	if (ID_OK != nRet)
	{
		printf("Modify algorithm ROI failed, return error code: %u: %s\n", nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("Modify algorithm ROI success!\n");
	}
}

void menuItem_SetAutoExposureEnabled()
{
    // ch:设置自动曝光开关 | en:Enable or disable auto exposure
    bool enabled = WaitForBoolInput();
    long nRet = m_currentDeviceHandle->setAutoExposureEnabled(enabled);
    if (ID_OK != nRet)
    {
        printf("Set auto exposure [%s] failed, error code: %u: %s\n",
            enabled ? "enabled" : "disabled", nRet, GetErrorCodeStr(nRet));
    }
    else
    {
        printf("Set auto exposure [%s] success!\n", enabled ? "enabled" : "disabled");
    }
}

void menuItem_SetExposure()
{
	// ch:设置曝光 | en:Set exposure
	int paramIndex = 0;
	std::cout << "请输入设置曝光值: ";
	double exposure = WaitForDoubleNumInput();
	long nRet = m_currentDeviceHandle->setExposure(paramIndex, exposure);
	if (ID_OK != nRet)
	{
		printf("Set exposure:%2f failed, return error code: %u: %s\n", exposure, nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("Set exposure:%2f success!\n", exposure);
	}
}

void menuItem_GetExposure()
{
	// ch:获取当前曝光 | en:Get current exposure
	double exposure;
	long nRet = m_currentDeviceHandle->getExposure(&exposure);
	if (ID_OK != nRet)
	{
		printf("Get exposure failed, return error code: %u: %s\n", nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("Get exposure success! Current exposure: %.2f\n", exposure);
	}
}

void menuItem_SetAutoGainEnabled()
{
    // ch:设置自动增益开关 | en:Enable or disable auto gain
    bool enabled = WaitForBoolInput();
    long nRet = m_currentDeviceHandle->setAutoGainEnabled(enabled);
    if (ID_OK != nRet)
    {
        printf("Set auto gain [%s] failed, error code: %u: %s\n",
            enabled ? "enabled" : "disabled", nRet, GetErrorCodeStr(nRet));
    }
    else
    {
        printf("Set auto gain [%s] success!\n", enabled ? "enabled" : "disabled");
    }
}

void menuItem_SetGain()
{
	// ch:设置增益 | en:Set gain
	int paramIndex = 0;
	int maxValue = m_currentDeviceHandle->getHardWareParams().gain.maxValue;
	std::cout << "请输入设置Gain值: ";
	int gain = WaitForNumInput(true, 0, maxValue);
	long nRet = m_currentDeviceHandle->setGain(paramIndex, gain);
	if (ID_OK != nRet)
	{
		printf("Set gain failed, return error code: %u: %s\n", nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("Set gain success!\n");
	}
}

void menuItem_GetGain()
{
	// ch:获取当前增益 | en:Get current gain
	int gain;
	long nRet = m_currentDeviceHandle->getGain(&gain);
	if (ID_OK != nRet)
	{
		printf("Get gain failed, return error code: %u: %s\n", nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("Get gain success! Current gain: %d\n", gain);
	}
}

void menuItem_AutoFocus()
{
	// ch:自动对焦 | en:Auto focus
	int paramIndex = 0;
	int focusLocation;
	long nRet = m_currentDeviceHandle->autoFocus(paramIndex, &focusLocation);
	if (ID_OK != nRet)
	{
		printf("Auto focus failed, return error code: %u: %s\n", nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("Auto focus success! Focus location: %d\n", focusLocation);
	}
}

void menuItem_GetFocusLocation()
{
	// ch:获取焦距位置 | en:Get focus location
	int focusLocation;
	long nRet = m_currentDeviceHandle->getFocusLocation(&focusLocation);
	if (ID_OK != nRet)
	{
		printf("Get focus location failed, return error code: %u: %s\n", nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("Get focus location success! Focus location: %d\n", focusLocation);
	}
}

void menuItem_SetFocusLocation()
{
	// ch:设置焦距位置 | en:Set focus location
	int paramIndex = 0;
	std::cout << "请输入设置焦距: ";
	int maxValue = m_currentDeviceHandle->getHardWareParams().focusingLocation.maxValue;
	int focusLocation = WaitForNumInput(true, 0, maxValue);
	long nRet = m_currentDeviceHandle->setFocusLocation(paramIndex, focusLocation);
	if (ID_OK != nRet)
	{
		printf("Set focus location failed, return error code: %u: %s\n", nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("Set focus location success!\n");
	}
}

void menuItem_DownloadCurrentSolution()
{
	// ch:下载当前方案 | en:Download current solution
	long nRet = m_currentDeviceHandle->downLoadCurrentSolution();
	if (ID_OK != nRet)
	{
		printf("Download current solution failed, return error code: %u: %s\n", nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("Download current solution success!\n");
	}
}

void menuItem_ReleaseDevice()
{
	menuItem_CloseDevice();
	menuItem_Stop();
	menuItem_UnRegisterCallBack();

	// ch:释放设备 | en:Release device
	if (m_currentDeviceHandle != nullptr)
	{
		m_currentDeviceHandle->release();
		m_currentDeviceHandle = nullptr;
		printf("Release device success!\n");
	}
	else
	{
		printf("Device handle is null!\n");
	}
}

void menuItem_RegisterCallBack()
{
    // ch:注册回调函数 | en:Register callback
    long nRet = m_currentDeviceHandle->registCallBackClass(&m_IDDataCallBack);
    if (ID_OK != nRet)
    {
        printf("register callback failed, return error code: %u: %s\n", nRet, GetErrorCodeStr(nRet));
    }
    else
    {
        printf("register callback success!\n");
    }
}

void menuItem_UnRegisterCallBack()
{
    // ch:注销回调函数 | en:Unregister callback
    long nRet = m_currentDeviceHandle->registCallBackClass(nullptr);
    if (ID_OK != nRet)
    {
        printf("unregister callback failed, return error code: %u: %s\n", nRet, GetErrorCodeStr(nRet));
    }
    else
    {
		printf("unregister callback success!\n");
    }
}

void menuItem_setIP()
{
    menuItem_CloseDevice();
    menuItem_Stop();
    menuItem_UnRegisterCallBack();

    cout << "请输入新的IP:" << endl;
    string newIP;
    newIP = WaitForStringInput();
	// ch:获取当前设备信息 | en:Get current device info
    IDDeviceInfo curDeviceInfo = m_currentDeviceHandle->getDeviceInfo();
    // ch:设置设备IP地址 | en:Set device IP address
    long nRet = IDVIEWER::IDVIEWER_SetIP(curDeviceInfo, newIP, curDeviceInfo.cameraNetMask, curDeviceInfo.cameraGateWay, true);
    if (ID_OK != nRet)
    {
        printf("set IP failed, return error code: %u: %s\n", nRet, GetErrorCodeStr(nRet));
    }
    else
    {
        printf("set IP success!\n");
    }
}

void menuItem_getSolutionImageParams()
{
	// ch:获取当前方案图像设置参数 | en:Get current solution image page parameters
	IDSolutionImage solutionImage;
	long nRet = m_currentDeviceHandle->getSolutionImageParams(solutionImage);
	if (nRet != ID_OK)
	{
		printf("Get solution image parameters failed, error code: %u: %s\n", nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("Get solution image parameters success!\n");
		cout << "获取图像模块参数"  << ",参数组数量:" << solutionImage.solutionImageParams.size() << endl;
		for (IDSolutionImageParams curImageParas : solutionImage.solutionImageParams)
		{
			cout << "当前参数组:" << curImageParas.paramIndex << ",曝光:" << curImageParas.exposure << ",焦距:" << curImageParas.focusLocation << endl;
			for (const IDSolutionImageIlluminant& illuminant : curImageParas.illuminants)
			{
				cout << "光源通道 - 通道号: " << illuminant.channel << ", 使能: " << (illuminant.enable ? "启用" : "禁用") << ", 亮度: " << illuminant.brightness << endl;
			}
		}
	}
}

void menuItem_appendLastImageParam()
{
	// ch:新增一个图像参数组 | en:Append a new image parameter group
	long nRet = m_currentDeviceHandle->appendLastImageParam();
	if (nRet != ID_OK)
	{
		printf("Append image param group failed, error code: %u: %s\n", nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("Append image param group success!\n");
	}
}


void menuItem_deleteImageParamAtIndex()
{
	cout << "请输入要删除的参数组索引: ";
	int index = WaitForNumInput(true, 0, 9999);
	// ch:删除指定的图像参数组 | en:Delete image param group at given index
	long nRet = m_currentDeviceHandle->deleteImageParamAtIndex(index);
	if (nRet != ID_OK)
	{
		printf("Delete image param group at index [%d] failed, error code: %u: %s\n", index, nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("Delete image param group at index [%d] success!\n", index);
	}
}


void menuItem_setImageParamEnabled()
{
	int index = 0;
	bool enabled = WaitForBoolInput();

	// ch:设置图像参数组是否启用 | en:Enable or disable the image param group
	long nRet = m_currentDeviceHandle->setImageParamEnabled(index, enabled);
	if (nRet != ID_OK)
	{
		printf("Set enable [%s] for image param group at index [%d] failed, error code: %u: %s\n",
			enabled ? "true" : "false", index, nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("Set enable [%s] for image param group at index [%d] success!\n",
			enabled ? "true" : "false", index);
	}
}

void menuItem_setDIParam()
{
	unsigned int pin;
	printf("Enter DI pin number: ");
	pin = WaitForNumInput(true, 0, 9999);

	IDDIParams param;
	param.inputSource = IDDiInputSource::INPUT_SOURCE_TRIGGER;
	// ch:设置DI参数 | en:Set DI parameters
	long nRet = m_currentDeviceHandle->setDIParam(pin, param);
	if (nRet != ID_OK)
	{
		printf("Set DI param for pin %u failed, error code: %u: %s\n", pin, nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("Set DI param for pin %u success!\n", pin);
	}
}


void menuItem_addDIParam()
{
	IDDIParams param;
	param.inputSource = IDDiInputSource::INPUT_SOURCE_DISABLE;
	// ch:添加DI参数 | en:Add DI parameter
	long nRet = m_currentDeviceHandle->addDIParam(param);
	if (nRet != ID_OK)
	{
		printf("Add DI param failed, error code: %u: %s\n", nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("Add DI param success!\n");
	}
}


void menuItem_setDOParam()
{
	unsigned int pin;
	printf("Enter DO pin number: ");
	pin = WaitForNumInput(true, 0, 9999);

	IDDOParams param;
	param.doModel = 1;
	param.durationTime = 500;
	param.doSource = IDDoEventSource::EVENT_SOURCE_OFF;
	// ch:设置DO参数 | en:Set DO parameters
	long nRet = m_currentDeviceHandle->setDOParam(pin, param);
	if (nRet != ID_OK)
	{
		printf("Set DO param for pin %u failed, error code: %u: %s\n", pin, nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("Set DO param for pin %u success!\n", pin);
	}
}


void menuItem_addDOParam()
{
	IDDOParams param;
	param.status = 1;
	param.doModel = 0;
	param.durationTime = 1000;
	param.doSource = IDDoEventSource::EVENT_SOURCE_ACQUISITION_START;
	param.condition = "condition";
	// ch:添加DO参数 | en:Add DO parameter
	long nRet = m_currentDeviceHandle->addDOParam(param);
	if (nRet != ID_OK)
	{
		printf("Add DO param failed, error code: %u: %s\n", nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("Add DO param success!\n");
	}
}


void menuItem_getIOConfigAllParams()
{
	std::list<IDDIParams> inputList;
	std::list<IDDOParams> outputList;

	// ch:获取所有IO参数 | en:Get all IO configuration parameters
	long nRet = m_currentDeviceHandle->getIOConfigAllParams(inputList, outputList);
	if (nRet != ID_OK)
	{
		printf("Get all IO config parameters failed, error code: %u: %s\n", nRet, GetErrorCodeStr(nRet));
		return;
	}

	printf("Input DI Params:\n");
	int i = 0;
	for (const auto& di : inputList)
	{
		std::cout << "DI 引脚: " << di.pin << ", 输入源: " << di.inputSource << std::endl;
	}

	printf("Output DO Params:\n");
	i = 0;
	for (const auto& dout : outputList)
	{
		std::cout << "DO 引脚: " << dout.pin << ", 状态: " << dout.status
			<< ", 模型: " << dout.doModel << ", 持续时间: " << dout.durationTime << " 秒"
			<< ", 源: " << dout.doSource << ", 条件: " << dout.condition << std::endl;
	}
}

void menuItem_addEnvironmentVariable()
{
	std::string name;
	std::cout << "请输入要添加环境变量名称：";
	name = WaitForStringInput();

	std::cout << "请选择变量类型:" << std::endl;
	std::cout << "1. 数值 (NUM)" << std::endl;
	std::cout << "2. 字符串 (STRING)" << std::endl;
	std::cout << "3. 布尔 (BOOL)" << std::endl;
	std::cout << "4. 坐标 (POINT)" << std::endl;
	std::cout << "请输入类型编号: ";

	int typeInput;
	typeInput = WaitForNumInput(true, 1, 4);

	IDGeneralParam param;
	switch (typeInput)
	{
	case 1:
	{
		std::cout << "请输入数值: ";
		double intVal;
		intVal = WaitForDoubleNumInput();
		param.setData(intVal, true);
		param.setType(GP_NUM);
		break;
	}
	case 2: 
	{

		std::cout << "请输入字符串值: ";
		std::string strVal;
		strVal = WaitForStringInput();
		param.setData(strVal, true);
		param.setType(GP_STRING);

		break;
	}
	case 3: 
	{
		std::cout << "请输入布尔值 (y 表示 true, n 表示 false) ";
		bool boolInt;
		boolInt = WaitForBoolInput();
		param.setData(boolInt != 0, true);
		param.setType(GP_BOOL);

		break;
	}
	case 4:  
	{
		std::cout << "请输入坐标值，格式：x y（空格分隔）: ";
		double x, y;
		x = WaitForDoubleNumInput();
		y = WaitForDoubleNumInput();
		VarPoint pt{ x, y };
		param.setData(pt, true);
		param.setType(GP_POINT);
		break;
	}
	default:
		std::cout << "无效的类型编号，取消添加。" << std::endl;
		return;
	}

	// ch:添加环境变量 | en:Add environment variable
	long nRet = m_currentDeviceHandle->addEnvironmentVariable(name, param);
	if (nRet != ID_OK)
	{
		printf("Add environment variable failed, error code: %u: %s\n", nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("Add environment variable [%s] success!\n", name.c_str());
	}



}

void menuItem_deleteEnvironmentVariable()
{
	std::string varName;
	printf("Enter environment variable name to delete: ");
	varName = WaitForStringInput();

	// ch:删除环境变量 | en:Delete environment variable
	long nRet = m_currentDeviceHandle->deleteEnvironmentVariable(varName);
	if (nRet != ID_OK)
	{
		printf("Delete environment variable failed, error code: %u: %s\n", nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("Delete environment variable [%s] success!\n", varName.c_str());
	}
}

void menuItem_getEnvironmentVariables()
{
	std::map<std::string, IDGeneralParam> envMap;
	// ch:获取所有环境变量 | en:Get all environment variables
	long nRet = m_currentDeviceHandle->getEnvironmentVariables(envMap);
	if (nRet != ID_OK)
	{
		printf("Get environment variables failed, error code: %u: %s\n", nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("Environment Variables size:%d\n", envMap.size());
		for (auto it = envMap.begin(); it != envMap.end(); ++it)
		{
			const std::string &key = it->first;
			IDGeneralParam &param = it->second;

			std::cout << "变量名: " << key << "，类型: ";
			switch (param.getType())
			{
			case GP_NUM:
				std::cout << "NUM，值=" << param.toNumber();
				break;
			case GP_STRING:
				std::cout << "STRING，值=\"" << param.toString() << "\"";
				break;
			case GP_BOOL:
				std::cout << "BOOL，值=" << (param.toBool() ? "true" : "false");
				break;
			case GP_POINT:
			{
				VarPoint pt = param.toPoint();
				std::cout << "POINT，值=(" << pt.xPoint << ", " << pt.yPoint << ")";
				break;
			}
			default:
				std::cout << "UNKNOWN";
				break;
			}
			std::cout << std::endl;
		}
	}
}

void menuItem_getEnvironmentVariableNames()
{
	std::list<std::string> varNames;
	// ch:获取环境变量名称列表 | en:Get environment variable names
	long nRet = m_currentDeviceHandle->getEnvironmentVariableNames(varNames);
	if (nRet != ID_OK)
	{
		printf("Get environment variable names failed, error code: %u: %s\n", nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("Environment Variable Names size:%d\n", varNames.size());
		for (const auto &name : varNames)
		{
			printf("%s\n", name.c_str());
		}
	}
}

void menuItem_getEnvironmentVariable()
{
	std::string varName;
	printf("Enter environment variable name to get value: ");
	varName = WaitForStringInput();

	IDGeneralParam varValue;
	// ch:获取指定环境变量 | en:Get specified environment variable
	long nRet = m_currentDeviceHandle->getEnvironmentVariable(varName, varValue);
	if (nRet != ID_OK)
	{
		printf("Get environment variable [%s] failed, error code: %u: %s\n", varName.c_str(), nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		std::cout << "变量名: " << varName << "，类型: ";
		switch (varValue.getType())
		{
		case GP_NUM:
			std::cout << "NUM，值=" << varValue.toNumber();
			break;
		case GP_STRING:
			std::cout << "STRING，值=\"" << varValue.toString() << "\"";
			break;
		case GP_BOOL:
			std::cout << "BOOL，值=" << (varValue.toBool() ? "true" : "false");
			break;
		case GP_POINT:
		{
			VarPoint pt = varValue.toPoint();
			std::cout << "POINT，值=(" << pt.xPoint << ", " << pt.yPoint << ")";
			break;
		}
		default:
			std::cout << "UNKNOWN";
			break;
		}
		std::cout << std::endl;
	}
}

void menuItem_openMC()
{
	int mode = 0, format = 0, port = 0, startAddr = 0, resultSize = 0, timeout = 0;
	std::string ip;
	bool resultSwap = false;

	printf("Enter MC brand model (0~6): ");
	mode = WaitForNumInput(true, 0, 6);
	printf("Enter MC format (0=BIN, 1=ASCII): ");
	format = WaitForNumInput(true, 0, 1);
	printf("Enter IP: ");
	ip = WaitForStringInput();
	printf("Enter port: ");
	port = WaitForNumInput(true, 0, 65535);
	printf("Enter start address: ");
	startAddr = WaitForNumInput(true, 0, 65535);
	printf("Enable result swap? ");
	resultSwap = WaitForBoolInput();
	printf("Enter result size: ");
	resultSize = WaitForNumInput(true, 0, 65535);
	printf("Enter timeout: ");
	timeout = WaitForNumInput(true, 0, 65535);

	// ch:打开MC连接 | en:Open MC connection
	long nRet = m_currentDeviceHandle->openMC((IDMcBrandModel)mode, (IDMcDataFormat)format, ip, port, startAddr, resultSwap, resultSize, timeout);
	if (nRet != ID_OK)
	{
		printf("Open MC failed, error code: %u: %s\n", nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("Open MC success!\n");
	}
}

void menuItem_closeMC()
{
	// ch:关闭MC连接 | en:Close MC connection
	long nRet = m_currentDeviceHandle->closeMC();
	if (nRet != ID_OK)
	{
		printf("Close MC failed, error code: %u: %s\n", nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("Close MC success!\n");
	}
}

void menuItem_getMcInfo()
{
	IDMcBrandModel mode;
	IDMcDataFormat format;
	std::string ip;
	int port = 0, startAddr = 0, resultSize = 0, timeout = 0;
	bool resultSwap = false;

	// ch:获取MC信息 | en:Get MC information
	long nRet = m_currentDeviceHandle->getMcInfo(&mode, &format, ip, &port, &startAddr, &resultSwap, &resultSize, &timeout);
	if (nRet != ID_OK)
	{
		printf("Get MC info failed, error code: %u: %s\n", nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("MC Info:\n");
		printf("Mode: %d\nFormat: %d\nIP: %s\nPort: %d\nStart Address: %d\nResult Swap: %d\nResult Size: %d\nTimeout: %d\n",
			(int)mode, (int)format, ip.c_str(), port, startAddr, resultSwap, resultSize, timeout);
	}
}

 void menuItem_setParamValue()
 {
 	unsigned int tcpServerPort = 1234;
 	IDGeneralParam portParam(tcpServerPort);
 	// ch:设置方案参数值 | en:Set solution parameter value
 	long nRet = m_currentDeviceHandle->setParamValue(ID_PARAM_TCPSEVER_TRIGGER_PORT, portParam);
 	if (nRet != ID_OK)
 	{
 		printf("SetParamValue failed, code: %ld, msg: %s\n", nRet, GetErrorCodeStr(nRet));
 	}
 	else
 	{
 		printf("SetParamValue success!\n");
 	}
 }

void menuItem_setParamValue_V2()
{
	std::cout << "Set solution parameter value\n";

	int paramEnum = 0;
	std::cout << "Enter paramName (IDGeneralParamsName enum int value): ";
	paramEnum = WaitForNumInput(true, 0, 9999);

	IDGeneralParamsName paramName = static_cast<IDGeneralParamsName>(paramEnum);

	IDGeneralParam paramValue;
	// ch:获取方案参数值 | en:Get solution parameter value
	long nRet = m_currentDeviceHandle->getParamValue(paramName, paramValue);
	if (nRet != ID_OK)
	{
		printf("GetParamValue failed, code: %ld, msg: %s\n", nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		switch (paramValue.getType())
		{
		case GP_BOOL:
		{
			std::cout << "请输入布尔值 (y 表示 true, n 表示 false) ";
			bool boolInt;
			boolInt = WaitForBoolInput();
			IDGeneralParam paramBool(boolInt);
			// ch:设置方案参数值 | en:Set solution parameter value
			nRet = m_currentDeviceHandle->setParamValue(paramName, paramBool);
			if (nRet != ID_OK)
			{
				printf("SetParamValue failed, code: %ld, msg: %s\n", nRet, GetErrorCodeStr(nRet));
			}
			else
			{
				printf("SetParamValue success!\n");
			}
		}
		break;
		case GP_UINT:
		{
			std::cout << "请输入数值: ";
			unsigned int intVal;
			intVal = WaitForDoubleNumInput();
			IDGeneralParam paramNum(intVal);
			// ch:设置方案参数值 | en:Set solution parameter value
			nRet = m_currentDeviceHandle->setParamValue(paramName, paramNum);
			if (nRet != ID_OK)
			{
				printf("SetParamValue failed, code: %ld, msg: %s\n", nRet, GetErrorCodeStr(nRet));
			}
			else
			{
				printf("SetParamValue success!\n");
			}
		}
		break;
		case GP_STRING:
		{
			std::cout << "请输入字符串值: ";
			std::string strVal;
			strVal = WaitForStringInput();
			IDGeneralParam param(strVal);
			// ch:设置方案参数值 | en:Set solution parameter value
			nRet = m_currentDeviceHandle->setParamValue(paramName, param);
			if (nRet != ID_OK)
			{
				printf("SetParamValue failed, code: %ld, msg: %s\n", nRet, GetErrorCodeStr(nRet));
			}
			else
			{
				printf("SetParamValue success!\n");
			}
		}
		break;
		case GP_FLAGS:
		{
			std::cout << "请输入标志值: ";
			VarFlags flagsVal;
			int nVal = WaitForNumInput(true, 0, 9999);
			flagsVal.set(nVal);
			IDGeneralParam paramFlags(flagsVal);
			// ch:设置方案参数值 | en:Set solution parameter value
			nRet = m_currentDeviceHandle->setParamValue(paramName, paramFlags);
			if (nRet != ID_OK)
			{
				printf("SetParamValue failed, code: %ld, msg: %s\n", nRet, GetErrorCodeStr(nRet));
			}
			else
			{
				printf("SetParamValue success!\n");
			}
		}
		break;
		default:
			printf("SetParamValue failed, type not supported\n");
			break;
		}
	}
}

void menuItem_getParamValue()
{
	std::cout << "Get solution parameter value\n";

	int paramEnum = 0;
	std::cout << "Enter paramName (IDGeneralParamsName enum int value): ";
	paramEnum = WaitForNumInput(true, 0, 9999);

	IDGeneralParamsName paramName = static_cast<IDGeneralParamsName>(paramEnum);

	IDGeneralParam paramValue;
	// ch:获取方案参数值 | en:Get solution parameter value
	long nRet = m_currentDeviceHandle->getParamValue(paramName, paramValue);
	if (nRet != ID_OK)
	{
		printf("GetParamValue failed, code: %ld, msg: %s\n", nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("GetParamValue success:\n");
		switch (paramValue.getType())
		{
		case GP_BOOL:
			printf("paramValue %d:\n", paramValue.toBool());
			break;
		case GP_UINT:
			printf("paramValue %d:\n", paramValue.toUInt());
			break;
		case GP_STRING:
			printf("paramValue %s:\n", paramValue.toString().c_str());
			break;
		case GP_FLAGS:
			printf("paramValue %d:\n", paramValue.toFlags().get());
			break;
		default:
			break;
		}
	}
}

void menuItem_setConfigValue()
{
	int paramIndex;
	std::cout << "请输入要设置的参数编号（如 0 表示 ID_CONFIG_DEVICE_NAME）：";
	paramIndex = WaitForNumInput(true, 0, 9999);

	std::string value;
	std::cout << "请输入参数值：";
	value = WaitForStringInput();
	IDGeneralParam param(value);
	// ch:设置配置参数值 | en:Set configuration parameter value
	long nRet = m_currentDeviceHandle->setConfigValue((IDConfigParamsName)paramIndex, param);
	if (nRet != ID_OK)
	{
		printf("SetConfigValue failed, code: %ld, msg: %s\n", nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("SetConfigValue success!\n");
	}
}

void menuItem_getConfigValue()
{
	int paramIndex;
	std::cout << "请输入要获取的参数编号（如 0 表示 ID_CONFIG_DEVICE_NAME）：";
	paramIndex = WaitForNumInput(true, 0, 9999);

	IDGeneralParam param;
	// ch:获取配置参数值 | en:Get configuration parameter value
	long nRet = m_currentDeviceHandle->getConfigValue((IDConfigParamsName)paramIndex, param);
	if (nRet != ID_OK)
	{
		printf("GetConfigValue failed, code: %ld, msg: %s\n", nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("GetConfigValue success, param:%s\n", param.toString().c_str());
	}

}

void menuItem_getTriggerAllParams()
{
	IDTriggerParams triggerParams;
	IDHardwareTrigger hardwareTrigger;
	IDTcpServerTrigger tcpServerTrigger;
	IDTcpClientTrigger tcpClientTrigger;
	IDSerialPortTrigger serialPortTrigger;
	IDUDPTrigger udpTrigger;

	// ch:获取所有触发参数 | en:Get all trigger parameters
	long nRet = m_currentDeviceHandle->getTriggerAllParams(triggerParams, hardwareTrigger, tcpServerTrigger, tcpClientTrigger, serialPortTrigger, udpTrigger);
	if (nRet != ID_OK)
	{
		printf("GetTriggerAllParams failed, error code: %ld: %s\n", nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("GetTriggerAllParams success!\n");
		if (triggerParams.triggerStatus)
		{
			cout << "触发模式开启" << endl;
		}
		else
		{
			cout << "触发模式关闭" << endl;
		}

		switch (triggerParams.triggerModel)
		{
		case ID_TRIGGER_HOLD_MODEL_SINGLE_FRAME:
			cout << "触发模式：单帧触发" << endl;
			break;
		case ID_TRIGGER_HOLD_MODEL_HOLD:
			cout << "触发模式：触发保持" << endl;
			break;
		case ID_TRIGGER_HOLD_MODEL_READ_SUCCESS:
			cout << "触发模式：读取成功输出" << endl;
			break;
		case ID_TRIGGER_HOLD_MODEL_MULTI_FRAME:
			cout << "触发模式：多帧触发" << endl;
			break;
		default:
			break;
		}
	}
}

void menuItem_getDataconfigAllParams()
{
	IDFilterInfo filterInfo;
	IDFilterRules filterRules;
	IDDataConfig dataConfig;

	// ch:获取数据配置参数 | en:Get data configuration parameters	
	long nRet = m_currentDeviceHandle->getDataconfigAllParams(filterInfo, filterRules, dataConfig);
	if (nRet != ID_OK)
	{
		printf("GetDataconfigAllParams failed, error code: %ld: %s\n", nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("GetDataconfigAllParams success!\n");
		cout << "预防重复读取状态：" << filterInfo.preventDuplicatEnable << ",时间：" << filterInfo.preventDuplicate << endl;
		cout << "历史过滤状态：" << filterInfo.historyTimesEnable << ",帧数：" << filterInfo.historyTimes << endl;
		cout << "无读补齐状态：" << dataConfig.noreadStatus << ",无读补齐字符：" << dataConfig.noreadString << endl;
	}
}

void menuItem_getCommunicationAllParams_v1()
{
	IDTcpServerCommunication tcpServerInfo;
	IDTcpClientCommunication tcpClientInfo;
	IDSerialPortCommunication serialPortInfo;
	IDKeyboardConfig keyboardInfo;
	IDEipConfig eipConfig;
	IDModbusConfig modbusConfig;
	IDProfinetConfig profinetConfig;
	IDFtpConfig ftpConfig;
	IDWebpageConfig webpageConfig;
	IDFinsConfig finsConfig;
	IDHttpConfig httpConfig;
	IDNetworkingConfig networkingConfig;

	// ch:获取所有通信参数 (v1) | en:Get all communication parameters (v1)
	long nRet = m_currentDeviceHandle->getCommunicationAllParams(
		tcpServerInfo, tcpClientInfo, serialPortInfo, keyboardInfo,
		eipConfig, modbusConfig, profinetConfig, ftpConfig,
		webpageConfig, finsConfig, httpConfig, networkingConfig);

	if (nRet != ID_OK)
	{
		printf("GetCommunicationAllParams (v1) failed, error code: %ld: %s\n", nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("GetCommunicationAllParams (v1) success!\n");
		cout << "TCP服务器输出状态：" << tcpServerInfo.status << ",端口：" << tcpServerInfo.port << endl;
		cout << "网页端输出状态：" << webpageConfig.status << ",端口：" << webpageConfig.port << ",是否显示结果:"
			<< webpageConfig.resultDispaly << ",是否显示图像：" << webpageConfig.imageDisplay << endl;
	}
}

void menuItem_getCommunicationAllParams_v2()
{
	IDTcpServerCommunication tcpServerInfo;
	IDTcpClientCommunication tcpClientInfo;
	IDSerialPortCommunication serialPortInfo;
	IDKeyboardConfig keyboardInfo;
	IDEipConfig eipConfig;
	IDModbusConfig modbusConfig;
	IDProfinetConfig profinetConfig;
	IDFtpConfig ftpConfig;
	IDWebpageConfig webpageConfig;
	IDFinsConfig finsConfig;
	IDHttpConfig httpConfig;
	IDNetworkingConfig networkingConfig;
	IDMcConfig mcConfig;
	IDUdpConfig udpConfig;

	// ch:获取所有通信参数 (v2) | en:Get all communication parameters (v2)
	long nRet = m_currentDeviceHandle->getCommunicationAllParams(
		tcpServerInfo, tcpClientInfo, serialPortInfo, keyboardInfo,
		eipConfig, modbusConfig, profinetConfig, ftpConfig,
		webpageConfig, finsConfig, httpConfig, networkingConfig,
		mcConfig, udpConfig);

	if (nRet != ID_OK)
	{
		printf("GetCommunicationAllParams (v2) failed, error code: %ld: %s\n", nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("GetCommunicationAllParams (v2) success!\n");
		cout << "TCP服务器输出状态：" << tcpServerInfo.status << ",端口：" << tcpServerInfo.port << endl;
		cout << "网页端输出状态：" << webpageConfig.status << ",端口：" << webpageConfig.port << ",是否显示结果:"
			<< webpageConfig.resultDispaly << ",是否显示图像：" << webpageConfig.imageDisplay << endl;
	}
}

void menuItem_setFilterRules()
{
	IDFilterRules filterRules;
	filterRules.maxvalue = 999;
	// ch:设置过滤规则 | en:Set filter rules
	long nRet = m_currentDeviceHandle->setFilterRules(filterRules);
	if (nRet != ID_OK)
	{
		printf("SetFilterRules failed, error code: %ld: %s\n", nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("SetFilterRules success!\n");
	}
}

void menuItem_removeFilterRules()
{
	// ch:移除过滤规则 | en:Remove filter rules
	long nRet = m_currentDeviceHandle->removeFilterRules();
	if (nRet != ID_OK)
	{
		printf("RemoveFilterRules failed, error code: %ld: %s\n", nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("RemoveFilterRules success!\n");
	}
}

void menuItem_setGain()
{
	// ch: 设置第0组参数的增益为10 | en: Set gain=10 for param group 0
	int paramIndex = 0;
	int gain = 10;

	printf("Enter gain value: ");
	gain = WaitForNumInput(true, 0, 9999);

	long nRet = m_currentDeviceHandle->setGain(paramIndex, gain);
	if (nRet != ID_OK)
	{
		printf("Set gain failed, paramIndex=%d, gain=%d, error=%u: %s\n", paramIndex, gain, nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("Set gain success, paramIndex=%d, gain=%d\n", paramIndex, gain);
	}
}

void menuItem_getGainCount()
{
	// ch: 获取增益列表个数 | en: Get gain count
	int count = 0;
	long nRet = m_currentDeviceHandle->getGainCount(&count);
	if (nRet != ID_OK)
	{
		printf("Get gain count failed, error=%u: %s\n", nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("Gain count: %d\n", count);
	}
}

void menuItem_getGain_noParam()
{
	// ch: 获取当前增益 (无参数) | en: Get current gain (no param)
	int gain = 0;
	long nRet = m_currentDeviceHandle->getGain(&gain);
	if (nRet != ID_OK)
	{
		printf("Get gain failed, error=%u: %s\n", nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("Current gain: %d\n", gain);
	}
}

void menuItem_getGain_paramIndex()
{
	// ch: 获取第0组参数的增益(double) | en: Get gain(double) of param group 0
	int paramIndex = 0;
	double gain = 0;
	long nRet = m_currentDeviceHandle->getGain(paramIndex, &gain);
	if (nRet != ID_OK)
	{
		printf("Get gain (double) failed, paramIndex=%d, error=%u: %s\n", paramIndex, nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("Gain (double) for paramIndex %d: %f\n", paramIndex, gain);
	}
}

void menuItem_getGainValueByIndex()
{
	// ch: 获取增益列表中索引0的增益值 | en: Get gain value at index 0 from gain list
	int index = 0;
	double gain = 0;
	long nRet = m_currentDeviceHandle->getGainValueByIndex(index, &gain);
	if (nRet != ID_OK)
	{
		printf("Get gain value by index failed, index=%d, error=%u: %s\n", index, nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("Gain value at index %d: %f\n", index, gain);
	}
}

void menuItem_setGamma()
{
	// ch: 设置第0组参数的伽马为1.2 | en: Set gamma=1.2 for param group 0
	int paramIndex = 0;
	std::cout << "请输入设置Gamma: ";
	double gamma = WaitForDoubleNumInput();
	long nRet = m_currentDeviceHandle->setGamma(paramIndex, gamma);
	if (nRet != ID_OK)
	{
		printf("Set gamma failed, paramIndex=%d, gamma=%f, error=%u: %s\n", paramIndex, gamma, nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("Set gamma success, paramIndex=%d, gamma=%f\n", paramIndex, gamma);
	}
}

void menuItem_getGamma()
{
	// ch: 获取当前伽马值 | en: Get current gamma
	double gamma = 0;
	long nRet = m_currentDeviceHandle->getGamma(&gamma);
	if (nRet != ID_OK)
	{
		printf("Get gamma failed, error=%u: %s\n", nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("Current gamma: %f\n", gamma);
	}
}

void menuItem_setIlluminate()
{
	// ch: 设置第0组参数，通道0，亮度50 | en: Set illuminate for param group 0, channel 0, value 50
	int paramIndex = 0;
	int channel = 0;
	std::cout << "请输入设置光源亮度: ";
	int value = WaitForNumInput(true, 0, 255);
	long nRet = m_currentDeviceHandle->setIlluminate(paramIndex, channel, value);
	if (nRet != ID_OK)
	{
		printf("Set illuminate failed, paramIndex=%d, channel=%d, value=%d, error=%u: %s\n", paramIndex, channel, value, nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("Set illuminate success, paramIndex=%d, channel=%d, value=%d\n", paramIndex, channel, value);
	}
}

void menuItem_getIlluminate()
{
	// ch: 获取通道0亮度 | en: Get illuminate value for channel 0
	int value = 0;
	std::cout << "请输入需要获取的光源通道: ";
	int channel = WaitForNumInput(true, 0, 255);
	long nRet = m_currentDeviceHandle->getIlluminate(channel, &value);
	if (nRet != ID_OK)
	{
		printf("Get illuminate failed, channel=%d, error=%u: %s\n", channel, nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("Illuminate value for channel %d: %d\n", channel, value);
	}
}

void menuItem_setIlluminateEnable()
{
	// ch: 设置第0组参数，通道0使能=true | en: Enable illuminate for param group 0, channel 0
	int paramIndex = 0;
	std::cout << "请输入需要设置的光源通道: ";
	int channel = WaitForNumInput(true, 0, 255);
	bool enable = WaitForBoolInput();
	long nRet = m_currentDeviceHandle->setIlluminateEnable(paramIndex, channel, enable);
	if (nRet != ID_OK)
	{
		printf("Set illuminate enable failed, paramIndex=%d, channel=%d, enable=%d, error=%u: %s\n",
			paramIndex, channel, enable, nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("Set illuminate enable success, paramIndex=%d, channel=%d, enable=%d\n", paramIndex, channel, enable);
	}
}

void menuItem_addImageROI()
{
	// ch:添加图像ROI | en:Add image ROI
	IDImageROI ImageROI;
	cout << "请输入图像ROI左上角x坐标：" << endl;
	ImageROI.topLeftPoint.x = WaitForDoubleNumInput();
	cout << "请输入图像ROI左上角y坐标：" << endl;
	ImageROI.topLeftPoint.y = WaitForDoubleNumInput();
	cout << "请输入图像ROI右下角x坐标：" << endl;
	ImageROI.bottomRightPoint.x = WaitForDoubleNumInput();
	cout << "请输入图像ROI右下角y坐标：" << endl;
	ImageROI.bottomRightPoint.y = WaitForDoubleNumInput();
	long nRet = m_currentDeviceHandle->addImageROI(ImageROI);
	if (nRet != ID_OK)
		printf("AddImageROI failed, error code: %u: %s\n", nRet, GetErrorCodeStr(nRet));
	else
		printf("AddImageROI success!\n");
}

void menuItem_deleteImageROI()
{
	// ch:删除图像ROI | en:Delete image ROI
	cout << "请输入要删除的图像ROI编号：" << endl;
	int roiIndex;
	roiIndex = WaitForNumInput(true, 0, 9999);
	long nRet = m_currentDeviceHandle->deleteImageROI(roiIndex);
	if (nRet != ID_OK)
		printf("DeleteImageROI[%d] failed, error code: %u: %s\n", roiIndex, nRet, GetErrorCodeStr(nRet));
	else
		printf("DeleteImageROI[%d] success!\n", roiIndex);
}

void menuItem_modifyImageROI()
{
	// ch:修改图像ROI | en:Modify image ROI
	cout << "请输入要修改的图像ROI编号：" << endl;
	int roiIndex;
	roiIndex = WaitForNumInput(true, 0, 9999);
	IDPoint topLeftPoint, bottomRightPoint;
	cout << "请输入新的左上角x坐标：" << endl;
	topLeftPoint.x = WaitForDoubleNumInput();
	cout << "请输入新的左上角y坐标：" << endl;
	topLeftPoint.y = WaitForDoubleNumInput();
	cout << "请输入新的右下角x坐标：" << endl;
	bottomRightPoint.x = WaitForDoubleNumInput();
	cout << "请输入新的右下角y坐标：" << endl;
	bottomRightPoint.y = WaitForDoubleNumInput();
	long nRet = m_currentDeviceHandle->modifyImageROI(roiIndex, topLeftPoint, bottomRightPoint);
	if (nRet != ID_OK)
		printf("ModifyImageROI[%d] failed, error code: %u: %s\n", roiIndex, nRet, GetErrorCodeStr(nRet));
	else
		printf("ModifyImageROI[%d] success!\n", roiIndex);
}

void menuItem_getImageROIs()
{
	// ch:获取图像ROI列表 | en:Get image ROIs
	std::list<IDImageROI> rois;
	long nRet = m_currentDeviceHandle->getImageROIs(rois);
	if (nRet != ID_OK)
	{
		printf("GetImageROIs failed, error code: %u: %s\n", nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("Image ROIs:\n");
		for (const auto& roiInfo : rois)
		{
			cout << "ROI Name:" << roiInfo.name << ", ROI编号：" << roiInfo.roiIndex
				<< ", 左上角 (" << roiInfo.topLeftPoint.x << ", " << roiInfo.topLeftPoint.y << ")"
				<< ", 右下角 (" << roiInfo.bottomRightPoint.x << ", " << roiInfo.bottomRightPoint.y << ")"
				<< endl;
		}
	}
}

void menuItem_clearImageROI()
{
	// ch:清除所有图像ROI | en:Clear all image ROIs
	long nRet = m_currentDeviceHandle->clearImageROI();
	if (nRet != ID_OK)
		printf("ClearImageROI failed, error code: %u: %s\n", nRet, GetErrorCodeStr(nRet));
	else
		printf("ClearImageROI success!\n");
}

void menuItem_addCodeType()
{
	cout << "请输入要添加的码制类型 (1:QRCODE, 2:DATAMATRIX, 3:CODE128, 4:CODE39):" << endl;
	int codeTypeNum;
	codeTypeNum = WaitForNumInput(true, 1, 4);
	IDCodeType codeType;
	switch (codeTypeNum)
	{
	case 1:
		codeType = ID_CODETYPE_QRCODE;
		break;
	case 2:
		codeType = ID_CODETYPE_DATAMATRIX;
		break;
	case 3:
		codeType = ID_CODETYPE_CODE128;
		break;
	case 4:
		codeType = ID_CODETYPE_CODE39;
		break;
	default:
		cout << "无效的码制类型" << endl;
		return;
	}

	// ch:添加码制 | en:Add code type
	long nRet = m_currentDeviceHandle->addCodeType(codeType);
	if (nRet != ID_OK)
		printf("AddCodeType failed, error code: %u: %s\n", nRet, GetErrorCodeStr(nRet));
	else
		printf("AddCodeType success!\n");
}

void menuItem_deleteCodeType()
{
	cout << "请输入要删除的码制类型(1:QRCODE, 2:DATAMATRIX, 3:CODE128, 4:CODE39):：" << endl;
	int codeTypeNum;
	codeTypeNum = WaitForNumInput(true, 1, 4);
	IDCodeType codeType;
	switch (codeTypeNum)
	{
	case 1:
		codeType = ID_CODETYPE_QRCODE;
		break;
	case 2:
		codeType = ID_CODETYPE_DATAMATRIX;
		break;
	case 3:
		codeType = ID_CODETYPE_CODE128;
		break;
	case 4:
		codeType = ID_CODETYPE_CODE39;
		break;
	default:
		cout << "无效的码制类型" << endl;
		return;
	}

	// ch:删除码制 | en:Delete code type
	long nRet = m_currentDeviceHandle->deleteCodeType(codeType);
	if (nRet != ID_OK)
		printf("DeleteCodeType failed, error code: %u: %s\n", nRet, GetErrorCodeStr(nRet));
	else
		printf("DeleteCodeType success!\n");
}

void menuItem_clearCodeType()
{
	// ch:清除所有码制 | en:Clear all code types
	long nRet = m_currentDeviceHandle->clearCodeType();
	if (nRet != ID_OK)
		printf("ClearCodeType failed, error code: %u: %s\n", nRet, GetErrorCodeStr(nRet));
	else
		printf("ClearCodeType success!\n");
}

void menuItem_getCodeTypes()
{
	// ch:获取码制列表 | en:Get code types
	std::set<IDCodeType> types;
	long nRet = m_currentDeviceHandle->getCodeTypes(types);
	if (nRet != ID_OK)
	{
		printf("GetCodeTypes failed, error code: %u: %s\n", nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("Code Types:\n");
		int index = 0;
		for (const auto& codeType : types)
		{
			cout << "码制索引: " << ++index << " 码制类型：" << codeTypeToString(codeType) << endl;
		}
	}
}

void menuItem_getCodeCategoryParams()
{
	// ch:获取条码算法参数 | en:Get code category parameters
	std::map<IDCodeCategory, IDCodeParam> params;
	long nRet = m_currentDeviceHandle->getCodeCategoryParams(params);
	if (nRet != ID_OK)
	{
		printf("GetCodeCategoryParams failed, error code: %u: %s\n", nRet, GetErrorCodeStr(nRet));
	}
	else
	{
		printf("Code Category Params:\n");
		for (auto& entry : params)
		{
			IDCodeCategory codeType = entry.first;
			IDCodeParam& param = entry.second;

			cout << "码制类型：" << codeCategoryToString(codeType) << endl;

			switch (codeType)
			{
			case ID_CATEGORY_QR_CODE:
			{
				ID_QRCODE_PARAM qrParams = param.getQRCodeParam();
				cout << "QR码参数：" << endl;
				cout << "极性：" << qrParams.polarity << endl;
				cout << "降采样倍率：" << qrParams.sampleRate << endl;
				cout << "条码个数：" << qrParams.codeNum << endl;
				break;
			}
			case ID_CATEGORY_MICROQR_CODE:
			{
				ID_MICROQR_PARAM mqrParams = param.getMicroQRParam();
				cout << "MICROQR QR码参数：" << endl;
				cout << "极性：" << mqrParams.polarity << endl;
				cout << "条码个数：" << mqrParams.codeNum << endl;
				break;
			}
			case ID_CATEGORY_DATAMATRIX_CODE:
			{
				ID_DMCODE_PARAM dmParams = param.getDMCodeParam();
				cout << "DM码参数：" << endl;
				cout << "极性：" << dmParams.polarity << endl;
				cout << "最小对比度：" << dmParams.minContrast << endl;
				cout << "条码个数：" << dmParams.codeNum << endl;
				break;
			}
			case ID_CATEGORY_STACKED_BARCODE:
			{
				ID_PDF417CODE_PARAM pdf417Params = param.getStackedCodeParam();
				cout << "堆叠码参数：" << endl;
				cout << "列数：" << pdf417Params.pdfCols << endl;
				cout << "行数：" << pdf417Params.pdfRows << endl;
				cout << "条码个数：" << pdf417Params.codeNum << endl;
				break;
			}
			case ID_CATEGORY_LINEAR_BARCODE:
			{
				ID_BARCODE_PARAM barCodeParams = param.getBarCodeParam();

				cout << "条码参数：" << endl;
				cout << "极性：" << barCodeParams.polarity << endl;
				cout << "对比度：" << barCodeParams.minContrast << endl;
				cout << "条码个数：" << barCodeParams.codeNum << endl;

				VarFlags flags(barCodeParams.Type);

				if (flags.check(ID_CODETYPE_CODE39)) {
					cout << "解码 CODE39 条码的功能已启用。" << endl;
				}
				else {
					cout << "解码 CODE39 条码的功能已禁用。" << endl;
				}
				if (flags.check(ID_CODETYPE_EAN8)) {
					cout << "解码 CODEEAN8 条码的功能已启用。" << endl;
				}
				else {
					cout << "解码 CODEEAN8 条码的功能已禁用。" << endl;
				}
				if (flags.check(ID_CODETYPE_CODE128)) {
					cout << "解码 CODE128 条码的功能已启用。" << endl;
				}
				else {
					cout << "解码 CODE128 条码的功能已禁用。" << endl;
				}
				break;
			}
			default:
				cout << "无效的码制类别" << endl;
				break;
			}
		}
	}
}

void menuItem_setCodeCategoryParam()
{
	cout << "请选择要设置的码制类型 (1: 一维码, 2: 二维码 (QRCode), 3: 二维码 (MicroQR), 4: 二维码 (DataMatrix), 5: 堆叠码):" << endl;
	int codeTypeNum;
	codeTypeNum = WaitForNumInput(true, 1, 5);

	IDCodeCategory codeType;
	IDCodeParam codeParam;

	switch (codeTypeNum)
	{
	case 1:
	{
		codeType = ID_CATEGORY_LINEAR_BARCODE;
		ID_BARCODE_PARAM barCodeParam;
		VarFlags varFlags(ID_CODETYPE_CODE39 | ID_CODETYPE_CODE128);
		barCodeParam.Type = varFlags.get();
		barCodeParam.polarity = 1;
		barCodeParam.decodeDirection = 2;
		barCodeParam.codeNum = 2;
		barCodeParam.decodeThreshod = 9;
		codeParam.setBarCodeParam(barCodeParam);
		break;
	}
	case 2:
	{
		codeType = ID_CATEGORY_QR_CODE;
		ID_QRCODE_PARAM qrCodeParam;
		qrCodeParam.polarity = 1; // 1表示深色符号浅色背景
		qrCodeParam.sampleRate = 2; // 降采样倍率
		qrCodeParam.enable15415 = true;
		qrCodeParam.enable29158 = true;
		qrCodeParam.codeNum = 2;
		codeParam.setQRCodeParam(qrCodeParam);
		break;
	}
	case 3:
	{
		codeType = ID_CATEGORY_MICROQR_CODE;
		ID_MICROQR_PARAM mqrCodeParam;
		mqrCodeParam.polarity = 1; // 1表示深色符号浅色背景
		mqrCodeParam.enable15415 = true;
		mqrCodeParam.enable29158 = true;
		mqrCodeParam.codeNum = 2;
		codeParam.setMicroQRParam(mqrCodeParam);
		break;
	}
	case 4:
	{
		codeType = ID_CATEGORY_DATAMATRIX_CODE;
		ID_DMCODE_PARAM dmCodeParam;
		dmCodeParam.polarity = 1;
		dmCodeParam.style = -1;
		dmCodeParam.codeNum = 2;
		dmCodeParam.enableSEMIT10 = true;
		dmCodeParam.enable16022 = true;
		codeParam.setDMCodeParam(dmCodeParam);
		break;
	}
	case 5:
	{
		codeType = ID_CATEGORY_STACKED_BARCODE;
		ID_PDF417CODE_PARAM pdf417Param;
		pdf417Param.pdfRows = 4;
		pdf417Param.pdfCols = 10;
		pdf417Param.codeNum = 2;
		codeParam.setStackedCodeParam(pdf417Param);
		break;
	}
	default:
		cout << "无效的码制类别" << endl;
		break;
	}

	// ch:设置条码算法参数 | en:Set code category parameter
	long nRet = m_currentDeviceHandle->setCodeCategoryParam(codeType, codeParam);
	if (nRet != ID_OK)
		printf("SetCodeCategoryParam failed, error code: %u: %s\n", nRet, GetErrorCodeStr(nRet));
	else
		printf("SetCodeCategoryParam success!\n");
}

void menuItem_addOCR()
{
	IDOCRParams param;
	param.ocrEnabled = true;
	cout << "Enter OCR ID: ";
	param.ocrID = WaitForNumInput(true, 0, 9999);
	cout << "Enter OCR height: ";
	param.ocrHeight = WaitForNumInput(true, 0, 9999);
	cout << "Enter OCR width: ";
	param.ocrWidth = WaitForNumInput(true, 0, 9999);
	cout << "Enter OCR name: ";
	param.ocrName = WaitForStringInput();
	cout << "Enter OCR point (format: 960.186,473.113): ";
	param.ocrPoint = WaitForStringInput();

	// ch:添加OCR | en:Add OCR
	long result = m_currentDeviceHandle->addOCR(param);
	cout << "添加OCR返回值：" << result << endl;

	if (result != ID_OK) {
		cout << "添加OCR失败，错误码：" << result << ": " << GetErrorCodeStr(result) << endl;
	}
	else {
		cout << "OCR添加成功！" << endl;
	}
}

void menuItem_deleteOCR()
{
	cout << "请输入要删除的OCR索引ID: ";
	int ocrID = WaitForNumInput(true, 0, 9999);

	// ch:删除OCR | en:Delete OCR
	long result = m_currentDeviceHandle->deleteOCR(ocrID);
	cout << "删除OCR返回值：" << result << endl;

	if (result != ID_OK) {
		cout << "删除OCR失败，错误码：" << result << ": " << GetErrorCodeStr(result) << endl;
	}
	else {
		cout << "OCR删除成功！" << endl;
	}
}

void menuItem_getOCR()
{
	list<IDOCRParams> ocrParams;

	// ch:获取OCR | en:Get OCR
	long result = m_currentDeviceHandle->getOCRParams(ocrParams);
	cout << "获取OCR返回值：" << result << endl;

	if (result != ID_OK) {
		cout << "获取OCR失败，错误码：" << result << ": " << GetErrorCodeStr(result) << endl;
	}
	else {
		cout << "获取OCR配置成功！" << endl;
		for (const auto& param : ocrParams) {
			cout << "OCR ID: " << param.ocrID
				<< ", Name: " << param.ocrName
				<< ", Size: (" << param.ocrWidth << "x" << param.ocrHeight << ")"
				<< ", Position: " << param.ocrPoint
				<< endl;
		}
	}
}

void menuItem_getAlgorithmParams()
{
	// ch:获取算法参数 | en:Get algorithm parameters
	IDAlgorithmParam algorithmParam;
	long result = m_currentDeviceHandle->getAlgorithmParams(algorithmParam);
	cout << "获取算法参数返回值：" << result << endl;

	if (result != ID_OK) {
		cout << "获取算法参数失败，错误码：" << result << ": " << GetErrorCodeStr(result) << endl;
	}
	else {
		cout << "获取算法参数成功！" << endl;
		cout << "解码开始位置：" << algorithmParam.decodingStartedLocation << endl;
		cout << "深度学习降采样倍率：" << algorithmParam.deepLearningSampleRate << endl;
		cout << "总解码超时：" << algorithmParam.totalDecodingTimeout << endl;
		cout << "失败次数限制：" << algorithmParam.failedLimit << endl;
	}
}

void menuItem_setAlgorithmParams()
{
	// ch:设置算法参数 | en:Set algorithm parameters
	IDAlgorithmParam algorithmParam;
	cout << "请输入解码开始位置: ";
	algorithmParam.decodingStartedLocation = WaitForNumInput(true, 0, 3);
	cout << "请输入深度学习降采样倍率: ";
	algorithmParam.deepLearningSampleRate = WaitForNumInput(true, 0, 6);
	cout << "请输入总解码超时: ";
	algorithmParam.totalDecodingTimeout = WaitForNumInput(true, 0, 10000);
	cout << "请输入失败次数限制: ";
	algorithmParam.failedLimit = WaitForNumInput(true, 0, 100);

	long result = m_currentDeviceHandle->setAlgorithmParams(algorithmParam);
	if (result != ID_OK) {
		cout << "设置算法参数失败，错误码：" << result << ": " << GetErrorCodeStr(result) << endl;
	}
	else {
		cout << "设置算法参数成功！" << endl;
	}
}

const char* GetErrorCodeStr(unsigned int code)
{
	switch (code)
	{
	case ID_OK:
		return "Success.";
	case ID_ERROR_ALREADY_INIT:
		return "Already initialized.";
	case ID_ERROR_NOT_INIT:
		return "Not initialized.";
	case ID_ERROR_CREATE_DEVICE_INFO_NOT_EXSIST:
		return "Device info does not exist.";
	case ID_ERROR_SET_IP_DEVICE_ALREADY_CREATED:
		return "Device with IP already created.";
	case ID_ERROR_DEVICE_HAVE_OPENED:
		return "Device already opened.";
	case ID_ERROR_OPEN_DEVICE_CONNECT_PARAMS_ERROR:
		return "Device connection parameter error.";
	case ID_ERROR_OPEN_DEVICE_CONNECT_IS_CREATE:
		return "Device connection already created.";
	case ID_ERROR_OPEN_DEVICE_CONNECT_SOCKET_FAILED:
		return "Device socket creation failed.";
	case ID_ERROR_OPEN_DEVICE_CONNECT_FAILED:
		return "Device connection failed.";
	case ID_ERROR_DEVICE_NOT_OPEN:
		return "Device not open.";
	case ID_ERROR_DEVICE_IS_RUNNING:
		return "Device is in running mode.";
	case ID_ERROR_DEVICE_IS_DEBUGGING:
		return "Device is in debugging mode.";
	case ID_ERROR_DEVICE_QUERY_HARDWARE_INFO_FAILED:
		return "Query hardware info failed.";
	case ID_ERROR_OPEN_DEVICE_CREATE_DATA_RECEIVED_FAILED:
		return "Failed to create data receiving service.";
	case ID_ERROR_OPEN_DEVICE_SOLUTION_MANAGER_CONNECTION_FAILED:
		return "Failed to connect to solution manager.";
	case ID_ERROR_SOLUTION_MANAGER_TIMEOUT:
		return "Solution manager timeout.";
	case ID_ERROR_SOLUTION_MANAGER_CAN_NOT_DELETE_CURRENT_SOLUTION:
		return "Cannot delete current solution.";
	case ID_ERROR_SOLUTION_MANAGER_CURRENT_SOLUTION_NOT_EXISTED:
		return "Current solution does not exist.";
	case ID_ERROR_SET_IP_ADDRESS_INVALID:
		return "Invalid IP address.";
	case ID_ERROR_SET_IP_MASK_INVALID:
		return "Invalid subnet mask.";
	case ID_ERROR_SET_IP_GATEWAY_INVALID:
		return "Invalid gateway address.";
	case ID_ERROR_SET_IP_ADDRESS_GATEWAY_NOT_IN_SAME_SUBNET:
		return "IP and gateway not in same subnet.";
	case ID_ERROR_SET_IP_ADDRESS_ALREADY_EXISTED:
		return "IP address already exists.";
	case ID_ERROR_SOLUTION_MANAGER_SOLUTION_NAME_INVALID:
		return "Invalid solution name (contains special characters).";
	case ID_ERROR_SET_PARAMS_CAN_NOT_WHEN_RUNNING:
		return "Cannot set this parameter while running.";
	case ID_ERROR_SET_PARAMS_ROI_NOT_EXISTED:
		return "ROI to delete does not exist.";
	case ID_ERROR_DEBUG_RESPONSE_TYPE_ERROR:
		return "Debug response type mismatch.";
	case ID_ERROR_DEVICE_TYPE_NO_SUCH_FUNCTION:
		return "Function not supported by this device type.";
	case ID_ERROR_DEBUG_GET_FOCUS_FAILED:
		return "Get focus failed.";
	case ID_ERROR_DEBUG_AUTO_FOCUS_FAILED:
		return "Auto focus failed.";
	case ID_ERROR_SOLUTION_LOAD_CONTENT_ERROR:
		return "Solution content parsing failed.";
	case ID_ERROR_SOLUTION_PARAMS_INDEX_ERROR:
		return "Solution parameter group error.";
	case ID_ERROR_SOLUTION_ILLUMINAN_INDEX_ERROR:
		return "Light channel index error.";
	case ID_ERROR_SOLUTION_ILLUMINAN_BRIGHTNESS_VALUE_ERROR:
		return "Light brightness value error.";
	case ID_ERROR_SOLUTION_DOWNLOAD_ERROR:
		return "Solution download failed.";
	case ID_ERROR_IMAGE_CAPTURE_TIMEOUT:
		return "Image capture timeout.";
	case ID_ERROR_ROI_ADD_LIMIT_REACHED:
		return "ROI addition limit reached.";
	case ID_ERROR_SET_PARAMS_CODETYPE_NOT_EXISTED:
		return "Code type to delete does not exist.";
	case ID_ERROR_DEVICE_NOT_IN_FREE_ACQUISITION_MODE:
		return "Camera not in free acquisition mode.";
	case ID_ERROR_SET_PARAMS_OCR_NOT_EXISTED:
		return "OCR to delete does not exist.";
	case ID_ERROR_CONFIG_LOAD_CONTENT_ERROR:
		return "Configuration content parsing failed.";
	case ID_ERROR_CONFIG_ITEM_NOT_EXISTED:
		return "Configuration item does not exist.";
	case ID_ERROR_CONFIG_ITEM_SET_FAILED:
		return "Failed to set configuration item.";
	case ID_ERROR_CONFIG_ITEM_GET_FAILED:
		return "Failed to get configuration item.";
	case ID_ERROR_DO_ADD_LIMIT_RECHED:
		return "DO channel addition limit reached.";
	case ID_ERROR_TRIGGER_SOURCE_NO_EXISTED:
		return "Trigger source does not exist.";
	case ID_ERROR_PARAM_NO_FOUND:
		return "Parameter not found.";
	case ID_ERROR_PARAM_POSITION_INVALID:
		return "Parameter coordinate invalid.";
	case ID_ERROR_SET_PARAMS_CAN_NOT_WHEN_DEBUGING:
		return "Cannot set this parameter during debugging.";
	case ID_ERROR_DI_ADD_LIMIT_RECHED:
		return "DI channel addition limit reached.";
	case ID_ERROR_CANNOT_DISABLE_LAST_ENABLED_PARAMS_GROUP:
		return "Cannot disable the last enabled parameter group.";
	case ID_ERROR_DEVICE_NOT_DEBUGGING:
		return "Device is not in debugging mode.";
	case ID_ERROR_ENVIRONMENT_VARIABLE_EXISTS:
		return "Environment variable already exists.";
	case ID_ERROR_ENVIRONMENT_VARIABLE_NOT_FOUND:
		return "Environment variable not found.";
	case ID_ERROR_INVALID_PARAM:
		return "Invalid parameter value.";
	default:
		return "Unknown error.";
	}
}

string codeCategoryToString(IDCodeCategory codeType)
{
	switch (codeType)
	{
	case ID_CATEGORY_LINEAR_BARCODE:
		return "LINEAR_BARCODE";
	case ID_CATEGORY_QR_CODE:
		return "QR_CODE";
	case ID_CATEGORY_DATAMATRIX_CODE:
		return "DATAMATRIX";
	case ID_CATEGORY_MICROQR_CODE:
		return "MICROQR_CODE";
	case ID_CATEGORY_STACKED_BARCODE:
		return "STACKED_BARCODE";
	default:
		return "UNKNOW";
	}
}


std::string codeTypeToString(IDCodeType codeType)
{
	switch (codeType)
	{
	case ID_CODETYPE_UNKNOWN:
		return "UNKNOWN";
	case ID_CODETYPE_CODE39:
		return "CODE39";
	case ID_CODETYPE_CODE128:
		return "CODE128";
	case ID_CODETYPE_EAN8:
		return "EAN8";
	case ID_CODETYPE_EAN13:
		return "EAN13";
	case ID_CODETYPE_UPC_A:
		return "UPC_A";
	case ID_CODETYPE_UPC_E:
		return "UPC_E";
	case ID_CODETYPE_CODE93:
		return "CODE93";
	case ID_CODETYPE_ITF:
		return "ITF";
	case ID_CODETYPE_GS1_128:
		return "GS1_128";
	case ID_CODETYPE_GS1_DATABAR_EXPANDED:
		return "GS1 DATABAR EXPANDED";
	case ID_CODETYPE_GS1_DATABAR:
		return "GS1 DATABAR";
	case ID_CODETYPE_GS1_DATABAR_STACKED:
		return "GS1 DATABAR STACKED";
	case ID_CODETYPE_GS1_DATABAR_EXPANDED_STACKED:
		return "GS1 DATABAR EXPANDED STACKED";
	case ID_CODETYPE_GS1_DATABAR_LINITED:
		return "GS1 DATABAR LIMITED";
	case ID_CODETYPE_PHARMACODE:
		return "PHARMACODE";
	case ID_CODETYPE_MSI:
		return "MSI";
	case ID_CODETYPE_PLESSEY:
		return "PLESSEY";
	case ID_CODETYPE_CODEBAR:
		return "CODEBAR";
	case ID_CODETYPE_INT2OF5:
		return "INTERLEAVED 2 OF 5";
	case ID_CODETYPE_STD2OF5:
		return "STANDARD 2 OF 5";
	case ID_CODETYPE_MTX2OF5:
		return "MTX 2 OF 5";
	case ID_CODETYPE_DATAMATRIX:
		return "DATAMATRIX";
	case ID_CODETYPE_QRCODE:
		return "QRCODE";
	case ID_CODETYPE_PDF417:
		return "PDF417";
	case ID_CODETYPE_MICROQR:
		return "MICROQR";
	case ID_CODETYPE_AZTEC:
		return "AZTEC";
	case ID_CODETYPE_VERICODE:
		return "VERICODE";
	case ID_CODETYPE_OCR:
		return "OCR";
	default:
		return "UNKNOWN";
	}
}