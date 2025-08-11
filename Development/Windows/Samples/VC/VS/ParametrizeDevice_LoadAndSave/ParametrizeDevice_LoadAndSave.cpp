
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

// ch: 路径中获取文件名 | en: Extract the filename from a path (excluding directories)
string filenameFromPath(const string& path)
{
	size_t pos = path.find_last_of("/\\");
	if (pos == string::npos) {
		return path;
	}
	return path.substr(pos + 1);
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

// ch: 导出读码器方案到本地文件 | en: Export the reader solution to a local file
bool exportDeviceProperties(IDDevice* device, const string& outputPath)
{
	long nRet = ID_OK;
	string runningSolution;
	nRet = device->getRunningSolution(runningSolution);
	if (nRet != ID_OK)
	{
		cerr << "Failed to get running solution, ret=" << nRet << endl;
		return false;
	}

	string solutionData;
	nRet = device->downLoadSolution(solutionData, runningSolution, 10000);
	if (nRet != ID_OK)
	{
		cerr << "Failed to download solution data, ret=" << nRet << endl;
		return false;
	}

	ofstream ofs(outputPath, ios::binary);
	if (!ofs) {
		cerr << "Failed to open file for export: " << outputPath << endl;
		return false;
	}
	ofs << solutionData;
	ofs.close();
	cout << "Solution exported to: " << outputPath << endl;
	return true;
}

// ch: 从本地文件导入读码器方案并设置为当前方案 | en: Import the reader solution from a local file and set it as current
bool importDeviceProperties(IDDevice* device, const string& inputPath)
{
	long nRet = ID_OK;
	string solutionName = filenameFromPath(inputPath);
	ifstream ifs(inputPath, ios::binary);
	if (!ifs) {
		cerr << "Failed to open file for import: " << inputPath << endl;
		return false;
	}

	ifs.seekg(0, ios::end);
	size_t fileSize = static_cast<size_t>(ifs.tellg());
	ifs.seekg(0, ios::beg);
	string solutionData(fileSize, '\0');
	ifs.read(&solutionData[0], fileSize);
	ifs.close();

	nRet = device->uploadSolution(solutionData, solutionName);
	if (nRet != ID_OK)
	{
		cerr << "Failed to upload solution data, ret=" << nRet << endl;
		return false;
	}

	nRet = device->setRunningSolution(solutionName);
	if (nRet != ID_OK)
	{
		cerr << "Failed to set running solution , ret=" << nRet << endl;
		return false;
	}
	cout << "Importing solution from: " << inputPath << endl;
	return true;
}

int main(int argc, char *argv[])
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

		// ch:打开设备 | en:Open device
		nRet = curDevice->open();
		if (ID_OK != nRet)
		{
			printf("Open Device fail! nRet [%d]\n", nRet);
			break;
		}

		printf("Start export the device properties to the file\n");
		printf("Wait......\n");

		// ch:将读码器方案导出到文件中 | en:Export the device properties to the file
		bRet = exportDeviceProperties(curDevice, "FeatureFile.xml");
		if (!bRet)
		{
			printf("Save Feature fail! bRet [%d]\n", bRet);
			break;
		}
		printf("Finish export the device properties to the file\n\n");

		printf("Start import the device properties from the file\n");
		printf("Wait......\n");

		// ch:从方案文件中导入读码器 | en:Import the device properties from the file
		bRet = importDeviceProperties(curDevice, "FeatureFile.xml");
		if (!bRet)
		{
			printf("Load Feature fail! bRet [%d]\n", bRet);
			break;
		}
		printf("Finish import the device properties from the file\n");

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
