#ifndef IDVIEWERCDEFINES_H
#define IDVIEWERDCEFINES_H
#pragma once

#ifdef WIN32
#ifdef _ID_VIEWER_
#define ID_VIEWER_API     __declspec(dllexport)
#else
#define ID_VIEWER_API     __declspec(dllimport)
#endif
#else
#ifdef _ID_VIEWER_
#define ID_VIEWER_API     ___attribute__((visibility("default")))
#else
#define ID_VIEWER_API     __attribute__((visibility("default")))
#endif
#endif


/**********************************回调消息ID*************************************************************/
#define ID_MSG_DEVICE_CONNECTION_ESTABLISHED									1
#define ID_MSG_DEVICE_CONNECTION_CLOSED											2

/**********************************返回值对应错误码*******************************************************/
#define ID_OK                                                                                   0       		//成功
#define ID_ERROR_ALREADY_INIT															146000010				//已经初始化
#define ID_ERROR_NOT_INIT																146000011				//未初始化
#define ID_ERROR_CREATE_DEVICE_INFO_NOT_EXSIST											146000012				//当前创建设备不存在
#define ID_ERROR_SET_IP_DEVICE_ALREADY_CREATED											146000013				//当前设置IP设备已经创建
#define ID_ERROR_DEVICE_HAVE_OPENED														146000014				//设备已经打开
#define ID_ERROR_OPEN_DEVICE_CONNECT_PARAMS_ERROR										146000015				//打开设备连接参数错误
#define ID_ERROR_OPEN_DEVICE_CONNECT_IS_CREATE											146000016				//打开设备连接已经创建
#define ID_ERROR_OPEN_DEVICE_CONNECT_SOCKET_FAILED										146000017				//打开设备连接建立失败
#define ID_ERROR_OPEN_DEVICE_CONNECT_FAILED												146000018				//打开设备连接失败
#define ID_ERROR_DEVICE_NOT_OPEN														146000019				//设备未打开
#define ID_ERROR_DEVICE_IS_RUNNING														146000020				//设备已经在运行模式
#define ID_ERROR_DEVICE_IS_DEBUGGING													146000021				//设备已经在调试模式
#define ID_ERROR_DEVICE_QUERY_HARDWARE_INFO_FAILED										146000022				//获取设备硬件信息失败
#define ID_ERROR_OPEN_DEVICE_CREATE_DATA_RECEIVED_FAILED								146000023				//打开设备接收数据服务创建失败
#define ID_ERROR_OPEN_DEVICE_SOLUTION_MANAGER_CONNECTION_FAILED							146000024				//打开设备时连接方案管理工具失败
#define ID_ERROR_SOLUTION_MANAGER_TIMEOUT												146000025				//方案管理类超时
#define ID_ERROR_SOLUTION_MANAGER_CAN_NOT_DELETE_CURRENT_SOLUTION						146000026				//不能删除当前方案
#define ID_ERROR_SOLUTION_MANAGER_CURRENT_SOLUTION_NOT_EXISTED							146000027				//当前方案不存在
#define ID_ERROR_SET_IP_ADDRESS_INVALID													146000028				//设置IP地址不合法
#define ID_ERROR_SET_IP_MASK_INVALID													146000029				//设置子网掩码地址不合法
#define ID_ERROR_SET_IP_GATEWAY_INVALID													146000030				//设置网关地址不合法
#define ID_ERROR_SET_IP_ADDRESS_GATEWAY_NOT_IN_SAME_SUBNET								146000031				//设置的IP地址和网关不在同一网段
#define ID_ERROR_SET_IP_ADDRESS_ALREADY_EXISTED											146000032				//设置的IP已经存在
#define ID_ERROR_SOLUTION_MANAGER_SOLUTION_NAME_INVALID									146000033				//方案名称非法,不能包含<>:\"/\\|?*




/*******************************************************************************************************/

//图像类型枚举,图像位深
typedef enum ID_IMAGE_TYPE_C
{
	ID_IMAGE_8U_C = 0,			// 8位无符号类型
	ID_IMAGE_8S_C,				// 8位有符号类型
	ID_IMAGE_16U_C,				// 16位无符号类型
	ID_IMAGE_16S_C,				// 16位有符号类型
	ID_IMAGE_32S_C,				// 32位有符号类型
	ID_IMAGE_32F_C,				// 32位浮点类型
	ID_IMAGE_64F_C,				// 64位浮点类型
}IDImageType_C;

//条码类型枚举
typedef enum ID_CODE_TYPE_C
{
	ID_CODETYPE_UNKNOWN_C = 0x0,
	ID_CODETYPE_CODE39_C = 0x1,
	ID_CODETYPE_CODE128_C = 0x2,
	ID_CODETYPE_EAN8_C = 0x4,
	ID_CODETYPE_EAN13_C = 0x8,
	ID_CODETYPE_UPC_A_C = 0x10,
	ID_CODETYPE_UPC_E_C = 0x20,
	ID_CODETYPE_CODE93_C = 0x40,
	ID_CODETYPE_ITF_C = 0x80,
	ID_CODETYPE_GS1_128_C = 0x100,
	ID_CODETYPE_GS1_DATABAR_EXPANDED_C = 0x200,
	ID_CODETYPE_GS1_DATABAR_C = 0x400,
	ID_CODETYPE_GS1_DATABAR_STACKED_C = 0x600,
	ID_CODETYPE_GS1_DATABAR_EXPANDED_STACKED_C = 0x800,
	ID_CODETYPE_GS1_DATABAR_LINITED_C = 0x1000,
	ID_CODETYPE_PHARMACODE_C = 0x2000,
	ID_CODETYPE_MSI_C = 0x4000,
	ID_CODETYPE_PLESSEY_C = 0x8000,
	ID_CODETYPE_CODEBAR_C = 0x10000,
	ID_CODETYPE_INT2OF5_C = 0x20000,
	ID_CODETYPE_STD2OF5_C = 0x40000,
	ID_CODETYPE_MTX2OF5_C = 0x80000,
	ID_CODETYPE_DATAMATRIX_C = 0x04000000,
	ID_CODETYPE_QRCODE_C = 0x08000000,
	ID_CODETYPE_PDF417_C = 0x010000000,
	ID_CODETYPE_MICROQR_C = 0x020000000,
	ID_CODETYPE_AZTEC_C = 0x040000000,
	ID_CODETYPE_VERICODE_C = 0x080000000
}
IDCodeType_C;


/************************************************结构体定义*********************************************************/
#pragma pack( push, temp, 1 )

//设备信息结构体

typedef struct ID_DEVICE_INFO_C {

	char networkIP[20];  // 适配器IP
	char networkMask[256];  // 适配器子网掩码
	char networkGateway[256];  // 适配器网关
	char networkAdapterFriendName[256];  // 网络适配器友好名称
	char networkMac[256];  // 适配器Mac地址
	char cameraIP[20];  // 相机IP
	char cameraNetMask[256];  // 相机子网掩码
	char cameraGateWay[256];  // 相机网关
	char cameraMac[256];  // 相机Mac地址
	char cameraSN[256];  // 相机SN码
	char cameraModel[256];  // 相机型号
	char cameraManufucturer[256];  // 相机制造商
	char cameraSoftwareVersion[256];  // 相机软件版本
	char cameraFirmwareVersion[256];  // 相机固件版本
	char cameraAlias[256];  // 相机别名
	char cameraType[256];  // 相机类型(IDD1、IDB1、IDE1、IDF1等)
}IDDeviceInfo_C;


//硬件信息通用节点结构体
typedef struct ID_NODE_PARAM_C
{
	float maxValue;
	float minValue;
	float value;
	int type;

}
IDNodeParam_C;

IDNodeParam_C createIDNodeParam_C() {
	IDNodeParam_C param;
	param.maxValue = 0;
	param.minValue = 0;
	param.value = 0;
	param.type = 0;
	return param;
}


//硬件信息结构体
typedef struct ID_DEVICE_HARDWARE_PARAMS_C
{
	int imageWidth;
	int imageHight;
	IDNodeParam_C exposureStep;
	IDNodeParam_C exposure;
	IDNodeParam_C gamma;
	IDNodeParam_C gain;
	IDNodeParam_C illuminanatInerval;

	IDNodeParam_C focusingLocation;
	IDNodeParam_C DICount;
	IDNodeParam_C DOCount;
	IDNodeParam_C isOpenSightingDevice;

	//ID_DEVICE_HARDWARE_PARAMS_C()
	//{
	//	imageWidth = 0;
	//	imageHight = 0;
	//	exposureStep = IDNodeParam_C();
	//	exposure = IDNodeParam_C();
	//	gamma = IDNodeParam_C();
	//	gain = IDNodeParam_C();
	//	illuminanatInerval = IDNodeParam_C();

	//	focusingLocation = IDNodeParam_C();
	//	DICount = IDNodeParam_C();
	//	DOCount = IDNodeParam_C();
	//	isOpenSightingDevice = IDNodeParam_C();
	//}
}
IDDeviceHarewareParams_C;

IDDeviceHarewareParams_C createID_DEVICE_HARDWARE_PARAMS_C()
{
	IDDeviceHarewareParams_C HarewareParams;
	HarewareParams.imageWidth = 0;
	HarewareParams.imageHight = 0;
	HarewareParams.exposureStep = createIDNodeParam_C();
	HarewareParams.exposure = createIDNodeParam_C();
	HarewareParams.gamma = createIDNodeParam_C();
	HarewareParams.gain = createIDNodeParam_C();
	HarewareParams.illuminanatInerval = createIDNodeParam_C();

	HarewareParams.focusingLocation = createIDNodeParam_C();
	HarewareParams.DICount = createIDNodeParam_C();
	HarewareParams.DOCount = createIDNodeParam_C();
	HarewareParams.isOpenSightingDevice = createIDNodeParam_C();

	return HarewareParams;

}

//点类型结构体
typedef struct ID_POINT_C
{
	double x;
	double y;
}
IDPoint_C;
//质量评估输出结果
//ISO IEC 15416-2016
typedef struct ID_QUALITY_15416_C
{
	float overallQuality;
	float decode;
	float edgeDetermination;
	float symbolContrast;
	float minReflectance;
	float minEdgeContrast;
	float modulation;
	float quietZone;
	float decodability;
	float defects;
}
IDQuality15416_C;

//ISO_IEC15415-2011 QR
typedef struct ID_QUALITY_QR_15415_C
{
	float overallQuality;
	float decode;
	float symbolContrast;
	float fixedPatternDamage;
	float modulation;
	float reflectanceMargin;
	float unusedErrCorrection;
	float axialNonuniformity;
	float gridNonuniformity;
	float formatInformation;
	float versionInformation;
	float contrastUniformity;
	float printGrowth;
	float aperture;
}
IDQualityQR15415_C;

//DM 15415码质量
typedef struct ID_QUALITY_DM_15415_C
{
	float overallQuality;
	float decode;
	float symbolContrast;
	float fixedPatternDamage;
	float modulation;
	float reflectanceMargin;
	float unusedErrCorrection;
	float axialNonuniformity;
	float gridNonuniformity;
	float contrastUniformity;
	float printGrowth;
	float aperture;
}
IDQualityDM15415_C;

//ISO IEC TR 29158-2011(AIM-DPM-1-2006)
typedef struct ID_QUALITY_DM_29158_C
{
	float overallQuality;
	float decode;
	float cellContrast;
	float cellModulation;
	float reflectanceMargin;
	float fixedPatternDamage;
	float axialNonuniformity;
	float gridNonuniformity;
	float unusedErrCorrection;
	float contrastUniformity;
	float meanLight;
	float printGrowth;
	float aperture;
}
IDQualityDM29518_C;
//QR 29158结构体
typedef struct ID_QUALITY_QR_29158_C
{
	float overallQuality;
	float decode;
	float cellContrast;
	float cellModulation;
	float fixedPatternDamage;
	float reflectanceMargin;
	float unusedErrCorrection;
	float axialNonuniformity;
	float gridNonuniformity;
	float formatInformation;
	float versionInformation;
	float contrastUniformity;
	float meanLight;
	float printGrowth;
	float aperture;
}
IDQualityQR29518_C;

typedef struct ID_QUALITY_PDF417_15415_C
{
	float overallQuality;
	float decode;
	float symbolContrast;
	float fixPattern;
	float modulation;
	float unusedErrCorrection;
	float axialNonuniformity;
	float gridNonuniformity;
	float startStopPattern;
	float codewordYield;
	float defects;
	float aperture;
}
IDQualityPDF417_15415_C;


//当前解码结果信息
typedef struct ID_DECODE_INFO_C
{
	bool decodeStatus;									//解码结果状态OK/NG
	float runtime;										//解码耗时
	unsigned int hardParamIndex;
	unsigned int successCount;							//解码成功数
	unsigned int failedCount;							//解码失败数
	unsigned int decodeCount;							//总解码数
	double decodeRate;									//解码率
	unsigned int IDDecodeROIInfoLength;                 //ROI解码信息数组的长度
}
IDDecodeInfo_C;

//当前ROI解码结果
typedef struct ID_DECODE_ROI_INFO_C {
	int roiIndex;										//ROI编号
	int decodeReusltLength;

}
IDDecodeROIInfo_C;

//当前解码结果,当前版本每个解码结果中的集合,只有一个码制有结果
typedef struct ID_DECODE_RESULT_C {
	int conbination;									//
	int dmResultsLength;

	int qrResultsLength;

	int pdf417ResultsLength;

	int barcodeResultsLength;

}
IDDecodeResult_C;

//DM解码结果
typedef struct ID_DM_CODE_RESULT_C {
	bool state;										//当前结果解码状态
//	IDCodeType codeType;
	char subType[256];									//子类型
	char codeString[256];								//解码结果	
	char polarity[256];								//极性
	char shape[256];									//样式
	char mirror[256];									//镜像
	int contrast;									//对比度
	float moduleSize;
	float orientation;

	//IDQualityDM15415 quality15415;
	//IDQualityDM29518 quality29158;
}
IDDMCodeResult_C;


//QR解码结果
typedef struct ID_QR_CODE_RESULT_C {
	bool state;										//当前结果解码状态
	//IDCodeType codeType;							//条码类型
	char  codeString[256];								//解码结果
	char subType[256];
	char polarity[256];
	char errorLevel[256];
	char mirror[256];									//镜像
	char version[256];									//版本信息
	int contrast;
	float moduleSize;
	float orientation;								//角度

	//IDQualityQR15415 quality15415;
	//IDQualityQR29518 quality29158;
}
IDQRCodeResult_C;



//PDF417解码结果
typedef struct ID_PDF417_CODE_RESULT_C {
	bool state;										//当前结果解码状态
	//IDCodeType codeType;							//条码类型
	char  codeString[256];								//解码结果	
	char subType[256];									//子类型
	char polarity[256];								//极性
	char mirror[256];									//镜像
	int symbolRows;
	int	symbolCols;
	int	errorLevel;
	int contrast;
	float moduleHeight;
	float pixelPerModule;							//moduleWidth
	float  moduleRatio;
	float orientation;								//角度

	//IDQualityPDF417_15415 quality15415;
}
IDPDF417CodeResult_C;

//barcode解码结果
typedef struct ID_BARCODE_RESULT_C {
	//IDCodeType codeType;
	bool state;										//当前结果解码状态
	char  codeString[256];								//解码结果
	float orientation;								//角度
	float pixelPerModule;

	//IDQuality15416 quality15416;					//码质量
}
IDBarCodeResult_C;
// 定义字符串列表结构体 
typedef struct {
	char** items;   // 字符串数组指针
	size_t size;     // 当前字符串数量
	size_t capacity; // 数组容量
} StringList;

#pragma pack( pop, temp )
/************************************************************************************************************/


#endif //IDVIEWERDEFINES_H
