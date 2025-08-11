// BaseDemoConsole.cpp : 此文件包含 "main" 函数。程序执行将在此处开始并结束。
//

#include "SdkOperate.h"

IDVIEWER::IDDevice* m_currentDeviceHandle = nullptr;
list<IDDeviceInfo> m_deviceList;
IDDataCallBack m_IDDataCallBack;

// ch:输入SN打开设备 | en:Open device by SN
bool OpenDeviceBySN()
{
	cout << "请输入设备SN:" << endl;
	cin.ignore();
	string cSn;
	std::getline(cin, cSn);
	// ch:根据输入的SN创建设备句柄 | en:Create device handle by input SN
	long ret = IDVIEWER::IDVIEWER_CreateDeviceBySN(cSn, &m_currentDeviceHandle);
	if (ret == ID_OK)
	{
		return true;
	}
	else
	{
		std::cerr << "open device by SN error,errorCode：" << ret << endl;
		return false;
	}
}

// ch:输入IP打开设备 | en:Open device by IP
bool OpenDeviceByIP()
{
	cout << "请输入设备IP:" << endl;
	cin.ignore();
	string cIp;
	std::getline(cin, cIp);
	// ch:根据输入的IP创建设备句柄 | en:Create device handle by input IP
	long ret = IDVIEWER::IDVIEWER_CreateDeviceByIP(cIp, &m_currentDeviceHandle);
	if (ret == ID_OK)
	{
		return true;
	}
	else
	{
		std::cerr << "open device by IP error,errorCode：" << ret << endl;
		return false;
	}
}

// ch:输入编号打开设备 | en:Open device by index
bool OpenDeviceByIndex(std::list<IDDeviceInfo>& deviceList)
{
	cout << "请输入设备编号:" << endl;
	cin.ignore();
	string deviceNum;
	std::getline(cin, deviceNum);
	int inputIndex = -1;
	try {
		inputIndex = std::stoi(deviceNum);
	}
	catch (const std::invalid_argument& e) {
		std::cerr << "stringToInt invalid string：" << e.what() << std::endl;
		return false;
	}
	catch (const std::out_of_range& e) {
		std::cerr << "stringToInt input string outof range：" << e.what() << std::endl;
		return false;
	}

	if (inputIndex < 0 || inputIndex >= static_cast<int>(deviceList.size()))
	{
		cerr << "输入编号超出设备列表范围\n";
		return false;
	}

	auto deviceIt = deviceList.begin();
	std::advance(deviceIt, inputIndex);
	// ch:根据输入的编号创建设备句柄 | en:Create device handle by input index number
	long ret = IDVIEWER::IDVIEWER_CreateDevice(*deviceIt, &m_currentDeviceHandle);
	if (ret != ID_OK)
	{
		std::cerr << "open device by num error,errorCode：" << ret << endl;
		return false;
	}

	cout << "选择的设备是,SN:" << deviceIt->cameraSN
		<< ",Model:" << deviceIt->cameraModel
		<< ",IP:" << deviceIt->cameraIP
		<< ",AdapterIP:" << deviceIt->networkIP << endl;
	return true;
}

// ch:查找读码器设备 | en:Discovery reader devices
void DiscoveryDevices()
{
	printf("Please wait ...\n");

	// ch:搜索设备 | en:Discovery devices
	IDVIEWER::IDVIEWER_DiscoveryDevices(m_deviceList, 1000);

	printf("The number of discovered devices is: %u\n", m_deviceList.size());

	int index = 0;
	std::list<IDDeviceInfo>::iterator deviceIt = m_deviceList.begin();
	for (; deviceIt != m_deviceList.end(); ++deviceIt)
	{
		cout << "[" << index << "]" << "SN:" << deviceIt->cameraSN << ",IP:" << deviceIt->cameraIP << ",Model:" << deviceIt->cameraModel
			<< ",Adpter IP:" << deviceIt->networkIP << endl;
		index++;
	}
}

// ch:处理设备操作 | en:Handle device operation
void HandleDeviceOperation(int op)
{
	bool deviceOpened = false;

	switch (op)
	{
	case 1:
		deviceOpened = OpenDeviceBySN();
		break;
	case 2:
		deviceOpened = OpenDeviceByIP();
		break;
	case 3:
		deviceOpened = OpenDeviceByIndex(m_deviceList);
		break;
	case 4:
		cout << "重新搜索设备..." << endl;
		return; 
	default:
		cout << "无效的选择，请重新选择。" << endl;
		return;
	}

	if (deviceOpened)
	{
		cout << "设备操作成功完成！" << endl;
		ShowMainMenu(); 
	}
	else
	{
		cout << "设备操作失败，请重试。" << endl;
	}
}

int main(int argc, char *argv[])
{
	// ch:初始化SDK | en:Init SDK
	IDVIEWER::IDVIEWER_Init();

	// ch:定义主菜单选项 | en:Define main menu options
	const char* mainMenu[] =
	{
		"[ 0] 退出程序",
		"[ 1] 输入SN打开",
		"[ 2] 输入IP打开",
		"[ 3] 输入编号打开",
		"[ 4] 重新搜索",
	};

	// ch:启动主循环，直到用户选择退出 | en:Start main loop until user chooses to exit
	while (true)
	{
		ClrScreen();
		ShowInfoTitle();
		DiscoveryDevices();
		ShowMenu(mainMenu, sizeof(mainMenu) / sizeof(mainMenu[0]));
		int op = WaitForNumInput(true, 0, 4);

		if (op == 0)
		{
			cout << "程序退出。" << endl;
			break;
		}

		// ch:处理设备操作 | en:Handle device operation
		HandleDeviceOperation(op);
		// ch:等待用户按任意键继续 | en:Wait for user to press any key to continue
		waitEnterAnyKeyContinue();
	}

	// ch:清理SDK资源| en:UnInit SDK
	IDVIEWER::IDVIEWER_UnInit();
	return 0;
}