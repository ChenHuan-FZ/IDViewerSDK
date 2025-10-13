
#include <iostream>
#include <chrono>
#include "IDViewerCSDK.h"
#include <string>
using namespace std;
#include <fstream> // 包含文件操作相关头文件
#include <thread> // 引入线程库
#include <chrono> // 引入时间库
#define IMG_SAVE_PATH	"D:/sdk/img/"

void IDCallback_eventNotify_func(IDDeviceHandle device, long EventID)
{
	std::cout << "Event ID is :" << EventID << endl;
}

//回调函数用法 
void IDCallback_resultNotify_func(IDDeviceHandle device, IDImageHandle image, IDDecodeInfoHandel decodeInfoHandel) {

	std::cout << "IDCallback_resultNotify_func  decodeInfoHandel:" << decodeInfoHandel << std::endl;

	int index_num = 0;
	std::cout << "decodeInfoHandel decodeInfoHandel:" << decodeInfoHandel <<"imageHandel is :"<<image << std::endl;

	long imgres =  IDImage_Width(image);
	std::cout << "imgres: " << imgres << std::endl;

	IDDecodeInfo_C  cIDDecodeInfo = IDCallback_GetIDDecodeInfo(decodeInfoHandel);

	std::cout << "failedCount:" << cIDDecodeInfo.failedCount << " successCount:" << cIDDecodeInfo.successCount 
		<< " decodeCount:" << cIDDecodeInfo.decodeCount << " IDDecodeROIInfoLength:" << cIDDecodeInfo.IDDecodeROIInfoLength 
	    << "解码状态" << cIDDecodeInfo.decodeStatus
		<< std::endl;

	IDDecodeROIInfo_C IDDecodeROIInfo = IDCallback_GetIDDecodeROIInfo(decodeInfoHandel, 0);
	std::cout << " decodeReusltLength:" << IDDecodeROIInfo.decodeReusltLength <<" roiIndex is :"<< IDDecodeROIInfo.roiIndex << std::endl;
	
	//该接口判断码制类型
	IDDecodeResult_C IDDecodeResult = IDCallback_GetIDDecodeResult(decodeInfoHandel, 0);
	std::cout << " conbination:" << IDDecodeResult.conbination << " barcodeResultsLength is :" << IDDecodeResult.barcodeResultsLength 
		<< " dmResultsLength :" << IDDecodeResult.dmResultsLength
		<< " pdf417ResultsLength :" << IDDecodeResult.pdf417ResultsLength
		<< " qrResultsLength :" << IDDecodeResult.qrResultsLength << std::endl;
	long rescheck =  IDCallback_CheckDeCodeTypeResult(decodeInfoHandel, 1, 0);

	if (cIDDecodeInfo.decodeStatus) {
		unsigned int roi;                  // 当前算法roi数
		unsigned int dmSuccessNumber;      // 当前ROI的解码总数

		for (roi = 0; roi < cIDDecodeInfo.IDDecodeROIInfoLength; roi++) {
			IDDecodeROIInfo_C IDpecodeROIInfo = IDCallback_GetIDDecodeROIInfo(decodeInfoHandel, 0);

			if (IDpecodeROIInfo.decodeReusltLength > 0) {
				IDDecodeResult_C IDpecodeResult = IDCallback_GetIDDecodeResult(decodeInfoHandel, roi);

				printf("barcodeResultsLength: %u\n", IDpecodeResult.barcodeResultsLength);

				if (IDpecodeResult.dmResultsLength != 0) {
					for (dmSuccessNumber = 0; dmSuccessNumber < IDpecodeResult.dmResultsLength; dmSuccessNumber++) {
						IDDMCodeResult_C DMBarCodeResultData;
						IDQualityDM15415_C iDQualityDM15415;

						unsigned int decodeType = 1;         // 解码类型 比如1dm ，2 qr，3 pdf417,4 barcode一维码
						unsigned int pointIndex;             // 获取解码位置坐标点
						IDPoint_C iDPoint;                     // 返回的X,Y坐标

						for (pointIndex = 0; pointIndex < 4; pointIndex++) {
							IDCallback_GetIDResultPosition(decodeInfoHandel, decodeType, roi, dmSuccessNumber, pointIndex, &iDPoint);
							printf("坐标X: %d\n", iDPoint.x);
							printf("坐标Y: %d\n", iDPoint.y);
						}

						IDCallback_GetIDDMCodeResult(decodeInfoHandel, roi, dmSuccessNumber, &DMBarCodeResultData);
						IDCallback_GetIDDMCodeResult_QualityDM15415(decodeInfoHandel, roi, dmSuccessNumber, &iDQualityDM15415);

						printf("ROI：%u\n", roi + 1);
						printf("SuccessNumber：%u\n", dmSuccessNumber + 1);
						printf("subType：%s\n", DMBarCodeResultData.subType);
						printf("codeString: %s\n", DMBarCodeResultData.codeString);
						printf("总质量: %d\n", iDQualityDM15415.overallQuality);
						printf("可解码性: %d\n", iDQualityDM15415.decode);
						printf("字符对比度: %d\n", iDQualityDM15415.symbolContrast);
						printf("固定模块损坏: %d\n", iDQualityDM15415.fixedPatternDamage);
						printf("调制: %d\n", iDQualityDM15415.modulation);
						printf("反射裕度: %d\n", iDQualityDM15415.reflectanceMargin);
						printf("未使用纠错码: %d\n", iDQualityDM15415.unusedErrCorrection);
						printf("轴向不均匀性: %d\n", iDQualityDM15415.axialNonuniformity);
						printf("网格不均匀性: %d\n", iDQualityDM15415.gridNonuniformity);
					}
				}
				else if (IDpecodeResult.qrResultsLength != 0) {
					unsigned int qrSuccessNumber;
					for (qrSuccessNumber = 0; qrSuccessNumber < IDpecodeResult.qrResultsLength; qrSuccessNumber++) {
						IDQRCodeResult_C QRBarCodeResultData;
						IDQualityQR15415_C iDQualityQR15415;

						IDCallback_GetID_QR_CODE_Result(decodeInfoHandel, roi, qrSuccessNumber, &QRBarCodeResultData);
						IDCallback_GetID_QR_CODE_Result_IDQualityQR15415(decodeInfoHandel, roi, qrSuccessNumber, &iDQualityQR15415);

						printf("ROI：%u\n", roi + 1);
						printf("SuccessNumber：%u\n", qrSuccessNumber + 1);
						printf("subType：%s\n", QRBarCodeResultData.subType);
						printf("codeString: %s\n", QRBarCodeResultData.codeString);
						printf("总质量: %d\n", iDQualityQR15415.overallQuality);
						printf("可解码性: %d\n", iDQualityQR15415.decode);
						printf("字符对比度: %d\n", iDQualityQR15415.symbolContrast);
						printf("固定模块损坏: %d\n", iDQualityQR15415.fixedPatternDamage);
						printf("调制: %d\n", iDQualityQR15415.modulation);
						printf("反射裕度: %d\n", iDQualityQR15415.reflectanceMargin);
						printf("未使用纠错码: %d\n", iDQualityQR15415.unusedErrCorrection);
						printf("轴向不均匀性: %d\n", iDQualityQR15415.axialNonuniformity);
						printf("网格不均匀性: %d\n", iDQualityQR15415.gridNonuniformity);
						printf("格式信息: %d\n", iDQualityQR15415.formatInformation);
						printf("版本信息: %d\n", iDQualityQR15415.versionInformation);
					}
				}
				else if (IDpecodeResult.pdf417ResultsLength != 0) {
					unsigned int pdf417SuccessNumber;
					for (pdf417SuccessNumber = 0; pdf417SuccessNumber < IDpecodeResult.pdf417ResultsLength; pdf417SuccessNumber++) {
						IDPDF417CodeResult_C PDF417BarCodeResultData;

						IDCallback_GetIDPDF417CodeResult(decodeInfoHandel, roi, pdf417SuccessNumber, &PDF417BarCodeResultData);

						printf("ROI：%u\n", roi + 1);
						printf("SuccessNumber：%u\n", pdf417SuccessNumber + 1);
						printf("subType：%s\n", PDF417BarCodeResultData.subType);
						printf("codeString: %s\n", PDF417BarCodeResultData.codeString);
					}
				}

				//一维码使用案例
				else if (IDpecodeResult.barcodeResultsLength != 0) {
					unsigned int barcodeSuccessNumber;
					for (barcodeSuccessNumber = 0; barcodeSuccessNumber < IDpecodeResult.barcodeResultsLength; barcodeSuccessNumber++) {
						IDBarCodeResult_C IDBarCodeResultData;
						IDQuality15416_C iDQuality15416;

						IDCallback_GetIDBarCodeResult(decodeInfoHandel, roi, barcodeSuccessNumber, &IDBarCodeResultData);
						IDCallback_GetIDBarCodeResult_IDQuality15416(decodeInfoHandel, roi, barcodeSuccessNumber, &iDQuality15416);

						printf("ROI：%u\n", roi + 1);
						printf("SuccessNumber：%u\n", barcodeSuccessNumber + 1);
						printf("codeString: %s\n", IDBarCodeResultData.codeString);
						printf("总质量: %d\n", iDQuality15416.overallQuality);
						printf("可解码性: %d\n", iDQuality15416.decode);
						printf("边缘确定: %d\n", iDQuality15416.edgeDetermination);
						printf("字符对比度: %d\n", iDQuality15416.symbolContrast);
						printf("最小反射率: %d\n", iDQuality15416.minReflectance);
						printf("最小边缘对比度: %d\n", iDQuality15416.minEdgeContrast);
						printf("调制: %d\n", iDQuality15416.modulation);
						printf("静止区: %d\n", iDQuality15416.quietZone);
						printf("解码容错度: %d\n", iDQuality15416.decodability);
						printf("缺陷: %d\n", iDQuality15416.defects);
					}
				}
			}
		}
	}


	}
	

int main(int argc, char* argv[])
{
	char inputChar = '0';
	std::cout << "hello world" << std::endl;
	IDVIEWER_Init_();

OP_VIEWER:
	IDDevicesListHandle deviceList =  IDVIEWER_DiscoveryDevices_();

	
	int length = IDVIEWER_GetDevicesLength_(deviceList);
	std::cout << "deviceList length is " << length << std::endl;


	IDDeviceInfo_C* info = new IDDeviceInfo_C;
	while (inputChar != 'q')
	{
	
		for (int i = 0; i < length; i++)
		{
			IDVIEWER_SelectIDDeviceInfo_(deviceList, info, i);
			cout << "[" << i << "]" << "cameraSN:" << info->cameraSN << ",cameraIP:" << info->cameraIP << ",cameraModel:" << info->cameraModel
				<< ",cameraMac:" << info->cameraMac << ",Adpter IP:" << info->networkIP <<" ,networkMac:"<<info->networkMac << endl;
		}

		

		cout << "请输入设备编号:" << endl;
		string deviceNum;
		std::getline(cin, deviceNum);
		int inputIndex = -1;

		try {
			inputIndex = std::stoi(deviceNum);

			cout << "inputIndex is :" << inputIndex<< endl;
		}
			catch (const std::invalid_argument& e) {
			std::cerr << "stringToInt invalid string：" << e.what() << std::endl;
		}
		catch (const std::out_of_range& e) {
			std::cerr << "stringToInt input string outof range：" << e.what() << std::endl;
		}
		if (inputIndex >= length || inputIndex < 0)
		{
			continue;
		}

	

		long resinfo = IDVIEWER_SelectIDDeviceInfo_(deviceList, info, inputIndex);

		std::cerr << "resinfo：" << resinfo << std::endl;
	

		
		cout << "选择的设备是,SN:" << "SN:" << info->cameraSN << ",IP:" << info->cameraIP << ",Model:" << info->cameraModel
			<< ",MAC:" << info->cameraMac << ",Adpter IP:" << info->networkIP << endl;
		
		cout << "请选择操作:" << endl;
		cout << "\ta:打开设备" << endl;
		cout << "\tb:设置IP" << endl;
		cout << "\tc:重新搜索" << endl;
		cout << "\tq:退出." << endl;
		cin >> inputChar;

		//IDDevice* curDevice = nullptr;
		IDDeviceHandle deviceHandle;
		cout << "inputChar is :" << inputChar << endl;
		switch (inputChar)
		{
		case 'a':
		{
		
			std::chrono::milliseconds duration(1000); // 设置休眠时间为1秒
			
			std::cout << "info->cameraSN:" << info->cameraSN;
		long ret = IDVIEWER_CreateDeviceBySN_(info->cameraSN, &deviceHandle);
			
			
			if (deviceHandle)
			{
			
				ret = IDDevice_Open(deviceHandle);
				cout << "open device ret:" << ret << endl;

				if (ret == ID_OK)
				{
					while (inputChar)
					{
						cout << "请选择操作:" << endl;
						cout << "\t1:运行" << endl;
						cout << "\t2:停止" << endl;
						cout << "\t3:获取方案列表" << endl;
						cout << "\t4:获取当前方案" << endl;
						cout << "\t5:删除方案" << endl;
						cout << "\t6:获取硬件信息" << endl;
						cout << "\t7: 获取设备信息" << endl;
						cout << "\t8: 深浅拷贝测试" << endl;
						cout << "\ta:获取当前ROI" << endl;
						cout << "\tb:删除ROI" << endl;
						cout << "\tc:添加ROI" << endl;
						cout << "\td:获取当前焦距" << endl;
						cout << "\te:自动对焦" << endl;
						cout << "\tf:上传下载方案测试" << endl;
						cout << "\th:设置曝光" << endl;
						cout << "\tg:设置焦距位置" << endl;
						cout << "\t:设置焦距位置" << endl;

						
						cout << "\t9:退出." << endl;
						cin >> inputChar;
						if (inputChar == '1')
						{
			
							IDDevice_StartRunning(deviceHandle);
							cout << "device is running" << endl;

						
							
							IDCallback_ResultNotify_( deviceHandle, IDCallback_resultNotify_func);
						

						}
						else if (inputChar == '2')
						{
							IDDevice_Stop( deviceHandle);
							cout << "device is stop" << endl;

						}
						else if (inputChar == '3')
						{
							
							StringList* solutionList = IDDevice_GetSolutionList( deviceHandle, 2000);
							cout << "get solution list solutionList.size :" << solutionList->size << endl;
							for (size_t i = 0; i < solutionList->size; ++i) {
								cout << "solutionList item is "<<(solutionList->items[i]) << endl;
							}
							IDDevice_FreeSolutionList(solutionList);
						}
						else if (inputChar == '4')
						{
							 char* solutionName = new char [100]; // 分配足够大的内存空间
							
							 char* solutionName2 = new char[100];
					
							ret = IDDevice_GetRunningSolution( deviceHandle, solutionName, 2000);

							ret = IDDevice_GetRunningSolution( deviceHandle, solutionName2, 2000);
						

							
							cout << "solutionName :" << solutionName << ",ret:" << ret << endl;
							cout << "solutionName2 :" << solutionName2 << ",ret:" << ret << endl;
							cout << "deviceHandle :" << deviceHandle << std::endl;
						

							delete []solutionName ;
							
						}
						else if (inputChar == '5')
						{
							std::string inputSolution;

							std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // 清除缓冲区
							
							std::cout << "Please enter  inputSolution: ";
							std::getline(std::cin, inputSolution);

						
						
							cout << "inputChar is :" << inputSolution << endl;

							ret = IDDevice_DeleteSolution(deviceHandle, inputSolution.c_str(), 2000);
						
							std::cout << " ret = " << ret << std::endl;
					

						}
						
						else if (inputChar == '6') {
							IDDeviceHarewareParams_C deviceHP =  IDDevice_GetHardWareParams( deviceHandle);
							cout << "imageWidth: " << deviceHP.imageWidth << "imageHight: " << deviceHP.imageHight << " IDNodeParam deviceHP.exposureStep.value:" << deviceHP.exposureStep.value 
								
								<<" IDNodeParam deviceHP.exposure.value:" << deviceHP.exposure.value << endl;

						long 	brightLength = IDDevice_GetIlluminanatbrightnessLength(deviceHandle);
						cout << "brightLength :" << brightLength <<  endl;

						IDNodeParam_C temIDNodeParam = 	IDDevice_GetIlluminanatbrightness(deviceHandle,1);
						cout << "temIDNodeParam  value:" << temIDNodeParam.value << endl;
						}

						else if (inputChar == '7') {

							IDDeviceInfo_C deviceInfo;
							long  GetDeviceInfoRes  = IDDevice_GetDeviceInfo(deviceHandle, &deviceInfo);

							cout << "deviceInfo :" << deviceInfo.cameraIP<<"&deviceInfo.cameraMac :" << deviceInfo.cameraMac<<" networkAdapterFriendName:"
								<<deviceInfo.networkAdapterFriendName
								<<" cameraAlias:"<< deviceInfo.cameraAlias<<"cameraType :"<<deviceInfo.cameraType << endl;
							cout << "GetDeviceInfoRes :" << GetDeviceInfoRes << "cameraManufucturer:"<<deviceInfo.cameraManufucturer<<endl;

						
						
						}
						else if (inputChar == '8') {

						long roiLength = IDDevice_getROIInfoLength(deviceHandle);

						std::cout << "roiLength is :" << roiLength;

						IDROIInfo_C  resRoiInfo = IDDevice_getROIInfo(deviceHandle, 0);


						cout << "ROI:" << resRoiInfo.roiIndex << ",codeType:" << (int)(resRoiInfo.codeType) << ",topLeftPoints:" << resRoiInfo.topLeftPoint.x << "," << resRoiInfo.bottomRightPoint.y
							<< ",bottomRigthPoints:" << resRoiInfo.bottomRightPoint.x << "," << resRoiInfo.bottomRightPoint.y << ",codeNum:" << resRoiInfo.codeNum
							<< ",timeout:" << resRoiInfo.timeout << endl;

						}
						else if (inputChar == 'a')
						{
					    long roiLength = IDDevice_getROIInfoLength(deviceHandle);

						std::cout << "roiLength is :" << roiLength;

						IDROIInfo_C  resRoiInfo =IDDevice_getROIInfo( deviceHandle,  0);

						
							cout << "ROI:" << resRoiInfo.roiIndex << ",codeType:" << (int)(resRoiInfo.codeType) << ",topLeftPoints:" << resRoiInfo.topLeftPoint.x << "," << resRoiInfo.bottomRightPoint.y
								<< ",bottomRigthPoints:" << resRoiInfo.bottomRightPoint.x << "," << resRoiInfo.bottomRightPoint.y << ",codeNum:" << resRoiInfo.codeNum
								<< ",timeout:" << resRoiInfo.timeout << endl;
							
					
						}
						else if (inputChar == 'b')
						{

					OPT_VIEWER_DELROI:
					cout << "请输入要删除的ROI编号：" << endl;
					string selNum;
					int inputIndex = -1;
					std::getline(cin, selNum);
					try {
						inputIndex = std::stoi(selNum);
					}
					catch (const std::invalid_argument& e) {
						std::cerr << "stringToInt invalid string：" << e.what() << std::endl;
						goto OPT_VIEWER_DELROI;
					}
					catch (const std::out_of_range& e) {
						std::cerr << "stringToInt input string outof range：" << e.what() << std::endl;
						goto OPT_VIEWER_DELROI;
					}
					long long ret = IDDevice_DeleteROI(deviceHandle, inputIndex);
					cout << "删除ROI返回值：" << ret << endl;
						}
						else if (inputChar == 'c')
						{
						cout << "请输入要添加的ROI左上角x坐标：" << endl;
						IDROIInfo_C curRoi;
						string pointLocation;
						cin.ignore();
						std::getline(cin, pointLocation);
						curRoi.topLeftPoint.x = std::stod(pointLocation);

						cout << "请输入要添加的ROI左上角y坐标：" << endl;
						std::getline(cin, pointLocation);
						curRoi.topLeftPoint.y = std::stod(pointLocation);

						cout << "请输入要添加的ROI右下角x坐标：" << endl;
						std::getline(cin, pointLocation);
						curRoi.bottomRightPoint.x = std::stod(pointLocation);

						cout << "请输入要添加的ROI右下角y坐标：" << endl;
						std::getline(cin, pointLocation);
						curRoi.bottomRightPoint.y = std::stod(pointLocation);

						cout << "请输入添加的码制,1:QR,2:DM,3:CODE128,4:CODE39" << endl;
						std::getline(cin, pointLocation);
						int codeTypeNum = stoi(pointLocation);
					
						if (codeTypeNum == 1)
						{
							curRoi.codeType = ID_CODETYPE_QRCODE_C;
						}
						else if (codeTypeNum == 2)
						{
							curRoi.codeType = ID_CODETYPE_DATAMATRIX_C;
						}
						else if (codeTypeNum == 3)
						{
							curRoi.codeType = ID_CODETYPE_CODE128_C;
						}
						else if (codeTypeNum == 4)
						{
							curRoi.codeType = ID_CODETYPE_CODE39_C;
						}
						else
						{
							curRoi.codeType = IDCodeType_C::ID_CODETYPE_CODE93_C;
						}
						cout << "添加ROI结果前："<<std::endl;
						long addRet = IDDevice_AddROI(deviceHandle, curRoi);
						cout << "添加ROI结果：" << addRet;
						}
						else if (inputChar == 'd')
						{
						int focusLocation;
						

						long focusRet = IDDevice_GetFocusLocation( deviceHandle, & focusLocation);
						cout << "当前设备焦距：" << focusLocation << ",ret:" << focusRet;
						}
						else if (inputChar == 'e')
						{
						int resd = IDDevice_StartDebugging(deviceHandle);

						std::cout << "resd:" << resd << std::endl;
						int focusLocation;
						int paramIndex =1;
						long autoFocusRet = IDDevice_AutoFocus(deviceHandle, paramIndex, &focusLocation);
						cout << "自动对焦焦距：" << focusLocation << ",ret:" << autoFocusRet;
						}
						else if (inputChar == 'f')
						{
						std::string inputSolution;

						std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // 清除缓冲区

						std::cout << "Please enter  inputSolution: ";
						//std::getline(std::cin, inputSolution);


							string solutionName = "scheme1.xml";
						cout << "inputChar is :" << inputSolution << endl;

						//ret = IDDevice_DeleteSolution(deviceHandle, inputSolution.c_str(), 2000);

						char * solutionData = new char [15645];

						IDDevice_DownLoadSolution( deviceHandle, &solutionData, solutionName.c_str(), 3000);
						std::cout << " ret = " << ret << std::endl;

						std::ofstream outFile("solutionData.xml");
						if (!outFile) {
							std::cerr << "无法打开文件进行写入" << std::endl;
							delete[] solutionData; // 不要忘记释放内存
							return 1;
						}
						outFile.write(solutionData, strlen(solutionData));
						if (!outFile) {
							std::cerr << "写入文件时发生错误" << std::endl;
						}
						else {
							std::cout << "数据成功写入 solutionData.xml" << std::endl;
						}



						outFile.close();

						IDDevice_UploadSolution( deviceHandle, solutionData, "hello.xml", 3000);

						delete[] solutionData;
						//std::cout << " solutionData = " << (*solutionData) << std::endl;


						}
						else if (inputChar == 'g')
						{
						int focusLocation = 52;
						int paramIndex = 0;
						long autoFocusRet = IDDevice_SetFocusLocation( deviceHandle,  paramIndex, focusLocation);
						//long autoFocusRet = IDDevice_AutoFocus(deviceHandle, paramIndex, &focusLocation);
						cout << "设置焦距位置：" << focusLocation << ",ret:" << autoFocusRet;
						}
						else if (inputChar == 'h')
						{
						int resd =  IDDevice_StartDebugging(deviceHandle);

						std::cout << "resd:" << resd << std::endl;
						int focusLocation = 1000;
						int paramIndex = 0;
						long autoFocusRet = IDDevice_SetExposure(deviceHandle, paramIndex, focusLocation);
						//long autoFocusRet = IDDevice_AutoFocus(deviceHandle, paramIndex, &focusLocation);
						cout << "设置曝光：" << focusLocation << ",ret:" << autoFocusRet;
						double getExp;
						int getres =  IDDevice_GetExposure(deviceHandle, &getExp);
						cout << "获取曝光：" << getExp << ",ret:" << getres;
						IDDevice_DownLoadCurrentSolution(deviceHandle);
						}
						else if (inputChar == 'i')
						{
						double focusLocation = 3.2000;
						int paramIndex = 0;
						long autoFocusRet = IDDevice_SetGain(deviceHandle, paramIndex, focusLocation);
						//long autoFocusRet = IDDevice_AutoFocus(deviceHandle, paramIndex, &focusLocation);
						cout << "设置增益：" << focusLocation << ",ret:" << autoFocusRet << endl;
						}
						else if (inputChar == 'j')
						{
						double focusLocation = 1.40;
						int paramIndex = 0;
						long autoFocusRet = IDDevice_SetGamma(deviceHandle, paramIndex, focusLocation);

						//long autoFocusRet = IDDevice_AutoFocus(deviceHandle, paramIndex, &focusLocation);
						cout << "设置伽马值：" << focusLocation << ",ret:" << autoFocusRet << endl;
						long reg = IDDevice_DownLoadCurrentSolution(deviceHandle);
						cout << "设置regreg：" << reg << ",ret:" << reg << endl;
						}
						else if (inputChar == 'k')
						{
						int focusLocation = 88;
						int paramIndex = 0;
						long autoFocusRet = IDDevice_SetIlluminate(deviceHandle, paramIndex,1, focusLocation);
						//long autoFocusRet = IDDevice_AutoFocus(deviceHandle, paramIndex, &focusLocation);
						cout << "设置光源：" << focusLocation << ",ret:" << autoFocusRet << endl;
						}
						else if (inputChar == 'l')
						{
						int focusLocation = 88;
						int paramIndex = 0;
						long autoFocusRet = IDDevice_SetIlluminateEnable(deviceHandle, paramIndex, 1, false);
						//long autoFocusRet = IDDevice_AutoFocus(deviceHandle, paramIndex, &focusLocation);
						cout << "设置通道使能：" << focusLocation << ",ret:" << autoFocusRet << endl;
						}
						else if (inputChar == 'm')
						{
						
						IDImageHandle scImg;
						 long imgrst = IDImage_Init(&scImg);
						 std::cout << imgrst << std::endl;
						std::cout << &scImg << std::endl;
						long autoFocusRet = IDDevice_CaptureImage( deviceHandle, scImg);
						std::string filePath = "D:/";
						cout << "抓图：" << &scImg << ",ret:" << autoFocusRet;
						string saveImagePath = filePath.append("img_").append(".bmp");
						long saveImgRes = IDImage_SaveImage(scImg, filePath.c_str(),1);
						std::cout << "saveImgRes:"<< saveImgRes << std::endl;
						}
						else if (inputChar == 'n')
						{
							long reg = IDDevice_DownLoadCurrentSolution(deviceHandle);
							cout << "DownLoadCurrentSolutionret:" << reg << std::endl;
						}
						else if (inputChar == 'o')
						{
						std::cout << "ooooo" << std::endl;
						//IDDMCodeParam_C testdm =  createID_DMCODE_PARAM();
						IDCodeParamHandle  dmcode = IDCodeParam_Create();
						ID_DMCODE_PARAM_C* dmcodeData =  IDCodeParam_GetDMCodeParam(dmcode);

						std::cout << dmcodeData->timeOut << std::endl;
						std::cout << dmcodeData->codeNum << std::endl;
						dmcodeData->timeOut = 700;
						 IDCodeParam_SetDMCodeParam(dmcode,dmcodeData);
						 IDDevice_DownLoadCurrentSolution(deviceHandle);
						 ID_DMCODE_PARAM_C* dmcodeData2 = IDCodeParam_GetDMCodeParam(dmcode);

						 std::cout << dmcodeData2->timeOut << std::endl;
						 std::cout << dmcodeData2->codeNum << std::endl;

						}
						else if (inputChar == 'p')
						{
							std::cout << "ooooo" << std::endl;


							IDFilterInfo_C filterInfo;
							filterInfo = createIDFilterInfo_C();
							IDFilterRules_C filterRules;
							filterRules = createIDFilterRules_C();
							IDDataConfig_C dataConfig;
							dataConfig = createIDDataConfig_C();
							long reaall = IDDevice_GetDataconfigAllParams(deviceHandle, filterInfo, filterRules, dataConfig);
							std::cout << reaall << std::endl;
							
						}

						else if (inputChar == 'q')
						{
							std::cout << "ooooo" << std::endl;
							IDSolutionImage_C iDSolutionImage;
							long resultSolutionImage = IDDevice_GetSolutionImage(deviceHandle, &iDSolutionImage);
							std::cout << "resultSolutionImage："  << resultSolutionImage  <<std::endl;


							int length = iDSolutionImage.IDSolutionImageParamsLength;
							std::cout << "length：" << length << std::endl;


						}
							
						else
						{
						
							IDDevice_Close( deviceHandle);
							IDVIEWER_UnInit_(deviceList);
							cout << "device is closed" << endl;
							break;
					
						}
					}
				}
				else
				{
					cout << "open device failed." << endl;
				}
			}
		}
		break;
		case 'b':
		{
			cout << "请输入新的IP:" << endl;
			std::cin.ignore();
			string newIP;
			std::getline(std::cin, newIP);
			long setIPRet = IDVIEWER_SetIP_(info, newIP.c_str(), (info->cameraNetMask), (info->cameraGateWay), true);
			cout << "Set IP result:" << setIPRet << endl;
			goto OP_VIEWER;
		}
		break;
		case 'c':
		{
			goto OP_VIEWER;
		}
		case 'q':
		{
		}
		break;
		default:
			break;
		}
	}

	}




