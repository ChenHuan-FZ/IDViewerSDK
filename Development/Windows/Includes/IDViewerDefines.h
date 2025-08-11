#ifndef IDVIEWERDEFINES_H
#define IDVIEWERDEFINES_H
#pragma once

#ifdef WIN32
#ifdef _ID_VIEWER_
#define ID_VIEWER_API     __declspec(dllexport)
#else
#define ID_VIEWER_API     __declspec(dllimport)
#endif
#else
#ifdef _ID_VIEWER_
#define ID_VIEWER_API
#else
#define ID_VIEWER_API     __attribute__((visibility("default")))
#endif

#  endif

#include <string>
#include <list>
#include <vector>
#include <map>
#include <set>

using namespace std;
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
#define ID_ERROR_SET_PARAMS_CAN_NOT_WHEN_RUNNING										146000034				//运行中不能设置该参数
#define ID_ERROR_SET_PARAMS_ROI_NOT_EXISTED												146000035				//设置的ROI不存在
#define ID_ERROR_DEBUG_RESPONSE_TYPE_ERROR												146000036				//调试反馈信息类型不匹配
#define ID_ERROR_DEVICE_TYPE_NO_SUCH_FUNCTION											146000037				//当前设备类型没有该功能
#define ID_ERROR_DEBUG_GET_FOCUS_FAILED													146000038				//获取焦距失败
#define ID_ERROR_DEBUG_AUTO_FOCUS_FAILED												146000039				//自动对焦失败
#define ID_ERROR_SOLUTION_LOAD_CONTENT_ERROR											146000040				//方案内容解析失败
#define ID_ERROR_SOLUTION_PARAMS_INDEX_ERROR											146000041				//参数组错误
#define ID_ERROR_SOLUTION_ILLUMINAN_INDEX_ERROR											146000042				//光源通道错误
#define ID_ERROR_SOLUTION_ILLUMINAN_BRIGHTNESS_VALUE_ERROR								146000043				//光源通道亮度错误
#define ID_ERROR_SOLUTION_DOWNLOAD_ERROR												146000044				//当前方案下载失败
#define ID_ERROR_IMAGE_CAPTURE_TIMEOUT                                                  146000045               //抓图超时
#define ID_ERROR_ROI_ADD_LIMIT_REACHED												    146000046               //ROI添加上限已达到
#define ID_ERROR_SET_PARAMS_CODETYPE_NOT_EXISTED										146000047				//删除的码制不存在
#define ID_ERROR_DEVICE_NOT_IN_FREE_ACQUISITION_MODE									146000048				//相机未处于自由采集模式
#define ID_ERROR_SET_PARAMS_OCR_NOT_EXISTED												146000049				//删除的OCR不存在
#define ID_ERROR_CONFIG_LOAD_CONTENT_ERROR									     		146000050				//配置内容解析失败
#define ID_ERROR_CONFIG_ITEM_NOT_EXISTED									     		146000051				//配置项不存在
#define ID_ERROR_CONFIG_ITEM_SET_FAILED                                                 146000052               //配置项设置失败
#define ID_ERROR_CONFIG_ITEM_GET_FAILED                                                 146000053               //配置项获取失败
#define ID_ERROR_DO_ADD_LIMIT_RECHED                                                    146000054               //DO添加上限已达到
#define ID_ERROR_TRIGGER_SOURCE_NO_EXISTED                                              146000055               //触发源不存在
#define ID_ERROR_PARAM_NO_FOUND                                                         146000056               //参数不存在
#define ID_ERROR_PARAM_POSITION_INVALID                                                 146000057               //参数坐标异常
#define ID_ERROR_SET_PARAMS_CAN_NOT_WHEN_DEBUGING										146000058				//调试中不能设置该参数
#define ID_ERROR_DI_ADD_LIMIT_RECHED                                                    146000059               //DI添加上限已达到
#define ID_ERROR_CANNOT_DISABLE_LAST_ENABLED_PARAMS_GROUP                               146000060               //不能禁用最后一个已启用的参数组
#define ID_ERROR_DEVICE_NOT_DEBUGGING													146000061		        //当前设备未处于调试模式
#define ID_ERROR_ENVIRONMENT_VARIABLE_EXISTS                                            146000062               //环境变量已存在
#define ID_ERROR_ENVIRONMENT_VARIABLE_NOT_FOUND                                         146000063               //环境变量不存在
#define ID_ERROR_INVALID_PARAM                                                          146000064               //参数值异常

/*******************************************************************************************************/

//图像类型枚举,图像位深
typedef enum ID_IMAGE_TYPE
{
	ID_IMAGE_8U = 0,			// 8位无符号类型
	ID_IMAGE_8S,				// 8位有符号类型
	ID_IMAGE_16U,				// 16位无符号类型
	ID_IMAGE_16S,				// 16位有符号类型
	ID_IMAGE_32S,				// 32位有符号类型
	ID_IMAGE_32F,				// 32位浮点类型
	ID_IMAGE_64F,				// 64位浮点类型
}IDImageType;

/*
*码质量等级模式
*/
typedef enum ID_CODE_QUALITY_MODE
{
	ID_CODE_QUALITY_MODE_STANDARD = 0,     //标准模式
	ID_CODE_QUALITY_MODE_CUSTOM = 1        //自定义模式
} IDCodeQualityMode;

/*
*设备采集模式
*/
typedef enum ID_ACQUISITION_MODE
{
	ID_FREE_ACQUISITION_MODE = 0x0,			//设备自动连续采集图像的模式
	ID_TRIGGERED_MODE = 0x1,				//需要外部触发信号才采集图像的模式
} IDAcquisitionMode;

// 条码类别
typedef enum ID_CODE_CATEGORY
{
	ID_CATEGORY_UNKNOWN = 0x0,             // 未知类型
	ID_CATEGORY_LINEAR_BARCODE = 0x1,      // 一维条码 (Linear Barcode)
	ID_CATEGORY_QR_CODE = 0x2,             // QR 二维码 (QR Code)
	ID_CATEGORY_MICROQR_CODE = 0x3,        // MicroQR 二维码 (MicroQR)
	ID_CATEGORY_DATAMATRIX_CODE = 0x4,     // Data Matrix 二维码 (Data Matrix Code)
	ID_CATEGORY_STACKED_BARCODE = 0x8      // 堆叠条码 (Stacked Barcode)
} IDCodeCategory;

// 刻印验证码
typedef enum ID_BARCODE_QUALITY : unsigned long long
{
	ID_CODE_QUALITY_DECODE = 0X01,									//可解码性
	ID_CODE_QUALITY_SYMBOLCONTRAST = 0X02,							//字符对比度
	ID_CODE_QUALITY_FIXEDPATTER = 0X04,								//固定模块
	ID_CODE_QUALITY_FIXEDPATTERNDAMAGE = 0X08,						//固定模块损坏
	ID_CODE_QUALITY_MODULATION = 0X10,								//调制
	ID_CODE_QUALITY_REFLECTANCEMARGIN = 0X20,						//反射裕度
	ID_CODE_QUALITY_UNUSEDERRCORRECTION = 0X40,						//未使用纠错码
	ID_CODE_QUALITY_AXIALNONUNIFORMITY = 0X80,						//轴向不均匀性
	ID_CODE_QUALITY_GRIDNONUNIFORMITY = 0X100,						//网格不均匀性
	ID_CODE_QUALITY_FORMATINFORMATION = 0X200,						//格式信息
	ID_CODE_QUALITY_VERSIONINFORMATION = 0X400,						//版本信息
	ID_CODE_QUALITY_STARTSTOPPATTERN = 0X800,						//起始模式
	ID_CODE_QUALITY_CODEWORDYIELD = 0X1000,							//
	ID_CODE_QUALITY_DEFECTS = 0X2000,								//缺陷
	ID_CODE_QUALITY_CELLCONTRAST = 0X4000,							//单元对比度
	ID_CODE_QUALITY_CELLMODULATION = 0X8000,						//单元调
	ID_CODE_QUALITY_QUIETZONE = 0X10000,							//静区
	ID_CODE_QUALITY_ANGULARDISTORTION = 0X20000,					//角变形
	ID_CODE_QUALITY_MODULEFILL = 0X40000,							//模型文件
	ID_CODE_QUALITY_CONTRASTUNIFORMITY = 0X80000,					//对比度均匀性
	ID_CODE_QUALITY_EDGEDETERMINATION = 0X100000,					//边缘裁定
	ID_CODE_QUALITY_MINREFLECTANCE = 0X200000,						//最小反射率
	ID_CODE_QUALITY_MINEDGECONTRAST = 0X400000,						//最小边缘对比度
	ID_CODE_QUALITY_DECODABILITY = 0X800000,						//解码容错度
	ID_CODE_QUALITY_PRINTGROWTHVERTICAL = 0X1000000,				//垂直打印增长
	ID_CODE_QUALITY_PRINTGROWTHHORIZONTAL = 0X2000000,				//水平打印增长
	ID_CODE_QUALITY_SIGNALTONOISERATIO = 0X4000000,					//信噪比
	ID_CODE_QUALITY_HORIZONTALMARKGROWTH = 0X8000000,				//水平刻印延伸
	ID_CODE_QUALITY_VERTICALMARKGROWTH = 0X10000000,				//垂直刻印延伸
	ID_CODE_QUALITY_CELLWIDTH = 0X20000000,							//平均单元宽度
	ID_CODE_QUALITY_CELLHEIGHT = 0X40000000,						//平均单元高度
	ID_CODE_QUALITY_HORIZONTALMARKMOVE = 0X80000000,				//水平偏移
	ID_CODE_QUALITY_VERTICALMARKMOVE = 0X100000000,					//垂直偏移
	ID_CODE_QUALITY_CELLDEFECTS = 0X200000000,						//单元欠缺
	ID_CODE_QUALITY_FINDERPATTERNDEFECTS = 0X400000000				//定位图形受损
} IDBarCodeQuality;


//条码类型枚举
typedef enum ID_CODE_TYPE : unsigned long long
{
	ID_CODETYPE_UNKNOWN = 0x0,
	ID_CODETYPE_CODE39 = 0x1,
	ID_CODETYPE_CODE128 = 0x2,
	ID_CODETYPE_EAN8 = 0x4,
	ID_CODETYPE_EAN13 = 0x8,
	ID_CODETYPE_UPC_A = 0x10,
	ID_CODETYPE_UPC_E = 0x20,
	ID_CODETYPE_CODE93 = 0x40,
	ID_CODETYPE_ITF = 0x80,
	ID_CODETYPE_GS1_128 = 0x100,
	ID_CODETYPE_GS1_DATABAR_EXPANDED = 0x200,
	ID_CODETYPE_GS1_DATABAR = 0x400,
	ID_CODETYPE_GS1_DATABAR_STACKED = 0x600,
	ID_CODETYPE_GS1_DATABAR_EXPANDED_STACKED = 0x800,
	ID_CODETYPE_GS1_DATABAR_LINITED = 0x1000,
	ID_CODETYPE_PHARMACODE = 0x2000,
	ID_CODETYPE_MSI = 0x4000,
	ID_CODETYPE_PLESSEY = 0x8000,
	ID_CODETYPE_CODEBAR = 0x10000,
	ID_CODETYPE_INT2OF5 = 0x20000,
	ID_CODETYPE_STD2OF5 = 0x40000,
	ID_CODETYPE_MTX2OF5 = 0x80000,
	ID_CODETYPE_DATAMATRIX = 0x04000000,
	ID_CODETYPE_QRCODE = 0x08000000,
	ID_CODETYPE_PDF417 = 0x010000000,
	ID_CODETYPE_MICROQR = 0x020000000,
	ID_CODETYPE_AZTEC = 0x040000000,
	ID_CODETYPE_VERICODE = 0x080000000,
	ID_CODETYPE_OCR = 0x800000000
}
IDCodeType;

typedef enum ID_GENEAL_PARAMS_TYPE
{
	GP_UNDEFINED = 0,
	GP_NUM,
	GP_STRING,
	GP_BOOL,
	GP_POINT,
	GP_NUM_ARRAY,
	GP_STRING_ARRAY,
	GP_BOOL_ARRAY,
	GP_POINT_ARRAY,
	GP_UCHAR,
	GP_FLOAT,
	GP_USHORT,
	GP_UINT,
	GP_ULONG,
	GP_SHORT,
	GP_INT,
	GP_FLAGS,
	GP_LONG
}IDGeneralParamsType;

/*
*触发源
*/
typedef enum ENUM_ID_TRIGGER_SOURCE
{
	ID_TRIGGER_SOURCE_SOFT = 0,										//软触发
	ID_TRIGGER_SOURCE_AUTO,											//自动触发
	ID_TRIGGER_SOURCE_TCP_SERVER,									//tcp服务器触发
	ID_TRIGGER_SOURCE_TCP_CLIENT,									//tcp客户端触发
	ID_TRIGGER_SOURCE_UDP,											//UDP触发
	ID_TRIGGER_SOURCE_SERIAL_PORT,									//串口触发
	ID_TRIGGER_SOURCE_MODBUS,										//modbus触发
	ID_TRIGGER_SOURCE_EIP,											//EIP触发
	ID_TRIGGER_SOURCE_PROFINET,										//profinet触发
	ID_TRIGGER_SOURCE_FINS,											//Fins协议触发
	ID_TRIGGER_SOURCE_MC,											//MC触发
	ID_TRIGGER_SOURCE_ETHERCAT,										//Ethercat
	ID_TRIGGER_SOURCE_NETWORKING,									//组网触发
	ID_TRIGGER_SOURCE_HARDWARE,										//硬件触发
	ID_TRIGGER_SOURCE_SENSING										//感应模式
}
IDTriggerSource;

/*
*触发模式
*/
typedef enum ENUM_ID_TRIGGER_MODEL
{
	ID_TRIGGER_HOLD_MODEL_SINGLE_FRAME = 0,							//单帧触发
	ID_TRIGGER_HOLD_MODEL_MULTI_FRAME,								//多帧触发
	ID_TRIGGER_HOLD_MODEL_HOLD,										//触发保持
	ID_TRIGGER_HOLD_MODEL_READ_SUCCESS								//读取成功输出
}
IDTriggerModel;

/*
*硬件触发极性
*/
typedef enum ENUM_ID_HARDWARE_TRRIGER_POLARITY
{
	ID_HARDWARE_TRRIGER_LOW_LEVEL = 0,								//低电平
	ID_HARDWARE_TRRIGER_HIGH_LEVEL,									//高电平
	ID_HARDWARE_TRRIGER_RISING_EDEG,								//上升沿
	ID_HARDWARE_TRRIGER_FALLING_EDEG								//下降沿
}
IDTriggerPolarity;

/*
*信号持续条件
*/
typedef enum ENUM_ID_TRIGGER_SIGNAL_HOLD_CONDITION
{
	ID_TRIGGER_HOLD_CONDITION_TIMES = 0,							//时间
	ID_TRIGGER_HOLD_CONDITION_FRAMES,								//采集帧数
}
IDTriggerSignalHoldCondition;

/*
*串口波特率
*/
typedef enum ENUM_ID_BAUD
{
	ID_BAUD_CBR_110 = 0,
	ID_BAUD_CBR_300,
	ID_BAUD_CBR_600,
	ID_BAUD_CBR_1200,
	ID_BAUD_CBR_2400,
	ID_BAUD_CBR_4800,
	ID_BAUD_CBR_9600,
	ID_BAUD_CBR_14400,
	ID_BAUD_CBR_19200,
	ID_BAUD_CBR_38400,
	ID_BAUD_CBR_56000,
	ID_BAUD_CBR_57600,
	ID_BAUD_CBR_115200,
	ID_BAUD_CBR_128000,
	ID_BAUD_CBR_256000
}
IDBaud;

/*
*串口校验位
*/
typedef enum  ENUM_ID_PARITY
{
	ID_PARITY_NONE = 0,												//无
	ID_PARITY_ODD,													//奇校验
	ID_PARITY_EVEN													//偶校验
}
IDParity;

/*
*串口数据位
*/
typedef enum ENUM_ID_DATABITS
{
	ID_DATABITS_5BIT = 0,
	ID_DATABITS_6BIT,
	ID_DATABITS_7BIT,
	ID_DATABITS_8BIT
}
IDDatabits;

/*
*串口停止位
*/
typedef enum ENUM_ID_STOPBITS
{
	ID_STOPBITS_ONE = 0,												//1
	ID_STOPBITS_TWO = 2													//2
}
IDStopbits;

/*
*IO事件源
*/
typedef enum ENUM_ID_DO_EVENT_SOURCE 
{
	EVENT_SOURCE_OFF = 0,                // 无
	EVENT_SOURCE_ACQUISITION_START,      // 采图开始
	EVENT_SOURCE_ACQUISITION_STOP,       // 采图结束
	EVENT_SOURCE_EXPOSURE_START,         // 曝光开始
	EVENT_SOURCE_NOCODE_READ,            // 解码 NG 时
	EVENT_SOURCE_READ_SUCCESS,           // 解码 OK 时
	EVENT_SOURCE_CONDITION_SELECTED,     // 条件选择
	EVENT_SOURCE_DATA_COMPARE_SUCCESS,   // 数据对比成功
	EVENT_SOURCE_DATA_COMPARE_FAIL       // 数据对比失败
}
IDDoEventSource;

typedef enum ENUM_ID_DI_INPUT_SOURCE
{
	INPUT_SOURCE_TRIGGER = 0,         // 触发模式
	INPUT_SOURCE_PRESET_COMPARE = 1,  // 对比预设输入模式
	INPUT_SOURCE_DISABLE = 2	      // 禁用
}
IDDiInputSource;

/*
*图像格式
*/
typedef enum ENUM_ID_IMAGE_FORMAT
{
	ID_IMAGE_FORMAT_JPG = 0,
	ID_IMAGE_FORMAT_PNG,
	ID_IMAGE_FORMAT_BMP,
	ID_IMAGE_FORMAT_RANDERING_JPG,									//渲染图JPG
	ID_IMAGE_FORMAT_RANDERING_PNG,									//渲染图PNG
	ID_IMAGE_FORMAT_RANDERING_BMP									//渲染图GMP
}
IDImageFormat;

/*
*modbus角色
*/
typedef enum ENUM_ID_MODBUS_ROLE
{
	ID_MODBUS_ROLE_MASTER = 0,
	ID_MODBUS_ROLE_SLAVE
}
IDModbusRole;

/*
*modbus连接类型
*/
typedef enum ENUM_ID_MODBUS_CONNECTION_TYPE
{
	ID_MODBUS_CONNECTION_TCP = 0,
	ID_MODBUS_CONNECTION_COM_RTU
}
IDModbusConnectionType;


/*
*modbus功能模块
*/
typedef enum ENUM_ID_MODBUS_FUNCTION
{
	ID_MODBUS_FUNCTION_COILS = 2,										//线圈
	ID_MODBUS_FUNCTION_HOLDING_REGISTERS = 4							//保持寄存器	
}
IDModbusFunction;


typedef enum ENUM_ID_FTP_SAVE_STRATEGY {
	ID_FTP_SAVE_STRATEGY_ALL = 0,          // 全部帧
	ID_FTP_SAVE_STRATEGY_LATEST,           // 最新帧
	ID_FTP_SAVE_STRATEGY_SPECIFIC_INDEX,   // 指定帧
	ID_FTP_SAVE_STRATEGY_SPECIFIC_RANGE,   // 指定范围
} 
IDFtpSaveStrategy;

typedef enum ENUM_ID_FTP_SEND_MODEL
{
	ID_FTP_SEND_MODEL_NOT = 0,										//不保存
	ID_FTP_SEND_MODEL_ON_NG_TRIGGER,					     		//触发NG保存
	ID_FTP_SEND_MODEL_NG,											//NG保存
	ID_FTP_SEND_MODEL_ALL,											//全保存
	ID_FTP_SEND_MODEL_CONDITION										//指定条件
}
IDFtpSendModel;

typedef enum ENUM_ID_SORT_ORDER
{
	ID_SORT_ORDER_ROI_ASC = 0,         // ROI 升序
	ID_SORT_ORDER_ROI_DESC,            // ROI 降序
	ID_SORT_ORDER_CENTERX_ASC,         // 中心坐标 X 升序
	ID_SORT_ORDER_CENTERX_DESC,        // 中心坐标 X 降序
	ID_SORT_ORDER_CENTERY_ASC,         // 中心坐标 Y 升序
	ID_SORT_ORDER_CENTERY_DESC,        // 中心坐标 Y 降序
	ID_SORT_ORDER_CODEVALUE_ASC,       // 码结果数值升序
	ID_SORT_ORDER_CODEVALUE_DESC       // 码结果数值降序
} 
IDSortOrder;

/*
*HTTP发送方式
*/
typedef enum ENUM_ID_HTTP_METHOD
{
	ID_HTTP_METHOD_POST = 0,
	ID_HTTP_METHOD_GET
}
IDHttpMethod;

/*
*过滤模式
*/
typedef enum ENUM_ID_FILTER_MODE
{
	ID_FILTER_MODE_REGULAR = 0,                                 //普通过滤
	ID_FILTER_MODE_REGEX                                        //正则表达式
}
IDFilterMode;

typedef enum ID_GENEAL_PARAM_NAME
{
	ID_PARAM_FILTER_PREVENT_DUPLICATE=0,						//重复过滤
	ID_PARAM_FILTER_PREVENT_DUPLICATE_ENABLE,					//重复过滤使能
	ID_PARAM_FILTER_HISTORY_TIMES,								//历史过滤
	ID_PARAM_FILTER_HISTORY_TIMES_ENABLE,						//历史过滤使能
	ID_PARAM_FILTER_READ_THRESHOLD,								//阈值过滤
	ID_PARAM_FILTER_READ_THRESHOLD_ENABLE,						//阈值过滤使能
	ID_PARAM_FILTER_REMOVE_DUPLICATE_ENABLE,					//去除重复使能
	ID_PARAM_FILTER_FRAME_DUPLICATE_ENABLE,						//逐帧过滤使能
	ID_PARAM_FILTER_ANGLE_INIT,									//角度初始值
	ID_PARAM_FILTER_ANGLE_OFFSET,								//角度偏移值
	ID_PARAM_FILTER_ANGLE_ENABLE,								//角度使能
	ID_PARAM_COMPARE_CONTROL_ENABLE,							//比对使能
	ID_PARAM_COMPARE_RULE,										//比对规则
	ID_PARAM_COMPARE_PRESET_DATA,								//预设数据
	ID_PARAM_COMPARE_START_POSITION,							//起始位置
	ID_PARAM_COMPARE_DIGITS,									//比对数
	ID_PARAM_DATACONFIG_NOREAD,									//无读补齐配置
	ID_PARAM_DATACONFIG_NOREAD_ENABLE,							//无读补齐使能
	ID_PARAM_DATACONFIG_CONDITION,								//输出条件
	ID_PARAM_DATACONFIG_CONDITION_ENABLE,						//输出条件使能
	ID_PARAM_DATACONFIG_FORMAT_INFO,							//数据处理格式化内容
	ID_PARAM_DATACONFIG_HEAD_INFO,								//起始插入
	ID_PARAM_DATACONFIG_TAIL_INFO,								//结尾插入
	ID_PARAM_DATACONFIG_ENTER_ENABLE,							//结束回车符使能
	ID_PARAM_DATACONFIG_LINEFEED_ENABLE,						//结束换行符使能
	ID_PARAM_DATACONFIG_FALSE_INFO,								//输出条件不满足时输出
	ID_PARAM_DATACONFIG_HEX_ENABLE,								//输出16进制使能
	ID_PARAM_DATACONFIG_EMPTY_SEND_ENABLE,						//发送空结果使能
	ID_PARAM_DATACONFIG_INSTANT_OUTPUT_ENABLE,					//立即输出使能
	ID_PARAM_DATACONFIG_POSITION_RULES,	     					//排序规则
	ID_PARAM_DATACONFIG_ONE_BY_ONE_ENABLE,						//OneByOne使能
	ID_PARAM_DATACONFIG_ONE_BY_ONE_PERIOD,						//OneByOne周期
	ID_PARAM_QUALITY_BARCODE_15416,                             //条形码质量 (15416 标准)
	ID_PARAM_QUALITY_QR_CODE_15415,                             //二维码质量 (15415 标准)
	ID_PARAM_QUALITY_QR_CODE_29158,                             //二维码质量 (29158 标准)
	ID_PARAM_QUALITY_DATAMATRIX_15415,                          //数据矩阵质量 (15415 标准)
	ID_PARAM_QUALITY_DATAMATRIX_29158,                          //数据矩阵质量 (29158 标准)
	ID_PARAM_QUALITY_DATAMATRIX_9132,                           //数据矩阵质量 (9132 标准)
	ID_PARAM_QUALITY_DATAMATRIX_T100701,                        //数据矩阵质量 (T100701 标准)
	ID_PARAM_QUALITY_PDF417_15415,                              //PDF417 条码质量 (15415 标准)
	ID_PARAM_QUALITY_MODE,					                    //条码刻印验证模式，取值：0：标准模式，1：OPT模式
	ID_PARAM_TRIGGER_STATUS,									//触发状态
	ID_PARAM_TRIGGER_DELAY,										//触发延时
	ID_PARAM_TRIGGER_MODLE,										//触发模式
	ID_PARAM_TRIGGER_DURATION,									//触发持续时间
	ID_PARAM_TRIGGER_CODE_NUM,									//触发解码数
	ID_PARAM_TRIGGER_SOURCE,									//触发源
	ID_PARAM_TRIGGER_STATISTIC_BY_NUM_ENABLE,					//码数目统计使能
	ID_PARAM_TRIGGER_CONDITION_MODE,							//按时间/帧触发
	ID_PARAM_TRIGGER_TRIGGER_INTERVAL,							//自动触发间隔
	ID_PARAM_TRIGGER_CACHE_ENABLE,                              //触发缓存使能
	ID_PARAM_TRIGGER_ENABLE_CODE_NUM_RESTRICT,                  //码数目限制开启
	ID_PARAM_TRIGGER_FRAMES,									//帧数
	ID_PARAM_HARDWARE_TRIGGER_DEBOUNCETIME,						//消抖时间
	ID_PARAM_HARDWARE_TRIGGER_POLARITY,							//触发极性
	ID_PARAM_HARDWARE_TRIGGER_CODE_NUM_ENABLE,					//启用最大码数目使能
	ID_PARAM_HARDWARE_TRIGGER_CODE_NUM,							//解码数
	ID_PARAM_HARDWARE_TRIGGER_TIMEOUT,							//超时时间
	ID_PARAM_HARDWARE_TRIGGER_STATISTIC_BY_NUM_ENABLE,			//硬件触发码数目使能
	ID_PARAM_TCPSEVER_TRIGGER_PORT,								//tcp服务器端口
	ID_PARAM_TCPSEVER_TRIGGER_START_CMD,						//tcp服务器开始触发指令
	ID_PARAM_TCPSEVER_TRIGGER_STOP_CMD,							//tcp服务器停止触发指令
	ID_PARAM_TCPSEVER_TRIGGER_IS_FUZZY_MATCH_ENABLE_CMD,        //tcp服务器启用模糊匹配
	ID_PARAM_TCPSEVER_TRIGGER_HEX_ENABLE,						//tcp服务器16进制使能
	ID_PARAM_TCPCLIENT_TRIGGER_PORT,							//tcp客户端端口
	ID_PARAM_TCPCLIENT_TRIGGER_IP,								//tcp客户端IP
	ID_PARAM_TCPCLIENT_TRIGGER_START_CMD,						//tcp客户端开始触发指令
	ID_PARAM_TCPCLIENT_TRIGGER_STOP_CMD,						//tcp客户端停止触发指令
	ID_PARAM_TCPCLIENT_TRIGGER_HEARTBEAT_ENABLE,				//tcp客户端心跳使能
	ID_PARAM_TCPCLIENT_TRIGGER_HEARTBEAT_CMD,					//tcp客户端心跳指令
	ID_PARAM_TCPCLIENT_TRIGGER_HEARTBEAT_PERIOD,				//tcp客户端心跳周期
	ID_PARAM_TCPCLIENT_TRIGGER_IS_FUZZY_MATCH_ENABLE_CMD,		//tcp客户端启用模糊匹配
	ID_PARAM_TCPCLIENT_TRIGGER_HEX_ENABLE,						//tcp客户端16进制使能
	ID_PARAM_UDP_TRIGGER_PORT,									//udp触发端口
	ID_PARAM_UDP_TRIGGER_START_CMD,								//udp触发开始指令
	ID_PARAM_UDP_TRIGGER_STOP_CMD,								//udp触发停止指令
	ID_PARAM_UDP_TRIGGER_IS_FUZZY_MATCH_ENABLE_CMD,				//udp触发启用模糊匹配
	ID_PARAM_UDP_TRIGGER_HEX_ENABLE,							//udp16进制使能
	ID_PARAM_SERIAL_TRIGGER_START_CMD,							//串口开始触发指令
	ID_PARAM_SERIAL_TRIGGER_STOP_CMD,							//串口停止触发指令
	ID_PARAM_SERIAL_TRIGGER_IS_FUZZY_MATCH_ENABLE_CMD,			//串口启用模糊匹配
	ID_PARAM_SERIAL_TRIGGER_HEX_ENABLE,							//串口16进制使能
	ID_PARAM_ENCODER_CTRL_PARAMS_ENABLE,						//编码控制器状态（启用或禁用）
	ID_PARAM_ENCODER_CTRL_PARAMS_DIRECTION,						//控制方向
	ID_PARAM_BUZZER_STATUS,										//蜂鸣器状态（启用或禁用）
	ID_PARAM_BUZZER_CONDITION,									//持续时间（毫秒）
	ID_PARAM_BUZZER_DURATION_TIME,								//条件（指定触发条件）
	ID_PARAM_SENSING_SENSITIVITY,								//感应灵敏度
	ID_PARAM_SENSING_WAITTIME,									//感应等待时间
	ID_PARAM_OUTPUT_TCPSEVER_PORT,								//TCP服务器输出端口
	ID_PARAM_OUTPUT_TCPSEVER_ENABLE,							//TCP服务器输出使能
	ID_PARAM_OUTPUT_TCPCLIENT_ENABLE,							//TCP客户端输出使能
	ID_PARAM_OUTPUT_TCPCLIENT_PORT,								//TCP客户端输出端口
	ID_PARAM_OUTPUT_TCPCLIENT_IP,								//TCP客户端输出地址
	ID_PARAM_OUTPUT_TCPCLIENT_HEARTBEAT_ENABLE,					//TCP客户端心跳使能
	ID_PARAM_OUTPUT_TCPCLIENT_HEARTBEAT_CMD,					//TCP客户端心跳指令
	ID_PARAM_OUTPUT_TCPCLIENT_HEARTBEAT_PERIOD,					//TCP客户端心跳周期
	ID_PARAM_OUTPUT_TCPCLIENT_HEX_ENABLE,						//TCP客户端16进制使能
	ID_PARAM_OUTPUT_SERIALPORT_ENABLE,							//串口输出使能
	ID_PARAM_OUTPUT_SERIALPORT_BAUDRATE,						//串口波特率
	ID_PARAM_OUTPUT_SERIALPORT_PARITY,							//串口校验位
	ID_PARAM_OUTPUT_SERIALPORT_DATABIT,							//串口数据位
	ID_PARAM_OUTPUT_SERIALPORT_STOPBITS,						//串口停止位
	ID_PARAM_OUTPUT_SERIALPORT_FLOWCTRL,						//串口流控制
	ID_PARAM_OUTPUT_KEYBOARD_ENABLE,							//键盘输出使能
	ID_PARAM_OUTPUT_EIP_ENABLE,									//EIP使能
	ID_PARAM_OUTPUT_EIP_RESULT_SWAP_ENABLE,						//EIP结果交换使能
	ID_PARAM_OUTPUT_EIP_INPUT_SIZE,								//EIP输入组件大小
	ID_PARAM_OUTPUT_EIP_OUTPUT_SIZE,							//EIP输出组件大小
	ID_PARAM_OUTPUT_EIP_RESULT_TIMEOUT,							//EIP结果超时
	ID_PARAM_OUTPUT_MODBUS_ENABLE,								//MODBUS使能
	ID_PARAM_OUTPUT_MODBUS_ROLE,								//MODBUS角色主站/从站
	ID_PARAM_OUTPUT_MODBUS_CONNECTIONTYPE,						//MODBUS连接类型TCP/Serial
	ID_PARAM_OUTPUT_MODBUS_TCPSEVER_IP,							//MODBUS tcp服务器地址
	ID_PARAM_OUTPUT_MODBUS_TCPSEVER_PORT,						//MODBUS tcp服务器端口
	ID_PARAM_OUTPUT_MODBUS_TIMEOUT,								//MODBUS 超时时间
	ID_PARAM_OUTPUT_MODBUS_FUNCATION,							//MODBUS function
	ID_PARAM_OUTPUT_MODBUS_SERVER_ADDRESS,						//MODBUS 服务器地址
	ID_PARAM_OUTPUT_MODBUS_STARTADDRESS,						//MODBUS 寄存器起始地址
	ID_PARAM_OUTPUT_MODBUS_RESULT_SWAP_ENABLE,					//MODBUS 结果交换使能
	ID_PARAM_OUTPUT_MODBUS_RETRIES_NUM,				        	//MODBUS 重试次数
	ID_PARAM_OUTPUT_MODBUS_RESULT_TIMEOUT,						//MODBUS 结果超时
	ID_PARAM_OUTPUT_FTP_ENABLE,									//FTP使能
	ID_PARAM_OUTPUT_FTP_LOCAL_ENABLE,							//FTP 本地存图使能
	ID_PARAM_OUTPUT_FTP_IP,										//FTP IP地址
	ID_PARAM_OUTPUT_FTP_PORT,									//FTP 端口
	ID_PARAM_OUTPUT_FTP_USERNAME,								//FTP账号
	ID_PARAM_OUTPUT_FTP_PWD,									//FTP密码
	ID_PARAM_OUTPUT_FTP_IMAGE_FORMAT,							//FTP存图格式
	ID_PARAM_OUTPUT_FTP_COMPRESSRATE,							//FTP存图压缩率
	ID_PARAM_OUTPUT_FTP_FILEPATH,								//FTP存图路径
	ID_PARAM_OUTPUT_FTP_DEFAULT_FILENAME,						//FTP默认文件名
	ID_PARAM_OUTPUT_FTP_LOCAL_PATH,								//FTP本地保存路径
	ID_PARAM_OUTPUT_FTP_LOCAL_MAX_COUNT,						//FTP本地保存最大数量
	ID_PARAM_OUTPUT_FTP_CONTAINS_DATE,							//FTP命名包含时间缀
	ID_PARAM_OUTPUT_FTP_CONTAINS_INDEX,							//FTP命名包含序号
	ID_PARAM_OUTPUT_FTP_CONTAINS_RESULT,						//FTP命名包含结果
	ID_PARAM_OUTPUT_FTP_CONTAINS_FRAME_NUMBER,					//FTP命名包含帧号
	ID_PARAM_OUTPUT_FTP_CONTAINS_BARCODE_ID_ENABLE,				//FTP生成读码器ID文件夹
	ID_PARAM_OUTPUT_FTP_CONTAINS_TRIGGER_SEQUENCE_ENABLE,		//FTP生成触发号文件夹
	ID_PARAM_OUTPUT_FTP_RESULT_RENDERING,						//FTP结果渲染使能
	ID_PARAM_OUTPUT_FTP_BOUNDINGBOX_RENDERING,					//FTP定位框渲染使能
	ID_PARAM_OUTPUT_FTP_SAVE_SRATEGY,		                	//FTP存图策略
	ID_PARAM_OUTPUT_FTP_SAVE_POLICY_FRAME_INDEX,		     	//FTP按指定帧号存图
	ID_PARAM_OUTPUT_FTP_FTP_SAVE_POLICY_RANGE_START_FRAME,		//FTP按范围存图起始帧号
	ID_PARAM_OUTPUT_FTP_FTP_SAVE_POLICY_RANGE_END_FRAME,		//FTP按范围存图结束帧号
	ID_PARAM_OUTPUT_FTP_CONDITION,								//FTP保存条件
	ID_PARAM_OUTPUT_WEB_ENABLE,									//WEB页面使能
	ID_PARAM_OUTPUT_WEB_PORT,									//WEB页面端口
	ID_PARAM_OUTPUT_WEB_IMAGE_QUALITY,							//WEB图像质量
	ID_PARAM_OUTPUT_WEB_RESULT_ENABLE,							//WEB显示结果使能
	ID_PARAM_OUTPUT_WEB_IMAGE_ENABLE,							//WEB显示图像使能
	ID_PARAM_OUTPUT_WEB_DISPLAY_INFO_FORMAT,					//WEB显示数据格式化
	ID_PARAM_OUTPUT_NETWORKING_ENABLE,							//组网使能
	ID_PARAM_OUTPUT_NETWORKING_MASTER_ENABLE,					//是否是master
	ID_PARAM_OUTPUT_NETWORKING_PORT,							//组网通信端口
	ID_PARAM_OUTPUT_NETWORKING_MASTER_IP,						//组网主机IP
	ID_PARAM_OUTPUT_NETWORKING_MASTER_TIMEOUT,					//组网主机超时时间
	ID_PARAM_OUTPUT_NETWORKING_SLAVE_ID,						//组网从机ID
	ID_PARAM_OUTPUT_NETWORKING_MASTER_MAX_CONNECT_NUM,			//组网主机最大连接从机数
	ID_PARAM_OUTPUT_NETWORKING_TRIGGER_SLAVE_ENABLE,			//组网主机触发从机使能
	ID_PARAM_OUTPUT_NETWORKING_SLAVE_RECEIVE_TRIGGER_ENABLE,	//组网从机接收主机触发使能
	ID_PARAM_OUTPUT_NETWORKING_SLAVE_TRIGGER_DELAY,				//组网从机触发延迟
	ID_PARAM_OUTPUT_NETWORKING_SLAVE_TRIGGER_CONNECTION_STATUS,	//组网连接状态
	ID_PARAM_OUTPUT_NETWORKING_DEVICE_ROI_ENABLE,				//组网设备ROI补齐使能
	ID_PARAM_OUTPUT_PROFINET_ENABLE,							//PROFINET使能
	ID_PARAM_OUTPUT_PROFINET_RESULT_MODEL_SIZE,					//PROFINET结果模块大小
	ID_PARAM_OUTPUT_PROFINET_NAME,								//PROFINET配置名
	ID_PARAM_OUTPUT_PROFINET_RESULT_SWAP_ENABLE,				//PROFINET结果字节交换使能
	ID_PARAM_OUTPUT_PROFINET_RESULT_SIZE,						//PROFINET结果大小
	ID_PARAM_OUTPUT_PROFINET_RESULT_TIMEOUT,					//PROFINET结果超时
	ID_PARAM_OUTPUT_FINS_ENABLE,								//FINS使能
	ID_PARAM_OUTPUT_FINS_IS_TCP,								//FINS是否启用TCP
	ID_PARAM_OUTPUT_FINS_IP,									//FINS上位机IP
	ID_PARAM_OUTPUT_FINS_PROT,									//FINS上位机端口
	ID_PARAM_OUTPUT_FINS_STARTADDRESS,							//FINS数据起始地址
	ID_PARAM_OUTPUT_FINS_RESULT_SWAP_ENABLE,					//FINS结果交换使能
	ID_PARAM_OUTPUT_FINS_RESULT_SIZE,							//FINS结果数据大小
	ID_PARAM_OUTPUT_FINS_RESULT_TIMEOUT,						//FINS结果超时时间
	ID_PARAM_OUTPUT_HTTP_ENABLE,								//HTTP使能
	ID_PARAM_OUTPUT_HTTP_URL,									//HTTP发送地址
	ID_PARAM_OUTPUT_MC_CONFIG_ENABLE,						    //MC使能
	ID_PARAM_OUTPUT_MC_CONFIG_UDP_COMMUNICATION,				//MC UDP通讯使能
	ID_PARAM_OUTPUT_MC_CONFIG_BRAND_MODEL,						//MC品牌型号
	ID_PARAM_OUTPUT_MC_CONFIG_DATA_FORMAT,					    //MC数据格式
	ID_PARAM_OUTPUT_MC_CONFIG_IP_ADDRESS,						//MC IP地址
	ID_PARAM_OUTPUT_MC_CONFIG_PORT,								//MC端口
	ID_PARAM_OUTPUT_MC_CONFIG_START_ADDRESS,				    //MC起始地址
	ID_PARAM_OUTPUT_MC_CONFIG_RESULT_SWAP,						//MC结果交换
	ID_PARAM_OUTPUT_MC_CONFIG_RESULT_SIZE,						//MC结果大小
	ID_PARAM_OUTPUT_MC_CONFIG_RESULT_TIMEOUT,					//MC结果超时
	ID_PARAM_OUTPUT_UDP_CONFIG_ENABLE,							//UDP使能
	ID_PARAM_OUTPUT_UDP_CONFIG_PORT,							//UDP端口
	ID_PARAM_OUTPUT_UDP_CONFIG_IP_ADDRESS						//UDP IP地址
}IDGeneralParamsName;

typedef enum ID_CONFIG_PARAM_NAME
{
	ID_CONFIG_BACKGROUND_RUNNING_ENABLE = 0,        // 后台运行使能
	ID_CONFIG_SOLUTION_PATH,                        // 方案路径
	ID_CONFIG_IMAGE_SAVING_ENABLED,                 // 图像保存使能
	ID_CONFIG_IMAGE_SAVING_MAX_COUNT,               // 图像保存最大数量
	ID_CONFIG_IMAGE_SAVING_INTERVAL,                // 图像保存间隔（毫秒）
	ID_CONFIG_IMAGE_SAVING_PATH,                    // 图像保存路径
	ID_CONFIG_IMAGE_SAVING_FORAMT,                  // 图像保存格式（注意拼写：Foramt）
	ID_CONFIG_IMAGE_SAVING_NAME_PREFIX,             // 图像保存名称前缀
	ID_CONFIG_IMAGE_SAVING_NAME_FORMAT,             // 图像保存名称格式
	ID_CONFIG_AUTO_START,                           // 自动启动使能
	ID_CONFIG_LATEST_FOLDER_PATH,                   // 最近文件夹路径
	ID_CONFIG_LOGGER_ENABLED,                       // 日志记录使能
	ID_CONFIG_LOGGER_DEBUG_MESSAGE_ENABLED,         // 调试日志使能
	ID_CONFIG_LOGGER_WARNING_MESSAGE_ENABLED,       // 警告日志使能
	ID_CONFIG_LOGGER_ERROR_MESSAGE_ENABLED,         // 错误日志使能
	ID_CONFIG_LOGGER_FATAL_MESSAGE_ENABLED,         // 致命错误日志使能
	ID_CONFIG_LOGGER_INFO_MESSAGE_ENABLED,          // 信息日志使能
	ID_CONFIG_LANGUAGE,                             // 显示语言（0：中文；1：英文）
	ID_CONFIG_FOCUS_INTERVAL,                       // 对焦间隔（毫秒）
	ID_CONFIG_FONT_NAME,                            // 字体名称与大小
	ID_CONFIG_FONT_COLOR_R,                         // 字体颜色 R 通道
	ID_CONFIG_FONT_COLOR_G,                         // 字体颜色 G 通道
	ID_CONFIG_FONT_COLOR_B,                         // 字体颜色 B 通道
	ID_CONFIG_FONT_COLOR_A,                         // 字体颜色 A 通道
	ID_CONFIG_CHART_TRAINING_MAX,                   // 训练图表最大点数
	ID_CONFIG_CHART_RUNNING_MAX,                    // 运行图表最大点数
	ID_CONFIG_DECODE_TIMEOUT,                       // 解码超时时间（毫秒）
	ID_CONFIG_DECODE_RESULT_LOCATION,               // 解码结果显示位置
	ID_CONFIG_DECODE_RESULT_POPUP_ENABLED,          // 解码结果弹窗使能
	ID_CONFIG_DECODE_IMAGES_SIZE,                   // 解码图像保存数量
	ID_CONFIG_DECODE_FAILURE_NUMBER,                // 解码失败次数
	ID_CONFIG_DECODE_RUNNING_OPTIMIZING_ENABLED,    // 解码运行优化使能
	ID_CONFIG_NUM_OF_RESULTS,                       // 解码结果数
	ID_CONFIG_COLLECTION_FRAME_RATE_ENABLED,        // 帧率采集使能
	ID_CONFIG_COLLECTION_FRAME_RATE,                // 采集帧率
	ID_CONFIG_COLLECTION_BUFFER_COUNT,              // 采集缓冲数量
	ID_CONFIG_SLEEPING_MODE,                        // 休眠模式
	ID_CONFIG_SLEEPING_INTERVAL,                    // 休眠间隔（毫秒）
	ID_CONFIG_SYSTEM_TITLE,                         // 系统标题
	ID_CONFIG_DEVICE_PAGE_ENABLED,                  // 设备页面使能
	ID_CONFIG_IMAGE_PAGE_ENABLED,                   // 图像页面使能
	ID_CONFIG_SETTING_PAGE_ENABLED,                 // 设置页面使能
	ID_CONFIG_BARCODE15416_LEVEL,                   // 条码 15416 级别
	ID_CONFIG_QR15415_LEVEL,                        // QR 15415 级别
	ID_CONFIG_QR29158_LEVEL,                        // QR 29158 级别
	ID_CONFIG_DM15415_LEVEL,                        // DM 15415 级别
	ID_CONFIG_DM29158_LEVEL,                        // DM 29158 级别
	ID_CONFIG_PDF41715415_LEVEL,                    // PDF417 15415 级别
	ID_CONFIG_VERSION_SUFFIX,                       // 版本后缀
	ID_CONFIG_MOTOR_RESET,                          // 电机重置使能
	ID_CONFIG_MOTOR_RESET_DOWN,                     // 电机向下重置
	ID_CONFIG_SINGLE_ROI_DECODE_ENABLED,            // 单 ROI 解码使能
	ID_CONFIG_HEART_BEART_INTERVAL,                 // 心跳间隔（毫秒，注意拼写：Beart）
	ID_CONFIG_ILLUMINATE_ENABLED,                   // 照明使能
	ID_CONFIG_IMAGE_COMPRESSTION_RATE,              // 图像压缩率
	ID_CONFIG_IMAGE_MIRROR_ENABLED,                 // 图像镜像使能
	ID_CONFIG_IMAGE_RESOLUTION_CROPPING,            // 图像分辨率裁剪
	ID_CONFIG_IMAGE_DIRECTION,                      // 图像方向
	ID_CONFIG_NTP_ENABLED,                          // NTP 同步使能
	ID_CONFIG_NTP_SERVER_ADDRESS,                   // NTP 服务器地址
	ID_CONFIG_NTP_VERIFY_INTERVAL,                  // NTP 验证间隔（秒）
	ID_CONFIG_IMAGE_MIRROR_X_ENABLED,               // X 轴镜像使能
	ID_CONFIG_IMAGE_MIRROR_Y_ENABLED,               // Y 轴镜像使能
	ID_CONFIG_POLLING_MODE,                         // 轮询模式
	ID_CONFIG_SLEEPING_SHUT_DOWN_MODE,              // 睡眠关机模式
	ID_CONFIG_SLEEPING_SHUT_DOWN_INTERVAL,          // 睡眠关机间隔（毫秒）
	ID_CONFIG_VIBRATOR_ENABLED,                     // 振动器使能
} IDConfigParamsName;

typedef enum ID_OCR_MODE {
	OCR_MODE_PURE_RECOGNITION = 0,   // 纯字符识别模式
	OCR_MODE_TRACKING_DECODING = 1    // 跟随算法解码模式
}IDOCRMode;

typedef enum ID_CODE_TYPE_LIMIT_MODE {
	CODE_TYPE_LIMIT_AUTO = 0,    	    // 自适应
	CODE_TYPE_LIMIT_QRCODE = 1,   	    // 二维码自适应
	CODE_TYPE_LIMIT_BARCODE = 2,   	    // 一维码自适应
	CODE_TYPE_LIMIT_STACKEDCODE = 3,    // 堆叠码自适应
	CODE_TYPE_LIMIT_DISABLE = 4		    // 不启用
}IDCodeTypeLimitMode;

typedef enum ID_FOCUS_POSITION_MODE {
	FOCUS_POSITION_MODE_DISABLED = 0,   // 不启用对焦位置调整
	FOCUS_POSITION_MODE_ENABLED = 1,   // 启用对焦位置调整
} IDFocusPositionMode;

typedef enum ID_AUTO_RECOGNITION_MODE {
	AUTO_RECOGNITION_BARCODE = 1,      // 一维码
	AUTO_RECOGNITION_QRCODE = 2,       // 二维码
} IDAutoRecognitionMode;

typedef enum ID_ENVIRONMENT_VARIABLE {
	ID_ENVIRONMENT_VARIABLE_INT = 0,
	ID_ENVIRONMENT_VARIABLE_BOOL,
	ID_ENVIRONMENT_VARIABLE_STRING,
	ID_ENVIRONMENT_VARIABLE_POINT,
} IDEnvironmentVariable;

/*
*MC通信PLC型号
*/
typedef enum ENUM_ID_MC_BRAND_MODEL
{
	ID_MC_BRAND_L = 0,
	ID_MC_BRAND_Q = 1,
	ID_MC_BRAND_R = 2,
	ID_MC_BRAND_A = 4,
	ID_MC_BRAND_FX3U = 5,
	ID_MC_BRAND_FX5U = 6
}IDMcBrandModel;

/*
*MC通信数据格式
*/
typedef enum ENUM_ID_MC_DATA_FORMAT
{
	ID_MC_DATA_BIN = 0,
	ID_MC_DATA_ASCII
}IDMcDataFormat;

/************************************************结构体定义*********************************************************/
#pragma pack( push, temp, 1 )

//设备信息结构体
typedef struct ID_DEVICE_INFO{
	string networkIP;							//适配器IP
	string networkMask;							//适配器子网掩码
	string networkGateway;						//适配器网关
	string networkAdapterFriendName;			//适配器友好名称
	string networkMac;							//适配器Mac地址
	string cameraIP;							//相机IP
	string cameraNetMask;						//相机子网掩码
	string cameraGateWay;						//相机网关
	string cameraMac;							//相机Mac地址
	string cameraSN;							//相机SN码
	string cameraModel;							//相机型号
	string cameraManufucturer;					//相机制造商
	string cameraSoftwareVersion;				//相机软件版本
	string cameraFirmwareVersion;				//相机固件版本
	string cameraAlias;							//相机别名
	string cameraType;							//相机类型(IDD1、IDB1、IDE1、IDF1等)
	std::string deviceFullType;				    //设备完整型号
	std::string cameraChipType;				    //相机芯片类型
	unsigned int cameraImageWidth;			    //相机图像宽度
	unsigned int cameraImageHeight;		 	    //相机图像高度
	bool isRTDevice;                            //是否为实时设备
	bool globalExposure;						//全局曝光
	bool autoFocus;								//自动对焦
	unsigned int lightChannelNum;				//光源通道数
	unsigned int diNum;							//DI引脚数
	unsigned int doNum;							//DO引脚数
	bool blueToothInterface;					//蓝牙设备
	bool serialPortInterface;					//串口接口
	bool usbInterface;							//USB接口
	bool wirelessInterface;						//WIFI接口
	bool ethernetInterface;						//以太网接口
	bool busyState;					            //忙碌状态

	bool operator==(const ID_DEVICE_INFO& other) const {
		if (cameraMac == other.cameraMac && cameraIP == other.cameraIP && cameraSN == other.cameraSN)
		{
			return true;
		}
		return false;
	}

}IDDeviceInfo;

//硬件信息通用节点结构体
typedef struct ID_NODE_PARAM
{
	float maxValue;
	float minValue;
	float value;
	int type;
	ID_NODE_PARAM()
	{
		maxValue = 0;
		minValue = 0;
		value = 0;
		type = 0;
	}
}
IDNodeParam;

typedef struct ID_GAIN_INFO_PARAM
{
	int   type;
	int   size;
	std::vector<double> values;
	ID_GAIN_INFO_PARAM()
	{
		type = 0;
		size = 0;
		values.clear();
	}
}IDGainInfoParam;

//硬件信息结构体
typedef struct ID_DEVICE_HARDWARE_PARAMS
{
	int imageWidth;
	int imageHight;
	IDNodeParam exposureStep;
	IDNodeParam exposure;
	IDNodeParam gamma;
	IDNodeParam gain;
	IDNodeParam illuminanatInerval;
	list<IDNodeParam> illuminanatbrightness;
	IDNodeParam focusingLocation;
	IDNodeParam DICount;
	IDNodeParam DOCount;
	IDNodeParam isOpenSightingDevice;

	ID_DEVICE_HARDWARE_PARAMS()
	{
		imageWidth = 0;
		imageHight = 0;
		exposureStep = IDNodeParam();
		exposure = IDNodeParam();
		gamma = IDNodeParam();
		gain = IDNodeParam();
		illuminanatInerval = IDNodeParam();
		illuminanatbrightness.clear();
		focusingLocation = IDNodeParam();
		DICount = IDNodeParam();
		DOCount = IDNodeParam();
		isOpenSightingDevice = IDNodeParam();
	}
}
IDDeviceHarewareParams;

//点类型结构体
typedef struct ID_POINT
{
	double x;
	double y;
}
IDPoint;
//质量评估输出结果
//ISO IEC 15416-2016
typedef struct ID_QUALITY_15416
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
IDQuality15416;

//ISO_IEC15415-2011 QR
typedef struct ID_QUALITY_QR_15415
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
IDQualityQR15415;

//DM 15415码质量
typedef struct ID_QUALITY_DM_15415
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
IDQualityDM15415;

//ISO IEC TR 29158-2011(AIM-DPM-1-2006)
typedef struct ID_QUALITY_DM_29158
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
IDQualityDM29518;
//QR 29158结构体
typedef struct ID_QUALITY_QR_29158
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
IDQualityQR29518;

typedef struct ID_QUALITY_PDF417_15415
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
IDQualityPDF417_15415;

//深度学习点集
typedef struct ID_DEEP_QR_POSITION {
	vector<IDPoint>  positions;
	double           probability;					// 概率值	
}
IDDeepQRPosition;

//深度学习结果信息
typedef struct ID_DEEPLEARNING_RESULT{
	unsigned         classTag;						// 类别标签
	double           probability;					// 概率值
	int              model;							// 预测该结果的模型
}
IDDeepLearningResult;

//DM解码结果
typedef struct ID_DM_CODE_RESULT{
	bool state;										//当前结果解码状态
	IDCodeType codeType;
	string subType;									//子类型
	string codeString;								//解码结果	
	string polarity;								//极性
	string shape;									//样式
	string mirror;									//镜像
	int contrast;									//对比度
	float moduleSize;
	float orientation;
	vector<IDPoint> points;							//条码位置
	vector<IDPoint> ErrorForePoints;				//前景错误点
	vector<IDPoint> ErrorBackPoints;				//背景错误点
	vector<IDPoint> foreGround;						//前景点
	IDQualityDM15415 quality15415;
	IDQualityDM29518 quality29158;
}
IDDMCodeResult;

//QR解码结果
typedef struct ID_QR_CODE_RESULT{
	bool state;										//当前结果解码状态
	IDCodeType codeType;							//条码类型
	string codeString;								//解码结果
	string subType;
	string polarity;
	string errorLevel;
	string mirror;									//镜像
	string version;									//版本信息
	int contrast;
	float moduleSize;
	float orientation;								//角度
	vector<IDPoint> points;							//条码位置	
	vector<IDPoint> ErrorForePoints;				//前景错误点
	vector<IDPoint> ErrorBackPoints;				//背景错误点
	vector<IDPoint> foreGround;						//前景点
	IDQualityQR15415 quality15415;
	IDQualityQR29518 quality29158;
}
IDQRCodeResult;

//PDF417解码结果
typedef struct ID_PDF417_CODE_RESULT{
	bool state;										//当前结果解码状态
	IDCodeType codeType;							//条码类型
	string codeString;								//解码结果	
	string subType;									//子类型
	string polarity;								//极性
	string mirror;									//镜像
	int symbolRows;
	int	symbolCols;
	int	errorLevel;
	int contrast;
	float moduleHeight;
	float pixelPerModule;							//moduleWidth
	float  moduleRatio;
	float orientation;								//角度
	vector<IDPoint> points;							//条码位置	
	IDQualityPDF417_15415 quality15415;
}
IDPDF417CodeResult;

//barcode解码结果
typedef struct ID_BARCODE_RESULT{
	IDCodeType codeType;
	bool state;										//当前结果解码状态
	string codeString;								//解码结果
	float orientation;								//角度
	float pixelPerModule;
	vector<IDPoint> points;							//条码位置
	IDQuality15416 quality15416;					//码质量
}
IDBarCodeResult;

//当前解码结果,当前版本每个解码结果中的集合,只有一个码制有结果
typedef struct ID_DECODE_RESULT{
	int conbination;									
	vector<IDDMCodeResult> dmResults;
	vector<IDQRCodeResult> qrResults;
	vector<IDPDF417CodeResult> pdf417Results;
	vector<IDBarCodeResult> barcodeResults;
}
IDDecodeResult;

//当前ROI解码结果
typedef struct ID_DECODE_ROI_INFO{
	int roiIndex;										//ROI编号
	vector<IDDecodeResult> decodeReuslt;				//解码结果
}
IDDecodeROIInfo;

//ocr识别结果
typedef struct ID_OCR_RESULT {
	IDCodeType codeType;							//条码类型
	vector<IDPoint> points;							//条码位置
	string codeString;								//解码结果
}
IDOCRResult;

//ocr解码信息
typedef struct ID_OCR_DECODE_INFO {
	IDPoint centerPoint;								 // 区域中心点
	double  width;										 // 区域宽度
	double  height;										 // 区域高度
	double  angle;										 // 区域旋转角度
	vector<IDOCRResult> ocrResult;				  		 // 该区域内所有 OCR 识别结果
}
IDOCRDecodeInfo;

//当前解码结果信息
typedef struct ID_DECODE_INFO
{
	bool decodeStatus;									//解码结果状态OK/NG
	float runtime;										//解码耗时
	unsigned int hardParamIndex;						
	unsigned int successCount;							//解码成功数
	unsigned int failedCount;							//解码失败数
	unsigned int decodeCount;							//总解码数
	double decodeRate;									//解码率
	vector<int> combinationList;						//
	vector<IDOCRDecodeInfo> ocrDecodeInfo;				//OCR解码信息
	vector<vector<vector<IDPoint>>> candiatePoints;		//候选区域,最外层为ROI列表,第二级为每个ROI中的候选框点集,最里层为每个候选框点集
	vector<IDDeepLearningResult> deepLearningResult;	//深度学习结果
	vector<IDDecodeROIInfo> decodeROI;					//ROI解码信息
}
IDDecodeInfo;

typedef struct ID_IMAGE_ROI
{
	string name;
	IDPoint topLeftPoint;
	IDPoint bottomRightPoint;
	IDCodeType codeType;
	unsigned int mode;
	unsigned int id;
	unsigned int roiIndex;
	unsigned int codeNum;
	unsigned int timeout;
	ID_IMAGE_ROI()
	{
		codeNum = 1;
		timeout = 500;
	}
}
IDImageROI;

typedef struct ID_ALGORITHM_ROI
{
	string name;
	IDPoint topLeftPoint;
	IDPoint bottomRightPoint;
	unsigned int roiIndex;
}
IDAlgorithmROI;

typedef struct ID_ROI_INFO
{
	IDPoint topLeftPoint;
	IDPoint bottomRightPoint;
	IDCodeType codeType;
	unsigned int roiIndex;
	unsigned int codeNum;
	unsigned int timeout;
	ID_ROI_INFO()
	{
		codeNum = 1;
		timeout = 500;
	}
}
IDROIInfo;

typedef struct ID_ALGORITHM_PARAM{
	int decodingStartedLocation;//解码开始位置 0~3
	int deepLearningSampleRate;//深度学习降采样倍率 0~6	
	int totalDecodingTimeout;//总解码超时 0~10000
	int failedLimit;//失败次数限制 0~100

	ID_ALGORITHM_PARAM()
	{
		decodingStartedLocation = 0;
		deepLearningSampleRate = 0;
		totalDecodingTimeout = 0;
		failedLimit = 0;
	}
}
IDAlgorithmParam;

typedef struct ID_QRCODE_PARAM{
	int modeType;
	int polarity;
	int version;
	int sampleRate;
	int edgeThreshod;
	int mirror;
	int codeNum;
	int timeOut;
	bool outCandidate;
	bool outModuleArray;
	bool enable15415;
	bool enable29158;

	ID_QRCODE_PARAM()
	{
		modeType = 0; //模式, 0,1,2
		polarity = 0; //极性 0,1,2
		version = 0; //版本 0~40
		sampleRate = 0;//降采样倍率 0~6	
		edgeThreshod = 30; //边缘阈值 1~255	
		mirror = 0; //镜像, 0,1,2
		codeNum = 0; //条码个数 大于等于1
		timeOut = 500; //超时 大于等于0
		outCandidate = false;//输出候选区
		outModuleArray = false; //输出模块信息
		enable15415 = false;
		enable29158 = false;
	}
}IDQRCodeParam;

typedef struct ID_DMCODE_PARAM{
	int polarity;
	int style;
	int sampleRate;
	int minContrast;
	int mirror;
	int codeNum;
	int timeOut;
	bool outCandidate;
	bool outModuleArray;
	bool enable15415;
	bool enable29158;
	bool enableAS9132;
	bool enableSEMIT10;
	bool enable16022;
	ID_DMCODE_PARAM()
	{
		polarity = 0;//极性	0，1，2
		style = -1; //样式 -3，-2，-1，0....29
		sampleRate = 0; //降采样 0~5
		minContrast = 30; //最小对比度	1~255
		mirror = 0; //镜像, 0,1,2
		codeNum = 0; //条码个数 大于等于1
		timeOut = 500; //超时
		outCandidate = false;//输出候选区
		outModuleArray = false; //输出模块信息
		enable15415 = false;
		enable29158 = false;
		enableAS9132 = false;
		enableSEMIT10 = false;
		enable16022 = false;
	}
}IDDMCodeParam;

typedef struct ID_PDF417CODE_PARAM {
	int polarity;
	int pdfRows; 
	int pdfCols; 
	int mirror;
	int codeNum; 
	int timeOut;
	bool outCandidate;
	bool enable15415;
	ID_PDF417CODE_PARAM()
	{
		polarity = 0;//极性	0，1，2
		pdfRows = 0; //行数：0、[3, 90], 其中0表示自动
		pdfCols = 0; //列数：[0, 30], 其中0表示自动
		mirror = 0; //镜像, 0,1,2,暂不支持
		codeNum = 0; //条码个数 大于等于1
		timeOut = 500; //超时
		outCandidate = false;//输出候选区,暂不支持
		enable15415 = false;//暂不支持
	}
}IDPDF417CodeParam;

typedef struct ID_MICROQR_PARAM {
	int polarity;     // 极性
	int version;      // 版本
	int mirror;       // 镜像
	int codeNum;      // 条码个数，必须大于等于1
	int timeOut;      // 超时时间，必须大于等于0
	int outCandidate; // 输出候选项
	int outModuleArray; // 输出模块数组
	bool enable15415;  // 是否启用15415标准
	bool enable29158;  // 是否启用29158标准

	ID_MICROQR_PARAM()
	{
		polarity = 0;                // 初始化为默认极性
		version = 0;                 // 初始化为默认版本
		mirror = 0;                  // 初始化为默认无镜像
		codeNum = 1;                 // 条码个数，默认至少为1
		timeOut = 500;               // 超时，默认500ms
		outCandidate = 0;            // 默认无候选项
		outModuleArray = 0;          // 默认无模块数组
		enable15415 = false;             // 默认不启用15415标准
		enable29158 = false;             // 默认不启用29158标准
	}
} IDMicroQRParam;

typedef struct ID_BARCODE_PARAM {
	unsigned int Type;
	int polarity;
	int sampleRate;
	int minContrast;
	int decodeDirection;
	int codeNum;
	int timeOut;
	int code39Check;
	int ITFCheck;
	int CodaBarCheck;
	int sendStartEnd;
	bool enable15416;
	int decodeThreshod;
	ID_BARCODE_PARAM()
	{
		Type = 0;//条码类型  按位取值
		polarity = 0;//极性        0，1，2
		sampleRate = 0;//降采样 0~2
		minContrast = 2; //取值范围0到3,0：表示极低对比度，1：低对比度，2：中等对比度，3：高对比度
		decodeDirection = 0;//解码方向 Pharmacode专用，取值：0：从左到右，1：从右到左，2:从上到下, 3:从下到上
		codeNum = 1; //条码个数 大于等于1
		timeOut = 500; //超时 大于等于0
		code39Check = 0;
		ITFCheck = 0;
		CodaBarCheck = 0;//0:不校验，1：校验不发送，2：校验发送
		sendStartEnd = 0;//是否发送起始终止符，CodaBar专用
		enable15416 = false;
		decodeThreshod = 1; //解码域值
	}
}IDBarCodeParam;

//光源通道参数
typedef struct ID_SOLUTION_IMAGE_ILLUMINANT
{
	int channel;
	bool enable;
	int brightness;
}IDSolutionImageIlluminant;

//图像参数组部分参数
typedef struct ID_SOLUTION_IMAGE_PARAMS{
	int paramIndex;
	double exposure;
	int gain;
	double gamma;
	int focusLocation;
	int rowCount;                                   //行数
	int rowFrequence;                               //行频(hz)
	list<IDSolutionImageIlluminant> illuminants;	//光源通道参数
}IDSolutionImageParams;

//图像参数
typedef struct ID_SOLUTION_IMAGE{
	bool autoExposureEnabled;                        //自动曝光使能
	bool autoGainEnabled;                            //自动增益使能
	list<IDSolutionImageParams> solutionImageParams; //对应图像参数组
}IDSolutionImage;

//每个ROI的codex的规则
typedef struct ID_FILTER_RULES_INFO
{
	int minlength;
	int maxlength;
	unsigned long long minvalue;
	unsigned long long maxvalue;
	bool caseSensitive;
	bool onlyDigital;
	bool onlyAlpha;
	string startstring;
	string endstring;
	string constring;
	string NotConstring;
	string wildcardstring;
	string regexPattern;       
	IDFilterMode filterMode;

	string rule_str; //规则名称
	ID_FILTER_RULES_INFO()
	{
		minlength = 0;
		maxlength = 0;
		minvalue = 0;
		maxvalue = 0;
		startstring = "";
		endstring = "";
		constring = "";
		NotConstring = "";
		wildcardstring = "";
		regexPattern = "";
		caseSensitive = true;
		onlyDigital = false;
		onlyAlpha = false;
		filterMode = ID_FILTER_MODE_REGULAR;
	}
}
IDFilterRules;

typedef struct ID_FILTER_INFO
{
	bool preventDuplicatEnable;						//预防重复读取
	bool removeDuplicateEnable;						//去除重复使能
	bool historyTimesEnable;						//历史过滤使能
	bool readThresholdEnable;						//读取阈值使能
	bool frameDuplicateEnable;						//逐帧去重使能
	bool angleEnable;								//角度过滤开关
	bool compareCtrlEnable;                         //比对使能

	unsigned int preventDuplicate;					//预防重复读取时间
	unsigned int historyTimes;						//历史过滤帧数
	unsigned int readCountThreshold;				//读取次数阈次数
	unsigned int angleInit;
	unsigned int angleOffset;
	unsigned int compareType;						//比对规则,取值：0常规比对，1：连号比对
	unsigned int startPosition;						//比对起始位置
	unsigned int compareDigits;						//比对数
	string compareData;

	ID_FILTER_INFO()
	{
		preventDuplicatEnable = false;
		historyTimesEnable = false;
		readThresholdEnable = false;
		angleEnable = false;
		removeDuplicateEnable = true;
		frameDuplicateEnable = true;
		compareCtrlEnable = false;

		preventDuplicate = 20;
		historyTimes = 1;
		readCountThreshold = 1;
		angleInit = 0;
		angleOffset = 0;
		compareType = 0;
		startPosition = 0;
		compareDigits = 0;
	}
}IDFilterInfo;

/*
*输出数据格式配置
*/
typedef struct STRUCT_ID_DATA_CONFIG
{
	IDSortOrder positionRules;                                      //排序规则
	bool noreadStatus;												//无读补齐使能
	string noreadString;											//无读补齐
	bool conditionEnable;											//输出条件使能
	string conditionInfo;											//输出条件
	string formatInfo;												//格式化信息
	string headInfo;												//头部插入
	string tailInfo;												//尾部插入
	bool enterEnable;												//回车使能
	bool lineFeedEnable;											//换行使能
	string falseInfo;												//条件false时输出
	string busyInfo;												//BUSY时输出
	bool emptySendEnabel;											//发送空结果使能
	bool enableHEX;													//启用16进制
	bool enableInstantOutput;                                       //启用立即输出
	bool enableOneByOne;                                            //启用OneByOne
	unsigned int oneByOnePeriod;                                    //OneByOne周期(ms),范围：20---10000
	STRUCT_ID_DATA_CONFIG()
	{
		positionRules = ID_SORT_ORDER_ROI_ASC;
		noreadStatus = false;
		noreadString = "NG";
		conditionEnable = false;
		conditionInfo = "";
		formatInfo = "<Code*String>";
		headInfo = "";
		tailInfo = "";
		enterEnable = false;
		lineFeedEnable = false;
		falseInfo = "";
		busyInfo = "";
		emptySendEnabel = false;
		enableHEX = false;
		enableInstantOutput = false;
		enableOneByOne = false;
		oneByOnePeriod = 100;
	}
}
IDDataConfig;

/*
* 蜂鸣器参数
*/
typedef struct STRUCT_ID_BUZZER_PARAMS
{
	unsigned int status;            // 蜂鸣器状态（启用或禁用）
	unsigned int durationTime;      // 持续时间（ms）
	std::string condition;			// 条件（指定触发条件）

	STRUCT_ID_BUZZER_PARAMS()
	{
		status = 0;
		durationTime = 0;
		condition = "";
	}
}
IDBuzzerParams;

/*
* IO输出参数
*/
typedef struct STRUCT_ID_DO_PARAMS
{
	unsigned int status;            // DO状态（启用或禁用）
	unsigned int pin;               // DO对应的引脚号
	unsigned int doModel;           // 输出电平
	unsigned int durationTime;      // 持续时间（ms）
	IDDoEventSource doSource;       // 事件源（来自其他模块）
	std::string condition;			// 条件（是否启用条件）

	STRUCT_ID_DO_PARAMS()
	{
		status = 0;
		pin = 0;
		doModel = 0;
		durationTime = 0;
		doSource = EVENT_SOURCE_OFF;
		condition = "";
	}
}
IDDOParams;

/*
* IO输入参数
*/
typedef struct STRUCT_ID_DI_PARAMS
{
	IDDiInputSource inputSource;		 // 触发类型，取值：0：触发，1：对比预设输入
	unsigned int pin;					 // DI对应的引脚号

	STRUCT_ID_DI_PARAMS()
	{
		inputSource = INPUT_SOURCE_TRIGGER;
		pin = 0;
	}
}
IDDIParams;

// OCR 配置参数结构体
typedef struct STRUCT_ID_OCR_PARAMS
{
	unsigned int ocrID;   // OCR ID
	std::string ocrName;  // OCR 名称
	double ocrWidth;      // OCR 宽度
	double ocrHeight;     // OCR 高度
	double ocrAngle;      // OCR 角度
	IDOCRMode ocrMode;    // OCR 模式
	bool ocrEnabled;      // OCR 是否启用
	std::string ocrPoint; // OCR 坐标点

	STRUCT_ID_OCR_PARAMS()
	{
		ocrID = 0;
		ocrName = "";
		ocrWidth = 0.0;
		ocrHeight = 0.0;
		ocrAngle = 0.0;
		ocrMode = OCR_MODE_PURE_RECOGNITION;
		ocrEnabled = false;
		ocrPoint = "";
	}
} IDOCRParams;


/*
*触发参数
*/
typedef struct STRUCT_ID_TRIGGER_PARAMS
{
	bool triggerStatus;												//触发状态
	unsigned int triggerDelay;										//触发延迟ms
	IDTriggerModel triggerModel;									//触发模式
	IDTriggerSignalHoldCondition conditionMode;						//==信号保持条件模式 注：只有触发模式选择“多帧”、“读取成功输出”时有效
	unsigned int triggerFrames;										//==触发采集帧数 注：只有在信号保持条件模式选择“采集帧数”时有效
	unsigned int triggerDuration;									//触发持续时间 注：只有在信号保持条件为时“时间”有效
	unsigned int triggerCodeNum;									//读取条码数 注：只有触发模式选择“读取成功输出”时有效
	IDTriggerSource triggerSource;									//触发源
	unsigned int triggerInterval;									//软触发间隔ms
	bool enableCodeNumRestrict;										//码数目限制开启 注：只有触发模式选择“读取成功输出”时有效
	bool statisticByCodeNum;                                        //码数目统计使能(只有触发模式选择“读取成功输出”时有效)
	bool triggerCacheEnable;										//触发缓存使能，注：启用后在触发过程若接收到新的触发信号，可将该信号保留并进行处理。触发缓存使能最多保留5个触发信号等待处理。
	unsigned int triggerCacheNumber;								//触发缓存个数
	STRUCT_ID_TRIGGER_PARAMS()
	{
		triggerStatus = false;
		triggerDelay = 0;
		triggerModel = ID_TRIGGER_HOLD_MODEL_SINGLE_FRAME;
		conditionMode = ID_TRIGGER_HOLD_CONDITION_TIMES;
		triggerFrames = 1;
		triggerDuration = 2000;
		triggerCodeNum = 1;
		triggerSource = ID_TRIGGER_SOURCE_TCP_SERVER;						
		triggerInterval = 500;
		enableCodeNumRestrict = false;
		statisticByCodeNum = false;
		triggerCacheEnable = false;
		triggerCacheNumber = 5;
	}
}
IDTriggerParams;

/*
*硬件触发参数
*/
typedef struct STRUCT_ID_HARDWARE_TRIGGER
{
	unsigned int debounceTime;										//消抖时间us
	IDTriggerPolarity triggerPolarity;								//触发极性
	bool restrictCodeNum;											//启用最大解码数
	unsigned int triggerCodeNum;									//码数目
	unsigned int triggerTimeout;									//触发超时ms
	bool elecLevelStatisticByCodeNum;                               //高低电平码数目统计使能(高低电平启用最大解码数开启才生效)
	STRUCT_ID_HARDWARE_TRIGGER()
	{
		debounceTime = 100;
		triggerPolarity = ID_HARDWARE_TRRIGER_RISING_EDEG;			//默认高电平上升沿触发
		restrictCodeNum = false;
		triggerCodeNum = 1;
		triggerTimeout = 0;
		elecLevelStatisticByCodeNum = false;
	}
}
IDHardwareTrigger;

/*
*TCP服务器触发
*/
typedef struct STRUCT_ID_TCP_SERVER_TRIGGER
{
	unsigned int port;												//服务器端口
	string startCommand;											//开始指令
	string endCommand;												//结束指令
	bool isFuzzyMatchEnable;                                        //启用模糊匹配
	bool enableHEX;													//启用16进制
	STRUCT_ID_TCP_SERVER_TRIGGER()
	{
		port = 1024;
		startCommand = "start";
		endCommand = "stop";
		isFuzzyMatchEnable = false;
		enableHEX = false;
	}
}
IDTcpServerTrigger;

/*
*TCP客户端触发
*/
typedef struct STRUCT_ID_TCP_CLIENT_TRIGGER
{
	unsigned int port;												//服务器端口
	string ipAddress;												//服务器IP地址
	string startCommand;											//开始指令
	string endCommand;												//结束指令
	bool heartBeatEnable;											//心跳使能
	string heartBeatCmd;											//心跳指令
	unsigned int heartBeatPeriod;									//心跳周期(ms)最小值50ms
	bool isFuzzyMatchEnable;                                        //启用模糊匹配
	bool enableHEX;													//启用16进制
	STRUCT_ID_TCP_CLIENT_TRIGGER()
	{
		port = 1024;
		ipAddress = "127.0.0.1";
		startCommand = "start";
		endCommand = "stop";
		heartBeatEnable = false;
		heartBeatCmd = "heartBeat";
		heartBeatPeriod = 500;
		isFuzzyMatchEnable = false;
		enableHEX = false;
	}
}
IDTcpClientTrigger;

/*
*串口触发配置,对应串口参数配置使用串口通讯中数据
*/
typedef struct STRUCT_ID_SERIAL_PORT_TRIGGER
{
	string startCommand;											//开始指令
	string endCommand;												//结束指令
	bool isFuzzyMatchEnable;                                        //启用模糊匹配
	bool enableHEX;													//启用16进制
	STRUCT_ID_SERIAL_PORT_TRIGGER()
	{
		startCommand = "start";
		endCommand = "stop";
		isFuzzyMatchEnable = false;
		enableHEX = false;
	}
}
IDSerialPortTrigger;


/*
*UDP触发
*/
typedef struct STRUCT_ID_UDP_TRRIGER
{
	unsigned int port;												//端口
	string startCommand;											//开始指令
	string endCommand;												//结束指令
	bool isFuzzyMatchEnable;                                        //启用模糊匹配
	bool enableHEX;													//启用16进制
	STRUCT_ID_UDP_TRRIGER()
	{
		port = 1025;
		startCommand = "start";
		endCommand = "stop";
		isFuzzyMatchEnable = false;
		enableHEX = false;
	}
}
IDUDPTrigger;


/*
*tcp服务器通讯配置
*/
typedef struct STRUCT_ID_TCP_SERVER_COMMUNICATION
{
	unsigned int port;
	bool status;
	STRUCT_ID_TCP_SERVER_COMMUNICATION()
	{
		status = false;
		port = 1024;
	}
}
IDTcpServerCommunication;

/*
*TCP客户端通讯
*/
typedef struct STRUCT_ID_TCP_CLIENT_COMMUNICATION
{
	bool status;
	unsigned int port;
	string ipAdress;
	bool heartBeatEnable;											//心跳使能
	string heartBeatCmd;											//心跳指令
	unsigned int heartBeatPeriod;									//心跳周期(ms)最小值50ms
	bool enableHEX;													//启用16进制
	STRUCT_ID_TCP_CLIENT_COMMUNICATION()
	{
		status = false;
		port = 1024;
		ipAdress = "127.0.0.1";
		heartBeatEnable = false;
		heartBeatCmd = "heartBeat";
		heartBeatPeriod = 500;
		enableHEX = false;
	}
}
IDTcpClientCommunication;

/*
*串口通讯配置
*/
typedef struct STRUCT_ID_SERIAL_PORT_COMMUNICATION
{
	bool status;
	IDBaud baudRate;							//波特率
	IDParity parity;							//校验位
	IDDatabits databits;						//数据位
	IDStopbits stopbits;						//停止位
	STRUCT_ID_SERIAL_PORT_COMMUNICATION()
	{
		status = false;
		baudRate = ID_BAUD_CBR_9600;
		parity = ID_PARITY_NONE;
		databits = ID_DATABITS_8BIT;
		stopbits = ID_STOPBITS_ONE;
	}
}
IDSerialPortCommunication;

/*
*键盘输出
*/
typedef struct STRUCT_ID_KEYBOARD_CONFIG
{
	bool status;
	STRUCT_ID_KEYBOARD_CONFIG()
	{
		status = false;
	}
}
IDKeyboardConfig;

/*
*EIP配置
*/
typedef struct STRUCT_ID_EIP_CONFIG
{
	bool enable;
	bool resultSwap;//结果交换
	unsigned int inputSize;//输入组件大小
	unsigned int outputSize;//输出组件大小
	unsigned int resultTimeout;//结果超时
	STRUCT_ID_EIP_CONFIG()
	{
		enable = false;
		resultSwap = false;
		inputSize = 200;
		outputSize = 200;
		resultTimeout = 1000;
	}
}
IDEipConfig;

/*
*modbus通讯配置,对应串口参数配置使用串口通讯中数据
*/
typedef struct STRUCT_ID_MODBUS_CONFIG
{
	bool status;								//使能
	IDModbusRole role;							//角色,主站/从站
	IDModbusConnectionType connectionType;		//连接类型
	string tcpServerIp;							//做主站是连接从站IP
	unsigned int tcpPort;						//tcp端口
	unsigned int timeout;						//超时时间
	unsigned int retriesNum;					//重试次数
	unsigned int serverAddress;					//服务器地址
	IDModbusFunction function;					//数据功能模块
	unsigned int startAddress;					//开始地址
	bool resultSwap;                            //数据交换
	unsigned int resultTimeout;                 //结果超时
	STRUCT_ID_MODBUS_CONFIG()
	{
		status = false;
		role = ID_MODBUS_ROLE_MASTER;
		connectionType = ID_MODBUS_CONNECTION_TCP;
		tcpServerIp = "127.0.0.1";
		tcpPort = 512;
		timeout = 3000;
		retriesNum = 300;
		serverAddress = 0;
		function = ID_MODBUS_FUNCTION_HOLDING_REGISTERS;
		startAddress = 0;
		resultSwap = false;
		resultTimeout = 1000;
	}
}
IDModbusConfig;

/*
*profinet通讯配置
*/
typedef struct STRUCT_ID_PROFINET_CONFIG
{
	bool enable;								//使能
	bool serialModule;							//串口模块
	string ipAddress;							//IP模块地址
	bool resultSwap;							//数据交换
	unsigned int resultSize;					//结果大小(字节Bytes)
	unsigned int resultTimeout;					//结果超时时间(ms)

	STRUCT_ID_PROFINET_CONFIG()
	{
		enable = false;
		serialModule = false;
		ipAddress = "127.0.0.1";
		resultSwap = false;
		resultSize = 200;
		resultTimeout = 1000;
	}
}
IDProfinetConfig;

typedef struct STRUCT_ID_FTP_SAVE_POLICY
{
	IDFtpSaveStrategy saveStrategy;   // 保存策略
	int frameIndex;                   // 指定帧号（仅当策略为保存指定帧时使用）
	int rangeStartFrame;              // 起始帧号（仅当策略为保存指定范围帧时使用）
	int rangeEndFrame;                // 结束帧号（仅当策略为保存指定范围帧时使用）
	STRUCT_ID_FTP_SAVE_POLICY()
	{
		saveStrategy = ID_FTP_SAVE_STRATEGY_ALL;
		frameIndex = 1;
		rangeStartFrame = 0;
		rangeEndFrame = 0;
	}
} 
IDFTPSavePolicy;


/*
*FTP配置信息
*/
typedef struct STRUCT_ID_FTP_CONFIG
{
	bool status;								//使能
	bool isLocal;								//本地保存		
	string iPAddress;							//服务器IP
	unsigned int port;							//服务器端口
	string username;							//用户名
	string password;							//密码
	IDImageFormat imageformat;					//图像格式
	unsigned int compressionRate;				//压缩率
	unsigned int maxImageCount;					//最大保存张数
	string filePath;							//图像路径
	string defaultFileName;						//默认文件名
	string localSavePath;						//本地保存路径
	bool containsBarcodeDateEnable;				//包含时间戳
	bool containsNumberEnable;					//包含序号
	bool containsFrameNumberEnable;             //包含帧号
	bool isDecodingResultNaming;				//包含结果
	bool containsBarcodeIDEnable;				//ID命名
	bool containsTriggerSequenceEnable;         //触发号命令
	string sendCondition;						//发送条件
	IDFTPSavePolicy savePolicy;                 //存图策略
	bool resultRenderingEnable;                 //结果渲染使能
	bool boundingBoxRenderingEnable;            //定位框渲染使能
	STRUCT_ID_FTP_CONFIG()
	{
		status = false;
		isLocal = true;
		iPAddress = "127.0.0.1";
		port = 2121;
		username = "ftp";
		password = "123456";
		imageformat = ID_IMAGE_FORMAT_BMP;
		compressionRate = 6;
		maxImageCount = 50;
		filePath = "";
		localSavePath = "/root/solution/NG_Image";
		defaultFileName = "image";
		containsBarcodeDateEnable = true;
		containsNumberEnable = false;
		containsFrameNumberEnable = false;
		isDecodingResultNaming = false;
		containsBarcodeIDEnable = false;
		containsTriggerSequenceEnable = false;
		sendCondition = "NG send";
		resultRenderingEnable = false;
		boundingBoxRenderingEnable = false;
	}

}
IDFtpConfig;

/*
*监控HTTP配置
*/
typedef struct STRUCT_ID_WEBPAGE_CONFIG
{
	bool status;								//使能
	int port;									//端口
	int imageQuality;							//图像质量
	bool resultDispaly;							//结果展示
	bool imageDisplay;							//图像展示
	string displayInfo;							//显示信息
	STRUCT_ID_WEBPAGE_CONFIG()
	{
		status = false;
		port = 8080;
		imageQuality = 60;
		resultDispaly = true;
		imageDisplay = true;
		displayInfo = "";
	}
}
IDWebpageConfig;
/*
* FINS通讯配置
*/
typedef struct STRUCT_ID_FINS_CONFIG
{
	bool status;								//使能
	bool isTcp;									//TCP/UDP
	string serverIp;							//服务器IP
	unsigned int port;							//服务器端口
	unsigned int startAddress;					//开始地址
	bool resultSwap;                            //数据交换
	unsigned int resultSize;					//结果大小(字节Bytes)
	unsigned int resultTimeout;                 //结果超时(ms)
	STRUCT_ID_FINS_CONFIG()
	{
		status = false;
		isTcp = true;
		serverIp = "0.0.0.0";
		port = 9600;
		startAddress = 0;
		resultSwap = false;
		resultSize = 200;
		resultTimeout = 1000;
	}
}
IDFinsConfig;

/*
* mcConfig 配置
*/
typedef struct STRUCT_ID_MC_CONFIG
{
	bool isEnabled;                        // 使能
	bool isUdpCommunication;               // UDP 通信
	int brandModel;                        // 品牌型号
	int dataFormat;                        // 数据格式
	std::string ipAddress;                 // IP 地址
	int port;                              // 端口
	int startAddress;                      // 开始地址
	bool isResultSwapped;                  // 结果交换
	unsigned int resultSizeBytes;          // 结果大小（字节）
	unsigned int resultTimeoutMs;          // 结果超时（毫秒）

	STRUCT_ID_MC_CONFIG()
	{
		isEnabled = false;
		isUdpCommunication = false;
		brandModel = 0;
		dataFormat = 0;
		ipAddress = "";
		port = 0;
		startAddress = 0;
		isResultSwapped = false;
		resultSizeBytes = 0;
		resultTimeoutMs = 0;
	}
} 
IDMcConfig;

/*
* udpConfig 配置
*/
typedef struct STRUCT_ID_UDP_CONFIG
{
	bool isEnabled;                        // 使能
	int port;                              // 端口
	std::string ipAddress;                 // IP 地址

	STRUCT_ID_UDP_CONFIG()
	{
		isEnabled = false;
		port = 0;
		ipAddress = "";
	}
} 
IDUdpConfig;

/*
* Http通讯配置
*/
typedef struct STRUCT_ID_HTTP_CONFIG
{
	bool status;
	IDHttpMethod method;
	string httpURL;
	STRUCT_ID_HTTP_CONFIG()
	{
		status = false;
		method = ID_HTTP_METHOD_POST;
		httpURL = "";
	}
}
IDHttpConfig;

/*
*组网数据配置
*/
typedef struct STRUCT_ID_NETWORKING_CONFIG
{
	bool networkingEnable;								//组网启用
	bool isMaster;										//是否是主机
	unsigned int communitionPort;						//连接端口
	unsigned int masterTimeout;							//主机超时
	unsigned int masterMaxConnectNumber;				//主机最大被连接数
	unsigned int slaveID;								//从机ID
	bool isTriggerSlave;								//是否触发从机
	string masterIP;									//主机IP
	bool isReceiveTrigger;								//是否接受主机触发
	unsigned int triggerDelayTime;						//触发延时
	bool ConnectionStatus;								//连接状态
	bool deviceRoiPlaceholder;							//设备ROI补齐占位

	STRUCT_ID_NETWORKING_CONFIG()
	{
		networkingEnable = false;
		isMaster = true;
		communitionPort = 5128;
		masterTimeout = 1500;
		masterMaxConnectNumber = 8;
		slaveID = 1;
		isTriggerSlave = false;
		masterIP = "127.0.0.1";
		isReceiveTrigger = false;
		triggerDelayTime = 1;
		ConnectionStatus = false;
		deviceRoiPlaceholder = false;
	}
}
IDNetworkingConfig;
#pragma pack( pop, temp )
/************************************************************************************************************/


#endif //IDVIEWERDEFINES_H
