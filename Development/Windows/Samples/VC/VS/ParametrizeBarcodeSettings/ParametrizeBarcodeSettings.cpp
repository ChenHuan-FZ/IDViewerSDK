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

		std::cout << "[IDDataCallBack] OCR Decode Info count: " << decodeInfo.ocrDecodeInfo.size() << endl;
		for (size_t i = 0; i < decodeInfo.ocrDecodeInfo.size(); ++i)
		{
			const auto& ocrInfo = decodeInfo.ocrDecodeInfo[i];
			std::cout << "\t[OCR Region " << i << "] Center=(" << ocrInfo.centerPoint.x << "," << ocrInfo.centerPoint.y << "), "
				<< "Width=" << ocrInfo.width << ", Height=" << ocrInfo.height << ", " << "Angle=" << ocrInfo.angle << std::endl;

			for (size_t j = 0; j < ocrInfo.ocrResult.size(); ++j)
			{
				const auto& res = ocrInfo.ocrResult[j];
				std::cout << "\t\t[Result " << j << "] Type=" << res.codeType << ", Data=\"" << res.codeString << "\"";
				if (!res.points.empty())
				{
					std::cout << "\n\t\t\tPoints: ";
					for (const auto& pt : res.points)
						std::cout << "(" << pt.x << "," << pt.y << ") ";
				}
				std::cout << std::endl;
			}
		}

		resultNotify(device, image);
	}

	void resultNotify(IDDevice *device, IDImage *image)
	{
		int index_num = 0;
		string saveImagePath = string(IMG_SAVE_PATH).append("img_").append(to_string(index_num)).append(".bmp");
		cout << "[IDDecodeCallback]save image:" << saveImagePath << endl;;
		bool saveRet = image->SaveImage(saveImagePath.c_str());
		cout << "[IDDecodeCallback]save image nRet:" << saveRet << endl;
	}

	void eventNotify(IDDevice *device, long eventID)
	{
		std::cout << "[IDDecodeCallback]eventNotify eventID:" << eventID << endl;
	}
};

// ch:跨平台扫描整数 | en:Cross-platform scan integer
int CrossPlatformScan_Int(int* number)
{
#if defined(_WIN32) || defined(_WIN64)
	return scanf_s("%d", number);
#else
	return scanf("%d", number);
#endif
}

// ch:跨平台扫描字符串 | en:Cross-platform scan string
int CrossPlatformScan_String(char* buffer, size_t bufferSize)
{
#if defined(_WIN32) || defined(_WIN64)
	return scanf_s("%s", buffer, (unsigned)bufferSize);
#else
	return scanf("%s", buffer);
#endif
}

// 缓冲区清理函数
void FlushInputBuffer()
{
	int c;
	while ((c = getchar()) != '\n' && c != EOF);
}

// ch:等待输入整数 | en:Wait for input integer
int WaitForNumInput(bool isLimit, int min, int max)
{
	int number;

	while (1)
	{
		if (CrossPlatformScan_Int(&number) == 1)
		{
			if (isLimit)
			{
				if (number < min || number > max)
				{
					FlushInputBuffer();
					printf("Input error, please input again: ");
				}
				else
				{
					break;
				}
			}
			else
			{
				break;
			}
		}
		else
		{
			while (getchar() != '\n');
			printf("Input error, please input again: ");
		}
	}

	return number;
}

// ch:等待输入布尔值 | en:Wait for input boolean
bool WaitForBoolInput()
{
	char ch;
	while (true)
	{
		printf("Please enter y/n: ");
#if defined(_WIN32) || defined(_WIN64)
		if (scanf_s(" %c", &ch, 1) == 1)
#else
		if (scanf(" %c", &ch) == 1)
#endif
		{
			FlushInputBuffer();
			if (ch == 'y' || ch == 'Y')
			{
				return true;
			}
			else if (ch == 'n' || ch == 'N')
			{
				return false;
			}
			else
			{
				printf("Invalid input, please enter again: ");
			}
		}
		else
		{
			FlushInputBuffer();
			printf("Input error, please enter again: ");
		}
	}
}

// ch:等待输入字符串 | en:Wait for input string
std::string WaitForStringInput()
{
	char buffer[1024];
	while (true)
	{
		if (CrossPlatformScan_String(buffer, sizeof(buffer)) == 1)
		{
			FlushInputBuffer();
			char *p = buffer;
			while (*p == ' ' || *p == '\t') {
				p++;
			}

			if (*p != '\0') {
				return std::string(p);
			}
			else {
				printf("Input error, please enter a non-empty string: ");
			}
		}
		else
		{
			FlushInputBuffer();
			printf("Input error, please enter again: ");
		}
	}
}

// ch:是否保存方案 | en:Whether to save solution
bool WaitForSaveSolution(IDDevice *device)
{
	long nRet = ID_OK;
	printf("whether to save solution...\n");
	bool status = WaitForBoolInput();
	if (status) 
	{
		// ch:保存方案 | en: save solution
		nRet = device->downLoadCurrentSolution();
		if (ID_OK != nRet)
		{
			printf("save solution failed, nRet [%d]\n", nRet);
			return false;
		}
	}
	return true;
}

// ch:配置算法参数 | en:Configure algorithm parameters
bool onAlgorithmConfig(IDDevice *device)
{
	long nRet = ID_OK;

	// ch:设置算法参数 | en:set algorithm parameters
	IDAlgorithmParam algorithmParam;
	algorithmParam.decodingStartedLocation = 0;
	algorithmParam.deepLearningSampleRate = 1;
	algorithmParam.totalDecodingTimeout = 500;
	algorithmParam.failedLimit = 3;
	
	nRet = device->setAlgorithmParams(algorithmParam);
	if (nRet != ID_OK) {
		cout << "设置算法参数失败，错误码：" << nRet << endl;
		return false;
	}

	return true;	
}

// ch:配置一维条码参数 | en:Configure linear barcode parameters
bool onLinearBarcodeConfig(IDDevice *device)
{
	long nRet = ID_OK;

	// ch:配置算法参数 | en:Configure algorithm parameters
	if (!onAlgorithmConfig(device))
	{
		cout << "配置算法参数失败" << endl;
		return false;
	}
	
	// ch:添加一维码相关码制 | en:Add linear barcode type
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
		ID_CODETYPE_CODEBAR
	};

	int codeTypeCount = sizeof(allCodeTypes) / sizeof(allCodeTypes[0]);
	for (int i = 0; i < codeTypeCount; i++)
	{
		IDCodeType codeType = allCodeTypes[i];
		nRet = device->addCodeType(codeType);
		if (nRet != ID_OK) {
			cout << "[码制] 添加一维码失败，返回值：" << nRet << endl;
			return false;
		}
	}

	// ch:设置一维码算法相关参数 | en:Set linear barcode algorithm parameters
	ID_BARCODE_PARAM barCodeParam;

	// ch:配置一维码参数 | en:Configure linear barcode parameters
	VarFlags varFlags;
	for (int i = 0; i < codeTypeCount; i++)
	{
		varFlags.set(allCodeTypes[i]);
	}
	
	barCodeParam.Type = varFlags.get();
	barCodeParam.polarity = 0;                    // ch:极性 | en:Polarity
	barCodeParam.decodeThreshod = 2;              // ch:解码阈值 | en:Decode threshold
	barCodeParam.code39Check = 0;				// ch:39码校验 | en:39 code check
	barCodeParam.timeOut = 500;					// ch:超时时间 | en:Timeout		
	barCodeParam.codeNum = 1;						// ch:码数量 | en:Code number

	barCodeParam.enable15416 = false;             // ch:禁用15416标准 | en:Disable 15416 standard

	IDCodeParam codeParam;
	codeParam.setBarCodeParam(barCodeParam);
	nRet = device->setCodeCategoryParam(ID_CATEGORY_LINEAR_BARCODE, codeParam);
	if (nRet != ID_OK) {
		cout << "[算法参数] 设置一维码算法参数失败，返回值：" << nRet << endl;
		return false;
	}

	// ch:设置质量模式为标准模式 | en:Set quality mode to standard
	unsigned int qualityParam = ID_CODE_QUALITY_MODE_STANDARD;
	IDGeneralParam barCodeQualityParam(qualityParam);
	nRet = device->setParamValue(ID_PARAM_QUALITY_MODE, barCodeQualityParam);
	if (nRet != ID_OK) {
		cout << "[质量模式] 设置码质量等级模式失败，返回值：" << nRet << endl;
		return false;
	}

	return true;
}

// ch:配置QR二维码参数 | en:Configure QR code parameters
bool onQRCodeConfig(IDDevice *device)
{
	long nRet = ID_OK;

	// ch:配置算法参数 | en:Configure algorithm parameters
	if (!onAlgorithmConfig(device))
	{
		cout << "配置算法参数失败" << endl;
		return false;
	}

	// ch:添加QR码类型 | en:Add QR code type
	IDCodeType codeType = ID_CODETYPE_QRCODE;
	nRet = device->addCodeType(codeType);
	if (nRet != ID_OK) {
		cout << "[码制] 添加QR码失败，返回值：" << nRet << endl;
		return false;
	}

	// ch:设置QR码算法参数 | en:Set QR code algorithm parameters
	ID_QRCODE_PARAM param;
	param.modeType = 0;       // ch:模式类型 | en:Mode type
	param.polarity = 0;      // ch:极性 - 深色模块在浅色背景上 | en:Polarity - dark modules on light background
	param.version = 0;       // ch:版本 | en:Version
	param.mirror = 0;        // ch:镜像 | en:Mirror
	param.timeOut = 500;     // ch:超时时间 | en:Timeout
	param.codeNum = 1;       // ch:码数量 | en:Code number

	param.enable15415 = false;  // ch:禁用15415标准 | en:Disable 15415 standard
	param.enable29158 = false;  // ch:禁用29158标准 | en:Disable 29158 standard

	IDCodeParam codeParam;
	codeParam.setQRCodeParam(param);
	nRet = device->setCodeCategoryParam(ID_CATEGORY_QR_CODE, codeParam);
	if (nRet != ID_OK) {
		cout << "[算法参数] 设置QR码算法参数失败，返回值：" << nRet << endl;
		return false;
	}

	// ch:设置质量模式为标准模式 | en:Set quality mode to standard
	IDGeneralParam qualityMode(ID_CODE_QUALITY_MODE_STANDARD);
	nRet = device->setParamValue(ID_PARAM_QUALITY_MODE, qualityMode);
	if (nRet != ID_OK) {
		cout << "[质量模式] 设置码质量等级模式失败，返回值：" << nRet << endl;
		return false;
	}

	return true;
}

// ch:配置MicroQR二维码参数 | en:Configure MicroQR code parameters
bool onMicroQRCodeConfig(IDDevice *device)
{
	long nRet = ID_OK;

	// ch:配置算法参数 | en:Configure algorithm parameters
	if (!onAlgorithmConfig(device))
	{
		cout << "配置算法参数失败" << endl;
		return false;
	}

	// ch:添加MicroQR码类型 | en:Add MicroQR code type
	IDCodeType codeType = ID_CODETYPE_MICROQR;
	nRet = device->addCodeType(codeType);
	if (nRet != ID_OK) {
		cout << "[码制] 添加MicroQR码失败，返回值：" << nRet << endl;
		return false;
	}

	// ch:设置MicroQR码算法参数 | en:Set MicroQR code algorithm parameters
	ID_MICROQR_PARAM param;
	param.polarity = 0;        // ch:极性 | en:Polarity
	param.version = 0;         // ch:版本 | en:Version
	param.mirror = 0;          // ch:镜像 | en:Mirror
	param.timeOut = 500;       // ch:超时时间 | en:Timeout
	param.codeNum = 1;         // ch:码数量 | en:Code number

	IDCodeParam codeParam;
	codeParam.setMicroQRParam(param);
	nRet = device->setCodeCategoryParam(ID_CATEGORY_MICROQR_CODE, codeParam);
	if (nRet != ID_OK) {
		cout << "[算法参数] 设置MicroQR码算法参数失败，返回值：" << nRet << endl;
		return false;
	}

	return true;
}

// ch:配置Data Matrix二维码参数 | en:Configure Data Matrix code parameters
bool onDataMatrixConfig(IDDevice *device)
{
	long nRet = ID_OK;

	// ch:配置算法参数 | en:Configure algorithm parameters
	if (!onAlgorithmConfig(device))
	{
		cout << "配置算法参数失败" << endl;
		return false;
	}

	// ch:添加Data Matrix码类型 | en:Add Data Matrix code type
	IDCodeType codeType = ID_CODETYPE_DATAMATRIX;
	nRet = device->addCodeType(codeType);
	if (nRet != ID_OK) {
		cout << "[码制] 添加Data Matrix码失败，返回值：" << nRet << endl;
		return false;
	}

	// ch:设置Data Matrix码算法参数 | en:Set Data Matrix code algorithm parameters
	ID_DMCODE_PARAM param;

	param.polarity = 0;        // ch:极性 | en:Polarity
	param.style = -1;          // ch:样式 | en:Style
	param.mirror = 0;         // ch:镜像 | en:Mirror
	param.sampleRate = 1;     // ch:采样率 | en:Sample rate
	param.timeOut = 500;      // ch:超时时间 | en:Timeout
	param.codeNum = 1;         // ch:码数量 | en:Code number

	param.enable15415 = false; // ch:禁用15415标准 | en:Disable 15415 standard
	param.enable29158 = false; // ch:禁用29158标准 | en:Disable 29158 standard
	param.enableAS9132 = false;// ch:禁用AS9132标准 | en:Disable AS9132 standard
	param.enableSEMIT10 = false;// ch:禁用SEMIT10标准 | en:Disable SEMIT10 standard
	param.enable16022 = false; // ch:禁用16022标准 | en:Disable 16022 standard

	IDCodeParam codeParam;
	codeParam.setDMCodeParam(param);
	nRet = device->setCodeCategoryParam(ID_CATEGORY_DATAMATRIX_CODE, codeParam);
	if (nRet != ID_OK) {
		cout << "[算法参数] 设置Data Matrix码算法参数失败，返回值：" << nRet << endl;
		return false;
	}

	// ch:设置质量模式为标准模式 | en:Set quality mode to standard
	IDGeneralParam qualityMode(ID_CODE_QUALITY_MODE_STANDARD);
	nRet = device->setParamValue(ID_PARAM_QUALITY_MODE, qualityMode);
	if (nRet != ID_OK) {
		cout << "[质量模式] 设置码质量等级模式失败，返回值：" << nRet << endl;
		return false;
	}
	return true;
}

// ch:配置堆叠条码参数 | en:Configure stacked barcode parameters
bool onStackedBarcodeConfig(IDDevice *device)
{
	long nRet = ID_OK;

	// ch:配置算法参数 | en:Configure algorithm parameters
	if (!onAlgorithmConfig(device))
	{
		cout << "配置算法参数失败" << endl;
		return false;
	}

	// ch:添加PDF417堆叠条码类型 | en:Add PDF417 stacked barcode type
	IDCodeType codeType = ID_CODETYPE_PDF417;
	nRet = device->addCodeType(codeType);
	if (nRet != ID_OK) {
		cout << "[码制] 添加PDF417码失败，返回值：" << nRet << endl;
		return false;
	}

	// ch:设置PDF417算法参数 | en:Set PDF417 algorithm parameters
	ID_PDF417CODE_PARAM param;
	param.polarity = 0;        // ch:极性 | en:Polarity
	param.mirror = 0;          // ch:镜像 | en:Mirror
	param.timeOut = 500;      // ch:超时时间 | en:Timeout
	param.codeNum = 1;         // ch:码数量 | en:Code number

	IDCodeParam codeParam;
	codeParam.setStackedCodeParam(param);
	nRet = device->setCodeCategoryParam(ID_CATEGORY_STACKED_BARCODE, codeParam);
	if (nRet != ID_OK) {
		cout << "[算法参数] 设置PDF417码算法参数失败，返回值：" << nRet << endl;
		return false;
	}

	return true;
}


// ch:配置OCR识别参数 | en:Configure OCR recognition parameters
bool onOCRConfig(IDDevice *device)
{
	long nRet = ID_OK;

	// ch:获取OCR | en:Get OCR
	list<IDOCRParams> ocrParams;
	nRet = device->getOCRParams(ocrParams);
	if (nRet != ID_OK) {
		cout << "获取OCR失败，错误码：" << nRet << endl;
		return false;
	}

	// ch:删除OCR | en:Delete OCR
	for (const auto& param : ocrParams) {
		nRet = device->deleteOCR(param.ocrID);
		if (nRet != ID_OK) {
			cout << "删除OCR失败，错误码：" << nRet<< endl;
			return false;
		}
	}

	// ch:输入OCR参数 | en:Input OCR parameters
	IDOCRParams param;
	param.ocrID = 1;                        // ch:OCR区域ID | en:OCR region ID
	param.ocrName = "OCR";                  // ch:OCR区域名称 | en:OCR region name
	param.ocrEnabled = true;                 // ch:是否启用该OCR区域 | en:Whether to enable this OCR region
	param.ocrAngle = 0.0;                    // ch:OCR区域角度 | en:Angle of OCR region
	param.ocrMode = OCR_MODE_PURE_RECOGNITION; // ch:OCR识别模式 | en:OCR recognition mode

	cout << "Enter OCR height: ";
	param.ocrHeight = WaitForNumInput(true, 0, 9999);		// ch:OCR区域高度 | en:Height of OCR region
	cout << "Enter OCR width: ";
	param.ocrWidth = WaitForNumInput(true, 0, 9999);		// ch:OCR区域宽度 | en:Width of OCR region
	cout << "Enter OCR point (format: 960.186,473.113): ";
	param.ocrPoint = WaitForStringInput();					// ch:OCR区域中心点坐标 | en:Center point coordinates of OCR region

	// ch:添加OCR识别区域 | en:Add OCR recognition area
	nRet = device->addOCR(param);
	if (nRet != ID_OK) {
		cout << "添加OCR失败，错误码：" << nRet << endl;
		return false;
	}
	
	return true;
}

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

		// ch:清除所有ROI | en:delete all ROI
		nRet = curDevice->clearAlgorithmROI();
		if (ID_OK != nRet)
		{
			printf("clear ROI fail! nRet [%d]\n", nRet);
			break;
		}

		// ch:添加默认全局ROI | en:add default global ROI
		IDAlgorithmROI curRoi;
		curRoi.topLeftPoint.x = 0;
		curRoi.topLeftPoint.y = 0;
		curRoi.bottomRightPoint.x = curDevice->getDeviceInfo().cameraImageWidth; 
		curRoi.bottomRightPoint.y = curDevice->getDeviceInfo().cameraImageHeight;
		nRet = curDevice->addAlgorithmROI(curRoi);
		if (ID_OK != nRet)
		{
			printf("add ROI fail! nRet [%d]\n", nRet);
			break;
		}

		// ch:清除所有码制 | en:delete all code type
		nRet = curDevice->clearCodeType();
		if (ID_OK != nRet)
		{
			printf("clear code type fail! nRet [%d]\n", nRet);
			break;
		}

ID_INPUT_CODE_CATEGORY:
		printf("\n**********************************\n");
		printf("* 1. 一维条码识别;                 *\n");
		printf("* 2. QR 二维码识别;                *\n");
		printf("* 3. MicroQR 二维码识别;           *\n");
		printf("* 4. Data Matrix 二维码识别;       *\n");
		printf("* 5. 堆叠条码识别;                 *\n");
		printf("* 6. OCR识别;                      *\n");
		printf("************************************\n");
		printf("Please Input Code Category:");

		unsigned int nCodeCategory = 0;
#if defined (_WIN32) || defined(_WIN64)
		scanf_s("%d", &nCodeCategory);
#else
		scanf("%d", &nCodeCategory);
#endif
		switch (nCodeCategory)
		{
		case 1:
			bRet = onLinearBarcodeConfig(curDevice);
			break;
		case 2:
			bRet = onQRCodeConfig(curDevice);
			break;
		case 3:
			bRet = onMicroQRCodeConfig(curDevice);
			break;
		case 4:
			bRet = onDataMatrixConfig(curDevice);
			break;
		case 5:
			bRet = onStackedBarcodeConfig(curDevice);
			break;
		case 6:
			bRet = onOCRConfig(curDevice);
			break;
		default:
			printf("Input error!, please input again!\n");
			goto ID_INPUT_CODE_CATEGORY;
		}

		// ch:检验配置结果 | en:check configure result
		if (!bRet) 
		{
			printf("configure code category fail!");
			break;
		}

		// ch:自由触发 | en:auto trigger
		bool triggerModeEnable = false;
		IDGeneralParam enableParam(triggerModeEnable);
		nRet = curDevice->setParamValue(ID_PARAM_TRIGGER_STATUS, enableParam);
		if (ID_OK != nRet)
		{
			printf("set trigger status Param failed:%d", nRet);
			break;
		}

		// ch:调试 | en:debug device
		nRet = curDevice->startDebugging();
		if (ID_OK != nRet)
		{
			printf("start debugging fail! nRet [%d]\n", nRet);
			break;
		}

		// ch:等待退出触发模式 | en:Wait to exit trigger mode
		printf("Press any key to exit...\n");
		WaitForKeyPress();

		// ch:停止设备运行/调试 | en:Stop device
		nRet = curDevice->stop();
		if (ID_OK != nRet)
		{
			printf("Stop device failed, return error code: %d\n", nRet);
		}

		// ch:提示是否保存方案 | en: whether to save solution
		bRet = WaitForSaveSolution(curDevice);
		if (!bRet)
		{
			printf("save solution failed.\n");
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
