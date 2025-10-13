#!/usr/bin/python

import os
import ctypes
from ctypes import *

import platform, struct
current_dir = os.path.dirname(os.path.abspath(__file__))
dll_path = os.path.join(current_dir, "x64","IDViewerCSDK.dll")
try:
    idviewer_lib = cdll.LoadLibrary(dll_path)
except OSError as e:
    print(f"无法加载 DLL: {e}")
    print(f"尝试加载的 DLL 路径: {dll_path}")
    raise

import ctypes
from ctypes import c_void_p, c_char_p, c_int, c_long, c_uint, c_bool, c_float, c_double, POINTER, Structure, c_char, c_ubyte, c_size_t

# 定义句柄类型
IDImageHandle = c_void_p
IDDeviceHandle = c_void_p
IDDevicesListHandle = c_void_p
IDDecodeInfoHandel = c_void_p
IDDecodeROIInfoHandle = c_void_p
IDImageTypeHandel = c_void_p

# 新增句柄类型
VarPointHandle = c_void_p
VarFlagsHandle = c_void_p
IDVariableHandle = c_void_p
IDCodeParamHandle = c_void_p
IDGeneralParamHandle = c_void_p

# 定义回调函数类型
IDCallback_resultNotify = ctypes.CFUNCTYPE(None, IDDeviceHandle, IDImageHandle, IDDecodeInfoHandel)
IDCallback_resultNotify_Image = ctypes.CFUNCTYPE(None, IDDeviceHandle, IDImageHandle)
IDCallback_eventNotify = ctypes.CFUNCTYPE(None, IDDeviceHandle, ctypes.c_long)

#*******************************返回值对应错误码*******************************************************
ID_OK                                                                           = 0       		#成功
ID_ERROR_ALREADY_INIT															= 146000010				#已经初始化
ID_ERROR_NOT_INIT																= 146000011				#未初始化
ID_ERROR_CREATE_DEVICE_INFO_NOT_EXSIST											= 146000012				#当前创建设备不存在
ID_ERROR_SET_IP_DEVICE_ALREADY_CREATED											= 146000013				#当前设置IP设备已经创建
ID_ERROR_DEVICE_HAVE_OPENED														= 146000014				#设备已经打开
ID_ERROR_OPEN_DEVICE_CONNECT_PARAMS_ERROR										= 146000015				#打开设备连接参数错误
ID_ERROR_OPEN_DEVICE_CONNECT_IS_CREATE											= 146000016				#打开设备连接已经创建
ID_ERROR_OPEN_DEVICE_CONNECT_SOCKET_FAILED										= 146000017				#打开设备连接建立失败
ID_ERROR_OPEN_DEVICE_CONNECT_FAILED												= 146000018				#打开设备连接失败
ID_ERROR_DEVICE_NOT_OPEN														= 146000019				#设备未打开
ID_ERROR_DEVICE_IS_RUNNING														= 146000020				#设备已经在运行模式
ID_ERROR_DEVICE_IS_DEBUGGING													= 146000021				#设备已经在调试模式
ID_ERROR_DEVICE_QUERY_HARDWARE_INFO_FAILED										= 146000022				#获取设备硬件信息失败
ID_ERROR_OPEN_DEVICE_CREATE_DATA_RECEIVED_FAILED								= 146000023				#打开设备接收数据服务创建失败
ID_ERROR_OPEN_DEVICE_SOLUTION_MANAGER_CONNECTION_FAILED							= 146000024				#打开设备时连接方案管理工具失败
ID_ERROR_SOLUTION_MANAGER_TIMEOUT												= 146000025				#方案管理类超时
ID_ERROR_SOLUTION_MANAGER_CAN_NOT_DELETE_CURRENT_SOLUTION						= 146000026				#不能删除当前方案
ID_ERROR_SOLUTION_MANAGER_CURRENT_SOLUTION_NOT_EXISTED							= 146000027				#当前方案不存在
ID_ERROR_SET_IP_ADDRESS_INVALID													= 146000028				#设置IP地址不合法
ID_ERROR_SET_IP_MASK_INVALID													= 146000029				#设置子网掩码地址不合法
ID_ERROR_SET_IP_GATEWAY_INVALID													= 146000030				#设置网关地址不合法
ID_ERROR_SET_IP_ADDRESS_GATEWAY_NOT_IN_SAME_SUBNET								= 146000031				#设置的IP地址和网关不在同一网段
ID_ERROR_SET_IP_ADDRESS_ALREADY_EXISTED											= 146000032				#设置的IP已经存在
ID_ERROR_SOLUTION_MANAGER_SOLUTION_NAME_INVALID									= 146000033				#方案名称非法,不能包含<>:\"/\\|?*
ID_ERROR_SET_PARAMS_CAN_NOT_WHEN_RUNNING											= 146000034				#运行中不能设置该参数
ID_ERROR_SET_PARAMS_ROI_NOT_EXISTED													= 146000035				#设置的ROI不存在
ID_ERROR_DEBUG_RESPONSE_TYPE_ERROR													= 146000036				#调试反馈信息类型不匹配
ID_ERROR_DEVICE_TYPE_NO_SUCH_FUNCTION												= 146000037				#当前设备类型没有该功能
ID_ERROR_DEBUG_GET_FOCUS_FAILED														= 146000038				#获取焦距失败
ID_ERROR_DEBUG_AUTO_FOCUS_FAILED													= 146000039				#自动对焦失败
ID_ERROR_SOLUTION_LOAD_CONTENT_ERROR												= 146000040				#方案内容解析失败
ID_ERROR_SOLUTION_PARAMS_INDEX_ERROR												= 146000041				#参数组错误
ID_ERROR_SOLUTION_ILLUMINAN_INDEX_ERROR												= 146000042				#光源通道错误
ID_ERROR_SOLUTION_ILLUMINAN_BRIGHTNESS_VALUE_ERROR									= 146000043				#光源通道亮度错误
ID_ERROR_SOLUTION_DOWNLOAD_ERROR													= 146000044				#当前方案下载失败
ID_ERROR_IMAGE_CAPTURE_TIMEOUT                                                  	= 146000045               #抓图超时
ID_ERROR_ROI_ADD_LIMIT_REACHED												    	= 146000046               #ROI添加上限已达到
ID_ERROR_SET_PARAMS_CODETYPE_NOT_EXISTED											= 146000047				#删除的码制不存在
ID_ERROR_DEVICE_NOT_IN_FREE_ACQUISITION_MODE										= 146000048				#相机未处于自由采集模式
ID_ERROR_SET_PARAMS_OCR_NOT_EXISTED													= 146000049				#删除的OCR不存在
ID_ERROR_CONFIG_LOAD_CONTENT_ERROR									     			= 146000050				#配置内容解析失败
ID_ERROR_CONFIG_ITEM_NOT_EXISTED									     			= 146000051				#配置项不存在
ID_ERROR_CONFIG_ITEM_SET_FAILED                                                 	= 146000052               #配置项设置失败
ID_ERROR_CONFIG_ITEM_GET_FAILED                                                 	= 146000053               #配置项获取失败
ID_ERROR_DO_ADD_LIMIT_RECHED                                                    	= 146000054               #DO添加上限已达到
ID_ERROR_TRIGGER_SOURCE_NO_EXISTED                                              	= 146000055               #触发源不存在
ID_ERROR_PARAM_NO_FOUND                                                         	= 146000056               #参数不存在
ID_ERROR_PARAM_POSITION_INVALID                                                 	= 146000057               #参数坐标异常
ID_ERROR_SET_PARAMS_CAN_NOT_WHEN_DEBUGING											= 146000058				#调试中不能设置该参数
ID_ERROR_DI_ADD_LIMIT_RECHED                                                    	= 146000059               #DI添加上限已达到
ID_ERROR_CANNOT_DISABLE_LAST_ENABLED_PARAMS_GROUP                               	= 146000060               #不能禁用最后一个已启用的参数组
ID_ERROR_DEVICE_NOT_DEBUGGING														= 146000061		        #当前设备未处于调试模式
ID_ERROR_ENVIRONMENT_VARIABLE_EXISTS                                            	= 146000062               #环境变量已存在
ID_ERROR_ENVIRONMENT_VARIABLE_NOT_FOUND                                         	= 146000063               #环境变量不存在
ID_ERROR_INVALID_PARAM                                                          	= 146000064               #参数值异常

# 消息ID定义
ID_MSG_DEVICE_CONNECTION_ESTABLISHED = 1
ID_MSG_DEVICE_CONNECTION_CLOSED = 2

# 定义枚举类型
class IDImageType(ctypes.c_int):
    ID_IMAGE_8U = 0
    ID_IMAGE_8S = 1
    ID_IMAGE_16U = 2
    ID_IMAGE_16S = 3
    ID_IMAGE_32S = 4
    ID_IMAGE_32F = 5
    ID_IMAGE_64F = 6

class IDCodeType(ctypes.c_int):
    ID_CODETYPE_UNKNOWN = 0x0
    ID_CODETYPE_CODE39 = 0x1
    ID_CODETYPE_CODE128 = 0x2
    ID_CODETYPE_EAN8 = 0x4
    ID_CODETYPE_EAN13 = 0x8
    ID_CODETYPE_UPC_A = 0x10
    ID_CODETYPE_UPC_E = 0x20
    ID_CODETYPE_CODE93 = 0x40
    ID_CODETYPE_ITF = 0x80
    ID_CODETYPE_GS1_128 = 0x100
    ID_CODETYPE_GS1_DATABAR_EXPANDED = 0x200
    ID_CODETYPE_GS1_DATABAR = 0x400
    ID_CODETYPE_GS1_DATABAR_STACKED = 0x600
    ID_CODETYPE_GS1_DATABAR_EXPANDED_STACKED = 0x800
    ID_CODETYPE_GS1_DATABAR_LINITED = 0x1000
    ID_CODETYPE_PHARMACODE = 0x2000
    ID_CODETYPE_MSI = 0x4000
    ID_CODETYPE_PLESSEY = 0x8000
    ID_CODETYPE_CODEBAR = 0x10000
    ID_CODETYPE_INT2OF5 = 0x20000
    ID_CODETYPE_STD2OF5 = 0x40000
    ID_CODETYPE_MTX2OF5 = 0x80000
    ID_CODETYPE_DATAMATRIX = 0x04000000
    ID_CODETYPE_QRCODE = 0x08000000
    ID_CODETYPE_PDF417 = 0x010000000
    ID_CODETYPE_MICROQR = 0x020000000
    ID_CODETYPE_AZTEC = 0x040000000
    ID_CODETYPE_VERICODE = 0x080000000

# MC通信PLC型号
class IDMcBrandModel(ctypes.c_int):
    ID_MC_BRAND_L = 0
    ID_MC_BRAND_Q = 1
    ID_MC_BRAND_R = 2
    ID_MC_BRAND_A = 4
    ID_MC_BRAND_FX3U = 5
    ID_MC_BRAND_FX5U = 6

# MC通信数据格式
class IDMcDataFormat(ctypes.c_int):
    ID_MC_DATA_BIN = 0
    ID_MC_DATA_ASCII = 1

# 触发模式
class IDTriggerModel(ctypes.c_int):
    ID_TRIGGER_HOLD_MODEL_SINGLE_FRAME = 0  # 单帧触发
    ID_TRIGGER_HOLD_MODEL_MULTI_FRAME = 1   # 多帧触发
    ID_TRIGGER_HOLD_MODEL_HOLD = 2          # 持续触发
    ID_TRIGGER_HOLD_MODEL_READ_SUCCESS = 3  # 读取成功触发

# 信号保持条件
class IDTriggerSignalHoldCondition(ctypes.c_int):
    ID_TRIGGER_HOLD_CONDITION_TIMES = 0     # 时间
    ID_TRIGGER_HOLD_CONDITION_FRAMES = 1    # 采集帧数

# 触发源
class IDTriggerSource(ctypes.c_int):
    ID_TRIGGER_SOURCE_SOFT = 0              # 软件触发
    ID_TRIGGER_SOURCE_AUTO = 1              # 自动触发
    ID_TRIGGER_SOURCE_TCP_SERVER = 2        # tcp服务器触发
    ID_TRIGGER_SOURCE_TCP_CLIENT = 3        # tcp客户端触发
    ID_TRIGGER_SOURCE_UDP = 4               # UDP触发
    ID_TRIGGER_SOURCE_SERIAL_PORT = 5       # 串口触发
    ID_TRIGGER_SOURCE_MODBUS = 6            # modbus触发
    ID_TRIGGER_SOURCE_EIP = 7               # EIP触发
    ID_TRIGGER_SOURCE_PROFINET = 8         # profinet触发
    ID_TRIGGER_SOURCE_FINS = 9              # Fins协议触发
    ID_TRIGGER_SOURCE_MC = 10              # MC触发
    ID_TRIGGER_SOURCE_ETHERCAT = 11         # Ethercat
    ID_TRIGGER_SOURCE_NETWORKING = 12      # 网络触发
    ID_TRIGGER_SOURCE_HARDWARE = 13        # 硬件触发

# 硬件触发极性
class IDTriggerPolarity(ctypes.c_int):
    ID_HARDWARE_TRRIGER_LOW_LEVEL = 0      # 低电平
    ID_HARDWARE_TRRIGER_HIGH_LEVEL = 1      # 高电平
    ID_HARDWARE_TRRIGER_RISING_EDEG = 2     # 上升沿
    ID_HARDWARE_TRRIGER_FALLING_EDEG = 3    # 下降沿

# 串口波特率
class IDBaud(ctypes.c_int):
    ID_BAUD_CBR_110 = 0
    ID_BAUD_CBR_300 = 1
    ID_BAUD_CBR_600 = 2
    ID_BAUD_CBR_1200 = 3
    ID_BAUD_CBR_2400 = 4
    ID_BAUD_CBR_4800 = 5
    ID_BAUD_CBR_9600 = 6
    ID_BAUD_CBR_14400 = 7
    ID_BAUD_CBR_19200 = 8
    ID_BAUD_CBR_38400 = 9
    ID_BAUD_CBR_56000 = 10
    ID_BAUD_CBR_57600 = 11
    ID_BAUD_CBR_115200 = 12
    ID_BAUD_CBR_128000 = 13
    ID_BAUD_CBR_256000 = 14

# 串口校验位
class IDParity(ctypes.c_int):
    ID_PARITY_NONE = 0                     # 无
    ID_PARITY_ODD = 1                       # 奇校验
    ID_PARITY_EVEN = 2                     # 偶校验

# 串口数据位
class IDDatabits(ctypes.c_int):
    ID_DATABITS_5BIT = 0
    ID_DATABITS_6BIT = 1
    ID_DATABITS_7BIT = 2
    ID_DATABITS_8BIT = 3

# 串口停止位
class IDStopbits(ctypes.c_int):
    ID_STOPBITS_ONE = 0                    # 1
    ID_STOPBITS_TWO = 2                    # 2

# 图像格式
class IDImageFormat(ctypes.c_int):
    ID_IMAGE_FORMAT_JPG = 0
    ID_IMAGE_FORMAT_PNG = 1
    ID_IMAGE_FORMAT_BMP = 2
    ID_IMAGE_FORMAT_RANDERING_JPG = 3      # 渲染图JPG
    ID_IMAGE_FORMAT_RANDERING_PNG = 4      # 渲染图PNG
    ID_IMAGE_FORMAT_RANDERING_BMP = 5      # 渲染图BMP

# FTP发送模式
class IDFtpSendModel(ctypes.c_int):
    ID_FTP_SEND_MODEL_NOT = 0               # 不发送
    ID_FTP_SEND_MODEL_ON_NG_TRIGGER = 1    # 触发NG发送
    ID_FTP_SEND_MODEL_NG = 2               # NG发送
    ID_FTP_SEND_MODEL_ALL = 3               # 全部发送
    ID_FTP_SEND_MODEL_CONDITION = 4         # 指定条件

# FTP保存策略
class IDFtpSaveStrategy(ctypes.c_int):
    ID_FTP_SAVE_STRATEGY_ALL = 0            # 全部帧
    ID_FTP_SAVE_STRATEGY_LATEST = 1         # 最新帧
    ID_FTP_SAVE_STRATEGY_SPECIFIC_INDEX = 2 # 指定帧
    ID_FTP_SAVE_STRATEGY_SPECIFIC_RANGE = 3 # 指定范围

# HTTP发送方式
class IDHttpMethod(ctypes.c_int):
    ID_HTTP_METHOD_POST = 0
    ID_HTTP_METHOD_GET = 1

# 排序规则
class IDSortOrder(ctypes.c_int):
    ID_SORT_ORDER_ROI_ASC = 0              # ROI 升序
    ID_SORT_ORDER_ROI_DESC = 1             # ROI 降序
    ID_SORT_ORDER_CENTERX_ASC = 2           # 中心点 X 升序
    ID_SORT_ORDER_CENTERX_DESC = 3         # 中心点 X 降序
    ID_SORT_ORDER_CENTERY_ASC = 4          # 中心点 Y 升序
    ID_SORT_ORDER_CENTERY_DESC = 5         # 中心点 Y 降序
    ID_SORT_ORDER_CODEVALUE_ASC = 6        # 码值升序
    ID_SORT_ORDER_CODEVALUE_DESC = 7       # 码值降序

# 过滤模式
class IDFilterMode(ctypes.c_int):
    ID_FILTER_MODE_REGULAR = 0              # 普通过滤
    ID_FILTER_MODE_REGEX = 1               # 正则表达式

# modbus角色
class IDModbusRole(ctypes.c_int):
    ID_MODBUS_ROLE_MASTER = 0
    ID_MODBUS_ROLE_SLAVE = 1

# modbus连接类型
class IDModbusConnectionType(ctypes.c_int):
    ID_MODBUS_CONNECTION_TCP = 0
    ID_MODBUS_CONNECTION_COM_RTU = 1

# modbus功能码
class IDModbusFunction(ctypes.c_int):
    ID_MODBUS_FUNCTION_COILS = 2           # 线圈
    ID_MODBUS_FUNCTION_HOLDING_REGISTERS = 4 # 保持寄存器

# 代码类别
class IDCodeCategory(ctypes.c_int):
    ID_CATEGORY_UNKNOWN = 0x0              # 未知类型
    ID_CATEGORY_LINEAR_BARCODE = 0x1       # 一维码 (Linear Barcode)
    ID_CATEGORY_QR_CODE = 0x2             # QR 二维码 (QR Code)
    ID_CATEGORY_MICROQR_CODE = 0x3        # MicroQR 二维码 (MicroQR)
    ID_CATEGORY_DATAMATRIX_CODE = 0x4     # Data Matrix 二维码 (Data Matrix Code)
    ID_CATEGORY_STACKED_BARCODE = 0x8     # 堆叠码 (Stacked Barcode)

# DI输入源
class IDDiInputSource(ctypes.c_int):
    INPUT_SOURCE_TRIGGER = 0               # 触发模式
    INPUT_SOURCE_PRESET_COMPARE = 1        # 对比预设模式

# DO事件源
class IDDoEventSource(ctypes.c_int):
    EVENT_SOURCE_OFF = 0                   # 关
    EVENT_SOURCE_ACQUISITION_START = 1     # 采图开始
    EVENT_SOURCE_ACQUISITION_STOP = 2      # 采图结束
    EVENT_SOURCE_EXPOSURE_START = 3        # 曝光开始
    EVENT_SOURCE_NOCODE_READ = 4           # 读码 NG 时
    EVENT_SOURCE_READ_SUCCESS = 5          # 读码 OK 时
    EVENT_SOURCE_CONDITION_SELECTED = 6    # 条件选择
    EVENT_SOURCE_DATA_COMPARE_SUCCESS = 7  # 数据对比成功
    EVENT_SOURCE_DATA_COMPARE_FAIL = 8     # 数据对比失败

# OCR模式
class IDOCRMode(ctypes.c_int):
    OCR_MODE_PURE_RECOGNITION = 0          # 纯字符识别模式
    OCR_MODE_TRACKING_DECODING = 1         # 跟踪算法解码模式

# 代码类型限制模式
class IDCodeTypeLimitMode(ctypes.c_int):
    CODE_TYPE_LIMIT_AUTO = 0               # 自动适应
    CODE_TYPE_LIMIT_QRCODE = 1             # 二维码适应
    CODE_TYPE_LIMIT_BARCODE = 2            # 一维码适应
    CODE_TYPE_LIMIT_STACKEDCODE = 3        # 堆叠码适应
    CODE_TYPE_LIMIT_DISABLE = 4            # 不限制

# 对焦位置模式
class IDFocusPositionMode(ctypes.c_int):
    FOCUS_POSITION_MODE_DISABLED = 0       # 不启用对焦位置调节
    FOCUS_POSITION_MODE_ENABLED = 1        # 启用对焦位置调节

# 环境变量类型
class IDEnvironmentVariable(ctypes.c_int):
    ID_ENVIRONMENT_VARIABLE_INT = 0
    ID_ENVIRONMENT_VARIABLE_BOOL = 1
    ID_ENVIRONMENT_VARIABLE_STRING = 2
    ID_ENVIRONMENT_VARIABLE_POINT = 3

# 通用参数类型
class IDGeneralParamsType(ctypes.c_int):
    GP_UNDEFINED = 0
    GP_NUM = 1
    GP_STRING = 2
    GP_BOOL = 3
    GP_POINT = 4
    GP_NUM_ARRAY = 5
    GP_STRING_ARRAY = 6
    GP_BOOL_ARRAY = 7
    GP_POINT_ARRAY = 8
    GP_UCHAR = 9
    GP_FLOAT = 10
    GP_USHORT = 11
    GP_UINT = 12
    GP_ULONG = 13
    GP_SHORT = 14
    GP_INT = 15
    GP_FLAGS = 16
    GP_LONG = 17

class IDGeneralParamsName(ctypes.c_int):
    ID_PARAM_FILTER_PREVENT_DUPLICATE = 0                    # 重复过滤
    ID_PARAM_FILTER_PREVENT_DUPLICATE_ENABLE = 1             # 重复过滤使能
    ID_PARAM_FILTER_HISTORY_TIMES = 2                        # 历史过滤
    ID_PARAM_FILTER_HISTORY_TIMES_ENABLE = 3                 # 历史过滤使能
    ID_PARAM_FILTER_READ_THRESHOLD = 4                       # 阈值过滤
    ID_PARAM_FILTER_READ_THRESHOLD_ENABLE = 5                # 阈值过滤使能
    ID_PARAM_FILTER_REMOVE_DUPLICATE_ENABLE = 6              # 去除重复使能
    ID_PARAM_FILTER_FRAME_DUPLICATE_ENABLE = 7               # 逐帧过滤使能
    ID_PARAM_FILTER_ANGLE_INIT = 8                           # 角度初始值
    ID_PARAM_FILTER_ANGLE_OFFSET = 9                         # 角度偏移值
    ID_PARAM_FILTER_ANGLE_ENABLE = 10                        # 角度使能
    ID_PARAM_COMPARE_CONTROL_ENABLE = 11                     # 比对使能
    ID_PARAM_COMPARE_RULE = 12                               # 比对规则
    ID_PARAM_COMPARE_PRESET_DATA = 13                        # 预设数据
    ID_PARAM_COMPARE_START_POSITION = 14                     # 起始位置
    ID_PARAM_COMPARE_DIGITS = 15                             # 比对数
    ID_PARAM_DATACONFIG_NOREAD = 16                          # 无读补齐配置
    ID_PARAM_DATACONFIG_NOREAD_ENABLE = 17                   # 无读补齐使能
    ID_PARAM_DATACONFIG_CONDITION = 18                       # 输出条件
    ID_PARAM_DATACONFIG_CONDITION_ENABLE = 19                # 输出条件使能
    ID_PARAM_DATACONFIG_FORMAT_INFO = 20                     # 数据处理格式化内容
    ID_PARAM_DATACONFIG_HEAD_INFO = 21                       # 起始插入
    ID_PARAM_DATACONFIG_TAIL_INFO = 22                       # 结尾插入
    ID_PARAM_DATACONFIG_ENTER_ENABLE = 23                    # 结束回车符使能
    ID_PARAM_DATACONFIG_LINEFEED_ENABLE = 24                 # 结束换行符使能
    ID_PARAM_DATACONFIG_FALSE_INFO = 25                      # 输出条件不满足时输出
    ID_PARAM_DATACONFIG_HEX_ENABLE = 26                      # 输出16进制使能
    ID_PARAM_DATACONFIG_EMPTY_SEND_ENABLE = 27               # 发送空结果使能
    ID_PARAM_DATACONFIG_INSTANT_OUTPUT_ENABLE = 28           # 立即输出使能
    ID_PARAM_DATACONFIG_POSITION_RULES = 29                  # 排序规则
    ID_PARAM_DATACONFIG_ONE_BY_ONE_ENABLE = 30               # OneByOne使能
    ID_PARAM_DATACONFIG_ONE_BY_ONE_PERIOD = 31               # OneByOne周期
    ID_PARAM_QUALITY_BARCODE_15416 = 32                      # 条形码质量(15416标准)
    ID_PARAM_QUALITY_QR_CODE_15415 = 33                      # 二维码质量(15415标准)
    ID_PARAM_QUALITY_QR_CODE_29158 = 34                      # 二维码质量(29158标准)
    ID_PARAM_QUALITY_DATAMATRIX_15415 = 35                   # 数据矩阵质量(15415标准)
    ID_PARAM_QUALITY_DATAMATRIX_29158 = 36                   # 数据矩阵质量(29158标准)
    ID_PARAM_QUALITY_DATAMATRIX_9132 = 37                    # 数据矩阵质量(9132标准)
    ID_PARAM_QUALITY_DATAMATRIX_T100701 = 38                 # 数据矩阵质量(T100701标准)
    ID_PARAM_QUALITY_PDF417_15415 = 39                       # PDF417条码质量(15415标准)
    ID_PARAM_QUALITY_MODE = 40                               # 条码刻印验证模式,0:标准模式,1:OPT模式
    ID_PARAM_TRIGGER_STATUS = 41                             # 触发状态
    ID_PARAM_TRIGGER_DELAY = 42                              # 触发延时
    ID_PARAM_TRIGGER_MODLE = 43                              # 触发模式
    ID_PARAM_TRIGGER_DURATION = 44                           # 触发持续时间
    ID_PARAM_TRIGGER_CODE_NUM = 45                           # 触发解码数
    ID_PARAM_TRIGGER_SOURCE = 46                             # 触发源
    ID_PARAM_TRIGGER_STATISTIC_BY_NUM_ENABLE = 47            # 码数目统计使能
    ID_PARAM_TRIGGER_CONDITION_MODE = 48                     # 按时间/帧触发
    ID_PARAM_TRIGGER_TRIGGER_INTERVAL = 49                   # 自动触发间隔
    ID_PARAM_TRIGGER_CACHE_ENABLE = 50                       # 触发缓存使能
    ID_PARAM_TRIGGER_ENABLE_CODE_NUM_RESTRICT = 51           # 码数目限制开启
    ID_PARAM_TRIGGER_FRAMES = 52                             # 帧数
    ID_PARAM_HARDWARE_TRIGGER_DEBOUNCETIME = 53              # 消抖时间
    ID_PARAM_HARDWARE_TRIGGER_POLARITY = 54                  # 触发极性
    ID_PARAM_HARDWARE_TRIGGER_CODE_NUM_ENABLE = 55           # 启用最大码数目使能
    ID_PARAM_HARDWARE_TRIGGER_CODE_NUM = 56                  # 解码数
    ID_PARAM_HARDWARE_TRIGGER_TIMEOUT = 57                   # 超时时间
    ID_PARAM_HARDWARE_TRIGGER_STATISTIC_BY_NUM_ENABLE = 58   # 硬件触发码数目使能
    ID_PARAM_TCPSEVER_TRIGGER_PORT = 59                      # tcp服务器端口
    ID_PARAM_TCPSEVER_TRIGGER_START_CMD = 60                 # tcp服务器开始触发指令
    ID_PARAM_TCPSEVER_TRIGGER_STOP_CMD = 61                  # tcp服务器停止触发指令
    ID_PARAM_TCPSEVER_TRIGGER_IS_FUZZY_MATCH_ENABLE_CMD = 62 # tcp服务器启用模糊匹配
    ID_PARAM_TCPSEVER_TRIGGER_HEX_ENABLE = 63                # tcp服务器16进制使能
    ID_PARAM_TCPCLIENT_TRIGGER_PORT = 64                     # tcp客户端端口
    ID_PARAM_TCPCLIENT_TRIGGER_IP = 65                       # tcp客户端IP
    ID_PARAM_TCPCLIENT_TRIGGER_START_CMD = 66                # tcp客户端开始触发指令
    ID_PARAM_TCPCLIENT_TRIGGER_STOP_CMD = 67                 # tcp客户端停止触发指令
    ID_PARAM_TCPCLIENT_TRIGGER_HEARTBEAT_ENABLE = 68         # tcp客户端心跳使能
    ID_PARAM_TCPCLIENT_TRIGGER_HEARTBEAT_CMD = 69            # tcp客户端心跳指令
    ID_PARAM_TCPCLIENT_TRIGGER_HEARTBEAT_PERIOD = 70         # tcp客户端心跳周期
    ID_PARAM_TCPCLIENT_TRIGGER_IS_FUZZY_MATCH_ENABLE_CMD = 71 # tcp客户端启用模糊匹配
    ID_PARAM_TCPCLIENT_TRIGGER_HEX_ENABLE = 72               # tcp客户端16进制使能
    ID_PARAM_UDP_TRIGGER_PORT = 73                           # udp触发端口
    ID_PARAM_UDP_TRIGGER_START_CMD = 74                      # udp触发开始指令
    ID_PARAM_UDP_TRIGGER_STOP_CMD = 75                       # udp触发停止指令
    ID_PARAM_UDP_TRIGGER_IS_FUZZY_MATCH_ENABLE_CMD = 76      # udp触发启用模糊匹配
    ID_PARAM_UDP_TRIGGER_HEX_ENABLE = 77                     # udp16进制使能
    ID_PARAM_SERIAL_TRIGGER_START_CMD = 78                   # 串口开始触发指令
    ID_PARAM_SERIAL_TRIGGER_STOP_CMD = 79                    # 串口停止触发指令
    ID_PARAM_SERIAL_TRIGGER_IS_FUZZY_MATCH_ENABLE_CMD = 80   # 串口启用模糊匹配
    ID_PARAM_SERIAL_TRIGGER_HEX_ENABLE = 81                  # 串口16进制使能
    ID_PARAM_ENCODER_CTRL_PARAMS_ENABLE = 82                 # 编码控制器状态(启用或禁用)
    ID_PARAM_ENCODER_CTRL_PARAMS_DIRECTION = 83              # 控制方向
    ID_PARAM_BUZZER_STATUS = 84                              # 蜂鸣器状态(启用或禁用)
    ID_PARAM_BUZZER_CONDITION = 85                           # 持续时间(毫秒)
    ID_PARAM_BUZZER_DURATION_TIME = 86                       # 条件(指定触发条件)
    ID_PARAM_SENSING_SENSITIVITY = 87                        # 感应灵敏度
    ID_PARAM_SENSING_WAITTIME = 88                           # 感应等待时间
    ID_PARAM_OUTPUT_TCPSEVER_PORT = 89                       # TCP服务器输出端口
    ID_PARAM_OUTPUT_TCPSEVER_ENABLE = 90                     # TCP服务器输出使能
    ID_PARAM_OUTPUT_TCPCLIENT_ENABLE = 91                    # TCP客户端输出使能
    ID_PARAM_OUTPUT_TCPCLIENT_PORT = 92                      # TCP客户端输出端口
    ID_PARAM_OUTPUT_TCPCLIENT_IP = 93                        # TCP客户端输出地址
    ID_PARAM_OUTPUT_TCPCLIENT_HEARTBEAT_ENABLE = 94          # TCP客户端心跳使能
    ID_PARAM_OUTPUT_TCPCLIENT_HEARTBEAT_CMD = 95             # TCP客户端心跳指令
    ID_PARAM_OUTPUT_TCPCLIENT_HEARTBEAT_PERIOD = 96          # TCP客户端心跳周期
    ID_PARAM_OUTPUT_TCPCLIENT_HEX_ENABLE = 97                # TCP客户端16进制使能
    ID_PARAM_OUTPUT_SERIALPORT_ENABLE = 98                   # 串口输出使能
    ID_PARAM_OUTPUT_SERIALPORT_BAUDRATE = 99                 # 串口波特率
    ID_PARAM_OUTPUT_SERIALPORT_PARITY = 100                  # 串口校验位
    ID_PARAM_OUTPUT_SERIALPORT_DATABIT = 101                 # 串口数据位
    ID_PARAM_OUTPUT_SERIALPORT_STOPBITS = 102                # 串口停止位
    ID_PARAM_OUTPUT_SERIALPORT_FLOWCTRL = 103                # 串口流控制
    ID_PARAM_OUTPUT_KEYBOARD_ENABLE = 104                    # 键盘输出使能
    ID_PARAM_OUTPUT_EIP_ENABLE = 105                         # EIP使能
    ID_PARAM_OUTPUT_EIP_RESULT_SWAP_ENABLE = 106             # EIP结果交换使能
    ID_PARAM_OUTPUT_EIP_INPUT_SIZE = 107                     # EIP输入组件大小
    ID_PARAM_OUTPUT_EIP_OUTPUT_SIZE = 108                    # EIP输出组件大小
    ID_PARAM_OUTPUT_EIP_RESULT_TIMEOUT = 109                 # EIP结果超时
    ID_PARAM_OUTPUT_MODBUS_ENABLE = 110                      # MODBUS使能
    ID_PARAM_OUTPUT_MODBUS_ROLE = 111                        # MODBUS角色主站/从站
    ID_PARAM_OUTPUT_MODBUS_CONNECTIONTYPE = 112              # MODBUS连接类型TCP/Serial
    ID_PARAM_OUTPUT_MODBUS_TCPSEVER_IP = 113                 # MODBUS tcp服务器地址
    ID_PARAM_OUTPUT_MODBUS_TCPSEVER_PORT = 114               # MODBUS tcp服务器端口
    ID_PARAM_OUTPUT_MODBUS_TIMEOUT = 115                     # MODBUS超时时间
    ID_PARAM_OUTPUT_MODBUS_FUNCATION = 116                   # MODBUS function
    ID_PARAM_OUTPUT_MODBUS_SERVER_ADDRESS = 117              # MODBUS服务器地址
    ID_PARAM_OUTPUT_MODBUS_STARTADDRESS = 118                # MODBUS寄存器起始地址
    ID_PARAM_OUTPUT_MODBUS_RESULT_SWAP_ENABLE = 119          # MODBUS结果交换使能
    ID_PARAM_OUTPUT_MODBUS_RETRIES_NUM = 120                 # MODBUS重试次数
    ID_PARAM_OUTPUT_MODBUS_RESULT_TIMEOUT = 121              # MODBUS结果超时
    ID_PARAM_OUTPUT_FTP_ENABLE = 122                         # FTP使能
    ID_PARAM_OUTPUT_FTP_LOCAL_ENABLE = 123                   # FTP本地存图使能
    ID_PARAM_OUTPUT_FTP_IP = 124                             # FTP IP地址
    ID_PARAM_OUTPUT_FTP_PORT = 125                           # FTP端口
    ID_PARAM_OUTPUT_FTP_USERNAME = 126                       # FTP账号
    ID_PARAM_OUTPUT_FTP_PWD = 127                            # FTP密码
    ID_PARAM_OUTPUT_FTP_IMAGE_FORMAT = 128                   # FTP存图格式
    ID_PARAM_OUTPUT_FTP_COMPRESSRATE = 129                   # FTP存图压缩率
    ID_PARAM_OUTPUT_FTP_FILEPATH = 130                       # FTP存图路径
    ID_PARAM_OUTPUT_FTP_DEFAULT_FILENAME = 131               # FTP默认文件名
    ID_PARAM_OUTPUT_FTP_LOCAL_PATH = 132                     # FTP本地保存路径
    ID_PARAM_OUTPUT_FTP_LOCAL_MAX_COUNT = 133                # FTP本地保存最大数量
    ID_PARAM_OUTPUT_FTP_CONTAINS_DATE = 134                  # FTP命名包含时间缀
    ID_PARAM_OUTPUT_FTP_CONTAINS_INDEX = 135                 # FTP命名包含序号
    ID_PARAM_OUTPUT_FTP_CONTAINS_RESULT = 136                # FTP命名包含结果
    ID_PARAM_OUTPUT_FTP_CONTAINS_FRAME_NUMBER = 137          # FTP命名包含帧号
    ID_PARAM_OUTPUT_FTP_CONTAINS_BARCODE_ID_ENABLE = 138     # FTP生成读码器ID文件夹
    ID_PARAM_OUTPUT_FTP_CONTAINS_TRIGGER_SEQUENCE_ENABLE = 139 # FTP生成触发号文件夹
    ID_PARAM_OUTPUT_FTP_RESULT_RENDERING = 140               # FTP结果渲染使能
    ID_PARAM_OUTPUT_FTP_BOUNDINGBOX_RENDERING = 141          # FTP定位框渲染使能
    ID_PARAM_OUTPUT_FTP_SAVE_SRATEGY = 142                   # FTP存图策略
    ID_PARAM_OUTPUT_FTP_SAVE_POLICY_FRAME_INDEX = 143        # FTP按指定帧号存图
    ID_PARAM_OUTPUT_FTP_FTP_SAVE_POLICY_RANGE_START_FRAME = 144 # FTP按范围存图起始帧号
    ID_PARAM_OUTPUT_FTP_FTP_SAVE_POLICY_RANGE_END_FRAME = 145 # FTP按范围存图结束帧号
    ID_PARAM_OUTPUT_FTP_CONDITION = 146                      # FTP保存条件
    ID_PARAM_OUTPUT_WEB_ENABLE = 147                         # WEB页面使能
    ID_PARAM_OUTPUT_WEB_PORT = 148                           # WEB页面端口
    ID_PARAM_OUTPUT_WEB_IMAGE_QUALITY = 149                  # WEB图像质量
    ID_PARAM_OUTPUT_WEB_RESULT_ENABLE = 150                  # WEB显示结果使能
    ID_PARAM_OUTPUT_WEB_IMAGE_ENABLE = 151                   # WEB显示图像使能
    ID_PARAM_OUTPUT_WEB_DISPLAY_INFO_FORMAT = 152            # WEB显示数据格式化
    ID_PARAM_OUTPUT_NETWORKING_ENABLE = 153                  # 组网使能
    ID_PARAM_OUTPUT_NETWORKING_MASTER_ENABLE = 154           # 是否是master
    ID_PARAM_OUTPUT_NETWORKING_PORT = 155                    # 组网通信端口
    ID_PARAM_OUTPUT_NETWORKING_MASTER_IP = 156               # 组网主机IP
    ID_PARAM_OUTPUT_NETWORKING_MASTER_TIMEOUT = 157          # 组网主机超时时间
    ID_PARAM_OUTPUT_NETWORKING_SLAVE_ID = 158                # 组网从机ID
    ID_PARAM_OUTPUT_NETWORKING_MASTER_MAX_CONNECT_NUM = 159  # 组网主机最大连接从机数
    ID_PARAM_OUTPUT_NETWORKING_TRIGGER_SLAVE_ENABLE = 160    # 组网主机触发从机使能
    ID_PARAM_OUTPUT_NETWORKING_SLAVE_RECEIVE_TRIGGER_ENABLE = 161 # 组网从机接收主机触发使能
    ID_PARAM_OUTPUT_NETWORKING_SLAVE_TRIGGER_DELAY = 162     # 组网从机触发延迟
    ID_PARAM_OUTPUT_NETWORKING_SLAVE_TRIGGER_CONNECTION_STATUS = 163 # 组网连接状态
    ID_PARAM_OUTPUT_NETWORKING_DEVICE_ROI_ENABLE = 164       # 组网设备ROI补齐使能
    ID_PARAM_OUTPUT_PROFINET_ENABLE = 165                    # PROFINET使能
    ID_PARAM_OUTPUT_PROFINET_RESULT_MODEL_SIZE = 166         # PROFINET结果模块大小
    ID_PARAM_OUTPUT_PROFINET_NAME = 167                      # PROFINET配置名
    ID_PARAM_OUTPUT_PROFINET_RESULT_SWAP_ENABLE = 168        # PROFINET结果字节交换使能
    ID_PARAM_OUTPUT_PROFINET_RESULT_SIZE = 169               # PROFINET结果大小
    ID_PARAM_OUTPUT_PROFINET_RESULT_TIMEOUT = 170            # PROFINET结果超时
    ID_PARAM_OUTPUT_FINS_ENABLE = 171                        # FINS使能
    ID_PARAM_OUTPUT_FINS_IS_TCP = 172                        # FINS是否启用TCP
    ID_PARAM_OUTPUT_FINS_IP = 173                            # FINS上位机IP
    ID_PARAM_OUTPUT_FINS_PROT = 174                          # FINS上位机端口
    ID_PARAM_OUTPUT_FINS_STARTADDRESS = 175                  # FINS数据起始地址
    ID_PARAM_OUTPUT_FINS_RESULT_SWAP_ENABLE = 176            # FINS结果交换使能
    ID_PARAM_OUTPUT_FINS_RESULT_SIZE = 177                   # FINS结果数据大小
    ID_PARAM_OUTPUT_FINS_RESULT_TIMEOUT = 178                # FINS结果超时时间
    ID_PARAM_OUTPUT_HTTP_ENABLE = 179                        # HTTP使能
    ID_PARAM_OUTPUT_HTTP_URL = 180                           # HTTP发送地址
    ID_PARAM_OUTPUT_MC_CONFIG_ENABLE = 181                   # MC使能
    ID_PARAM_OUTPUT_MC_CONFIG_UDP_COMMUNICATION = 182        # MC UDP通讯使能
    ID_PARAM_OUTPUT_MC_CONFIG_BRAND_MODEL = 183              # MC品牌型号
    ID_PARAM_OUTPUT_MC_CONFIG_DATA_FORMAT = 184              # MC数据格式
    ID_PARAM_OUTPUT_MC_CONFIG_IP_ADDRESS = 185               # MC IP地址
    ID_PARAM_OUTPUT_MC_CONFIG_PORT = 186                     # MC端口
    ID_PARAM_OUTPUT_MC_CONFIG_START_ADDRESS = 187            # MC起始地址
    ID_PARAM_OUTPUT_MC_CONFIG_RESULT_SWAP = 188              # MC结果交换
    ID_PARAM_OUTPUT_MC_CONFIG_RESULT_SIZE = 189              # MC结果大小
    ID_PARAM_OUTPUT_MC_CONFIG_RESULT_TIMEOUT = 190           # MC结果超时
    ID_PARAM_OUTPUT_UDP_CONFIG_ENABLE = 191                  # UDP使能
    ID_PARAM_OUTPUT_UDP_CONFIG_PORT = 192                    # UDP端口
    ID_PARAM_OUTPUT_UDP_CONFIG_IP_ADDRESS = 193              # UDP IP地址


# 配置参数名称枚举
class IDConfigParamsName(ctypes.c_int):
    ID_CONFIG_BACKGROUND_RUNNING_ENABLE = 0
    ID_CONFIG_SOLUTION_PATH = 1
    ID_CONFIG_IMAGE_SAVING_ENABLED = 2
    ID_CONFIG_IMAGE_SAVING_MAX_COUNT = 3
    ID_CONFIG_IMAGE_SAVING_INTERVAL = 4
    ID_CONFIG_IMAGE_SAVING_PATH = 5
    ID_CONFIG_IMAGE_SAVING_FORAMT = 6
    ID_CONFIG_IMAGE_SAVING_NAME_PREFIX = 7
    ID_CONFIG_IMAGE_SAVING_NAME_FORMAT = 8
    ID_CONFIG_AUTO_START = 9
    ID_CONFIG_LATEST_FOLDER_PATH = 10
    ID_CONFIG_LOGGER_ENABLED = 11
    ID_CONFIG_LOGGER_DEBUG_MESSAGE_ENABLED = 12
    ID_CONFIG_LOGGER_WARNING_MESSAGE_ENABLED = 13
    ID_CONFIG_LOGGER_ERROR_MESSAGE_ENABLED = 14
    ID_CONFIG_LOGGER_FATAL_MESSAGE_ENABLED = 15
    ID_CONFIG_LOGGER_INFO_MESSAGE_ENABLED = 16
    ID_CONFIG_LANGUAGE = 17
    ID_CONFIG_FOCUS_INTERVAL = 18
    ID_CONFIG_FONT_NAME = 19
    ID_CONFIG_FONT_COLOR_R = 20
    ID_CONFIG_FONT_COLOR_G = 21
    ID_CONFIG_FONT_COLOR_B = 22
    ID_CONFIG_FONT_COLOR_A = 23
    ID_CONFIG_CHART_TRAINING_MAX = 24
    ID_CONFIG_CHART_RUNNING_MAX = 25
    ID_CONFIG_DECODE_TIMEOUT = 26
    ID_CONFIG_DECODE_RESULT_LOCATION = 27
    ID_CONFIG_DECODE_RESULT_POPUP_ENABLED = 28
    ID_CONFIG_DECODE_IMAGES_SIZE = 29
    ID_CONFIG_DECODE_FAILURE_NUMBER = 30
    ID_CONFIG_DECODE_RUNNING_OPTIMIZING_ENABLED = 31
    ID_CONFIG_NUM_OF_RESULTS = 32
    ID_CONFIG_COLLECTION_FRAME_RATE_ENABLED = 33
    ID_CONFIG_COLLECTION_FRAME_RATE = 34
    ID_CONFIG_COLLECTION_BUFFER_COUNT = 35
    ID_CONFIG_SLEEPING_MODE = 36
    ID_CONFIG_SLEEPING_INTERVAL = 37
    ID_CONFIG_SYSTEM_TITLE = 38
    ID_CONFIG_DEVICE_PAGE_ENABLED = 39
    ID_CONFIG_IMAGE_PAGE_ENABLED = 40
    ID_CONFIG_SETTING_PAGE_ENABLED = 41
    ID_CONFIG_BARCODE15416_LEVEL = 42
    ID_CONFIG_QR15415_LEVEL = 43
    ID_CONFIG_QR29158_LEVEL = 44
    ID_CONFIG_DM15415_LEVEL = 45
    ID_CONFIG_DM29158_LEVEL = 46
    ID_CONFIG_PDF41715415_LEVEL = 47
    ID_CONFIG_VERSION_SUFFIX = 48
    ID_CONFIG_MOTOR_RESET = 49
    ID_CONFIG_MOTOR_RESET_DOWN = 50
    ID_CONFIG_SINGLE_ROI_DECODE_ENABLED = 51
    ID_CONFIG_HEART_BEART_INTERVAL = 52
    ID_CONFIG_ILLUMINATE_ENABLED = 53
    ID_CONFIG_IMAGE_COMPRESSTION_RATE = 54
    ID_CONFIG_IMAGE_MIRROR_ENABLED = 55
    ID_CONFIG_IMAGE_RESOLUTION_CROPPING = 56
    ID_CONFIG_IMAGE_DIRECTION = 57
    ID_CONFIG_NTP_ENABLED = 58
    ID_CONFIG_NTP_SERVER_ADDRESS = 59
    ID_CONFIG_NTP_VERIFY_INTERVAL = 60
    ID_CONFIG_IMAGE_MIRROR_X_ENABLED = 61
    ID_CONFIG_IMAGE_MIRROR_Y_ENABLED = 62
    ID_CONFIG_POLLING_MODE = 63
    ID_CONFIG_SLEEPING_SHUT_DOWN_MODE = 64
    ID_CONFIG_SLEEPING_SHUT_DOWN_INTERVAL = 65
    ID_CONFIG_VIBRATOR_ENABLED = 66

# 定义结构体
class IDDeviceInfo(Structure):
    _pack_ = 1 
    _fields_ = [
        ("networkIP", c_char * 20),
        ("networkMask", c_char * 256),
        ("networkGateway", c_char * 256),
        ("networkAdapterFriendName", c_char * 256),
        ("networkMac", c_char * 256),
        ("cameraIP", c_char * 20),
        ("cameraNetMask", c_char * 256),
        ("cameraGateWay", c_char * 256),
        ("cameraMac", c_char * 256),
        ("cameraSN", c_char * 256),
        ("cameraModel", c_char * 256),
        ("cameraManufucturer", c_char * 256),
        ("cameraSoftwareVersion", c_char * 256),
        ("cameraFirmwareVersion", c_char * 256),
        ("cameraAlias", c_char * 256),
        ("cameraType", c_char * 256),
        ("deviceFullType", c_char * 1024),
        ("cameraChipType", c_char * 1024),
        ("cameraImageWidth", c_uint),
        ("cameraImageHeight", c_uint),
        ("isRTDevice", c_bool),
        ("globalExposure", c_bool),
        ("autoFocus", c_bool),
        ("lightChannelNum", c_uint),
        ("diNum", c_uint),
        ("doNum", c_uint),
        ("blueToothInterface", c_bool),
        ("serialPortInterface", c_bool),
        ("usbInterface", c_bool),
        ("wirelessInterface", c_bool),
        ("ethernetInterface", c_bool),
        ("busyState", c_bool),
    ]

class IDNodeParam(Structure):
    _pack_ = 1 
    _fields_ = [
        ("maxValue", c_float),
        ("minValue", c_float),
        ("value", c_float),
        ("type", c_int),
    ]

class IDDeviceHarewareParams(Structure):
    _pack_ = 1 
    _fields_ = [
        ("imageWidth", c_int),
        ("imageHight", c_int),
        ("exposureStep", IDNodeParam),
        ("exposure", IDNodeParam),
        ("gamma", IDNodeParam),
        ("gain", IDNodeParam),
        ("illuminanatInerval", IDNodeParam),
        ("focusingLocation", IDNodeParam),
        ("DICount", IDNodeParam),
        ("DOCount", IDNodeParam),
        ("isOpenSightingDevice", IDNodeParam),
    ]

class IDPoint(Structure):
    _pack_ = 1 
    _fields_ = [
        ("x", c_double),
        ("y", c_double),
    ]

#质量评估输出结果
#ISO IEC 15416-2016
class IDQuality15416(Structure):
    _pack_ = 1 
    _fields_ = [
        ("overallQuality", c_float),
        ("decode", c_float),
        ("edgeDetermination", c_float),
        ("symbolContrast", c_float),
        ("minReflectance", c_float),
        ("minEdgeContrast", c_float),
        ("modulation", c_float),
        ("quietZone", c_float),
        ("decodability", c_float),
        ("defects", c_float),
    ]

# ISO_IEC15415-2011 QR
class IDQualityQR15415(Structure):
    _pack_ = 1 
    _fields_ = [
        ("overallQuality", c_float),
        ("decode", c_float),
        ("symbolContrast", c_float),
        ("fixedPatternDamage", c_float),
        ("modulation", c_float),
        ("reflectanceMargin", c_float),
        ("unusedErrCorrection", c_float),
        ("axialNonuniformity", c_float),
        ("gridNonuniformity", c_float),
        ("formatInformation", c_float),
        ("versionInformation", c_float),
        ("contrastUniformity", c_float),
        ("printGrowth", c_float),
        ("aperture", c_float),

    ]

# DM 15415码质量
class IDQualityDM15415(Structure):
    _pack_ = 1 
    _fields_ = [
        ("overallQuality", c_float),
        ("decode", c_float),
        ("symbolContrast", c_float),
        ("fixedPatternDamage", c_float),
        ("modulation", c_float),
        ("reflectanceMargin", c_float),
        ("unusedErrCorrection", c_float),
        ("axialNonuniformity", c_float),
        ("gridNonuniformity", c_float),
        ("contrastUniformity", c_float),
        ("printGrowth", c_float),
        ("aperture", c_float),

    ]

# ISO IEC TR 29158-2011(AIM-DPM-1-2006)
class IDQualityDM29158(Structure):
    _pack_ = 1 
    _fields_ = [
        ("overallQuality", c_float),
        ("decode", c_float),
        ("cellContrast", c_float),
        ("cellModulation", c_float),
        ("reflectanceMargin", c_float),
        ("fixedPatternDamage", c_float),
        ("axialNonuniformity", c_float),
        ("gridNonuniformity", c_float),
        ("unusedErrCorrection", c_float),
        ("contrastUniformity", c_float),
        ("meanLight", c_float),
        ("printGrowth", c_float),
        ("aperture", c_float),

    ]

# #QR 29158结构体
class IDQualityQR29158(Structure):
    _pack_ = 1 
    _fields_ = [
        ("overallQuality", c_float),
        ("decode", c_float),
        ("cellContrast", c_float),
        ("cellModulation", c_float),
        ("fixedPatternDamage", c_float),
        ("reflectanceMargin", c_float),
        ("unusedErrCorrection", c_float),
        ("axialNonuniformity", c_float),
        ("gridNonuniformity", c_float),
        ("formatInformation", c_float),
        ("versionInformation", c_float),
        ("contrastUniformity", c_float),
        ("meanLight", c_float),
        ("printGrowth", c_float),
        ("aperture", c_float),
    ]

# PDF417_15415
class IDQualityPDF417_15415(Structure):
    _pack_ = 1 
    _fields_ = [
        ("overallQuality", c_float),
        ("decode", c_float),
        ("symbolContrast", c_float),
        ("fixPattern", c_float),
        ("modulation", c_float),
        ("unusedErrCorrection", c_float),
        ("axialNonuniformity", c_float),
        ("gridNonuniformity", c_float),
        ("startStopPattern", c_float),
        ("codewordYield", c_float),
        ("defects", c_float),
        ("aperture", c_float),

    ]

class IDDecodeInfo(Structure):
    _pack_ = 1 
    _fields_ = [
        ("decodeStatus", c_bool),
        ("runtime", c_float),
        ("hardParamIndex", c_uint),
        ("successCount", c_uint),
        ("failedCount", c_uint),
        ("decodeCount", c_uint),
        ("decodeRate", c_double),
        ("isLastTime", c_bool),
        ("IDDecodeROIInfoLength", c_uint),
    ]

class IDDecodeROIInfo(Structure):
    _pack_ = 1 
    _fields_ = [
        ("roiIndex", c_int),
        ("decodeReusltLength", c_int),
    ]

class IDDecodeResult(Structure):
    _pack_ = 1 
    _fields_ = [
        ("conbination", c_int),
        ("dmResultsLength", c_int),
        ("qrResultsLength", c_int),
        ("pdf417ResultsLength", c_int),
        ("barcodeResultsLength", c_int),
    ]

class IDDMCodeResult(Structure):
    _pack_ = 1 
    _fields_ = [
        ("state", c_bool),
        ("subType", c_char * 256),
        ("codeString", c_char * 256),
        ("polarity", c_char * 256),
        ("shape", c_char * 256),
        ("mirror", c_char * 256),
        ("contrast", c_int),
        ("moduleSize", c_float),
        ("orientation", c_float),
    ]

class IDQRCodeResult(Structure):
    _pack_ = 1 
    _fields_ = [
        ("state", c_bool),
        ("codeString", c_char * 256),
        ("subType", c_char * 256),
        ("polarity", c_char * 256),
        ("errorLevel", c_char * 256),
        ("mirror", c_char * 256),
        ("version", c_char * 256),
        ("contrast", c_int),
        ("moduleSize", c_float),
        ("orientation", c_float),
    ]

class IDPDF417CodeResult(Structure):
    _pack_ = 1 
    _fields_ = [
        ("state", c_bool),
        ("codeString", c_char * 256),
        ("subType", c_char * 256),
        ("polarity", c_char * 256),
        ("mirror", c_char * 256),
        ("symbolRows", c_int),
        ("symbolCols", c_int),
        ("errorLevel", c_int),
        ("contrast", c_int),
        ("moduleHeight", c_float),
        ("pixelPerModule", c_float),
        ("moduleRatio", c_float),
        ("orientation", c_float),
    ]

class IDBARCodeResult(Structure):
    _pack_ = 1 
    _fields_ = [
        ("state", c_bool),
        ("codeString", c_char * 256),
        ("orientation", c_float),
        ("pixelPerModule", c_float),
    ]

class StringList(Structure):
    _pack_ = 1 
    _fields_ = [
        ("items", POINTER(c_char_p)),
        ("size", c_size_t),
        ("capacity", c_size_t),
    ]

# ROI信息结构体
class IDROIInfo(Structure):
    _pack_ = 1 
    _fields_ = [
        ("topLeftPoint", IDPoint),
        ("bottomRightPoint", IDPoint),
        ("codeType", c_uint),
        ("roiIndex", c_uint),
        ("codeNum", c_uint),
        ("timeout", c_uint),
    ]

# 图像ROI结构体
class IDImageROI(Structure):
    _pack_ = 1 
    _fields_ = [
        ("name", c_char * 1024),
        ("topLeftPoint", IDPoint),
        ("bottomRightPoint", IDPoint),
        ("codeType", c_uint),
        ("mode", c_uint),
        ("id", c_uint),
        ("roiIndex", c_uint),
        ("codeNum", c_uint),
        ("timeout", c_uint),
    ]

# 触发参数结构体
class IDTriggerParams(Structure):
    _pack_ = 1 
    _fields_ = [
        ("triggerStatus", c_bool),
        ("triggerDelay", c_uint),
        ("triggerModel", c_uint),
        ("conditionMode", c_uint),
        ("triggerFrames", c_uint),
        ("triggerDuration", c_uint),
        ("triggerCodeNum", c_uint),
        ("triggerSource", c_uint),
        ("triggerInterval", c_uint),
        ("statisticByCodeNum", c_bool),
        ("triggerCacheEnable", c_bool),
        ("triggerCacheNumber", c_uint),
    ]

# 硬件触发结构体
class IDHardwareTrigger(Structure):
    _pack_ = 1 
    _fields_ = [
        ("debounceTime", c_uint),
        ("triggerPolarity", c_uint),
        ("restrictCodeNum", c_bool),
        ("triggerCodeNum", c_uint),
        ("triggerTimeout", c_uint),
        ("elecLevelStatisticByCodeNum", c_bool),
    ]

# TCP服务器触发结构体
class IDTcpServerTrigger(Structure):
    _pack_ = 1 
    _fields_ = [
        ("port", c_uint),
        ("startCommand", c_char * 20),
        ("endCommand", c_char * 20),
        ("enableHEX", c_bool),
    ]

# TCP客户端触发结构体
class IDTcpClientTrigger(Structure):
    _pack_ = 1 
    _fields_ = [
        ("port", c_uint),
        ("ipAddress", c_char * 20),
        ("startCommand", c_char * 20),
        ("endCommand", c_char * 20),
        ("heartBeatEnable", c_bool),
        ("heartBeatCmd", c_char * 20),
        ("heartBeatPeriod", c_uint),
        ("enableHEX", c_bool),
    ]

# 串口触发结构体
class IDSerialPortTrigger(Structure):
    _pack_ = 1 
    _fields_ = [
        ("startCommand", c_char * 20),
        ("endCommand", c_char * 20),
        ("enableHEX", c_bool),
    ]

# UDP触发结构体
class IDUDPTrigger(Structure):
    _pack_ = 1 
    _fields_ = [
        ("port", c_uint),
        ("startCommand", c_char * 20),
        ("endCommand", c_char * 20),
        ("enableHEX", c_bool),
    ]

# 过滤信息结构体
class IDFilterInfo(Structure):
    _pack_ = 1 
    _fields_ = [
        ("preventDuplicatEnable", c_bool),
        ("removeDuplicateEnable", c_bool),
        ("historyTimesEnable", c_bool),
        ("readThresholdEnable", c_bool),
        ("frameDuplicateEnable", c_bool),
        ("angleEnable", c_bool),
        ("preventDuplicate", c_uint),
        ("historyTimes", c_uint),
        ("readCountThreshold", c_uint),
        ("angleInit", c_uint),
        ("angleOffset", c_uint),
    ]

# 过滤规则信息结构体
class IDFilterRules(Structure):
    _pack_ = 1 
    _fields_ = [
        ("minlength", c_int),
        ("maxlength", c_int),
        ("minvalue", c_ulonglong),
        ("maxvalue", c_ulonglong),
        ("caseSensitive", c_bool),
        ("onlyDigital", c_bool),
        ("onlyAlpha", c_bool),
        ("startstring", c_char * 256),
        ("endstring", c_char * 256),
        ("constring", c_char * 256),
        ("NotConstring", c_char * 256),
        ("wildcardstring", c_char * 256),
        ("rule_str", c_char * 256),
        ("regexPattern", c_char * 1024),
        ("filterMode", c_uint),
    ]

# 数据配置结构体
class IDDataConfig(Structure):
    _pack_ = 1 
    _fields_ = [
        ("positionRules", c_uint),
        ("noreadStatus", c_bool),
        ("noreadString", c_char * 256),
        ("conditionEnable", c_bool),
        ("conditionInfo", c_char * 256),
        ("formatInfo", c_char * 256),
        ("headInfo", c_char * 256),
        ("tailInfo", c_char * 256),
        ("enterEnable", c_bool),
        ("lineFeedEnable", c_bool),
        ("falseInfo", c_char * 256),
        ("busyInfo", c_char * 256),
        ("emptySendEnabel", c_bool),
        ("enableHEX", c_bool),
        ("enableInstantOutput", c_bool),
        ("enableOneByOne", c_bool),
        ("oneByOnePeriod", c_uint),
    ]

# TCP服务器通信结构体
class IDTcpServerCommunication(Structure):
    _pack_ = 1 
    _fields_ = [
        ("port", c_uint),
        ("status", c_bool),
    ]

# TCP客户端通信结构体
class IDTcpClientCommunication(Structure):
    _pack_ = 1 
    _fields_ = [
        ("status", c_bool),
        ("port", c_uint),
        ("ipAdress", c_char * 20),
        ("heartBeatEnable", c_bool),
        ("heartBeatCmd", c_char * 20),
        ("heartBeatPeriod", c_uint),
        ("enableHEX", c_bool),
    ]

# 串口通信结构体
class IDSerialPortCommunication(Structure):
    _pack_ = 1 
    _fields_ = [
        ("status", c_bool),
        ("baudRate", c_uint),
        ("parity", c_uint),
        ("databits", c_uint),
        ("stopbits", c_uint),
    ]

# 键盘配置结构体
class IDKeyboardConfig(Structure):
    _pack_ = 1 
    _fields_ = [
        ("status", c_bool),
    ]

# EIP配置结构体
class IDEipConfig(Structure):
    _pack_ = 1 
    _fields_ = [
        ("enable", c_bool),
        ("resultSwap", c_bool),
        ("inputSize", c_uint),
        ("outputSize", c_uint),
        ("resultTimeout", c_uint),
    ]

# Modbus配置结构体
class IDModbusConfig(Structure):
    _pack_ = 1 
    _fields_ = [
        ("status", c_bool),
        ("role", c_uint),
        ("connectionType", c_uint),
        ("tcpServerIp", c_char * 20),
        ("tcpPort", c_uint),
        ("timeout", c_uint),
        ("retriesNum", c_uint),
        ("serverAddress", c_uint),
        ("function", c_uint),
        ("startAddress", c_uint),
        ("resultSwap", c_bool),
        ("resultTimeout", c_uint),
    ]

# Profinet配置结构体
class IDProfinetConfig(Structure):
    _pack_ = 1 
    _fields_ = [
        ("enable", c_bool),
        ("serialModule", c_bool),
        ("ipAddress", c_char * 20),
        ("resultSwap", c_bool),
        ("resultSize", c_uint),
        ("resultTimeout", c_uint),
    ]

# FTP保存策略结构体
class IDFTPSavePolicy(Structure):
    _pack_ = 1 
    _fields_ = [
        ("saveStrategy", c_uint),
        ("frameIndex", c_int),
        ("rangeStartFrame", c_int),
        ("rangeEndFrame", c_int),
    ]

# FTP配置结构体
class IDFtpConfig(Structure):
    _pack_ = 1 
    _fields_ = [
        ("status", c_bool),
        ("isLocal", c_bool),
        ("iPAddress", c_char * 20),
        ("port", c_uint),
        ("username", c_char * 256),
        ("password", c_char * 256),
        ("imageformat", c_uint),
        ("compressionRate", c_uint),
        ("maxImageCount", c_uint),
        ("filePath", c_char * 256),
        ("defaultFileName", c_char * 256),
        ("localSavePath", c_char * 256),
        ("containsBarcodeDateEnable", c_bool),
        ("containsNumberEnable", c_bool),
        ("containsFrameNumberEnable", c_bool),
        ("isDecodingResultNaming", c_bool),
        ("containsBarcodeIDEnable", c_bool),
        ("containsTriggerSequenceEnable", c_bool),
        ("sendCondition", c_char * 256),
        ("savePolicy", IDFTPSavePolicy),
        ("resultRenderingEnable", c_bool),
        ("boundingBoxRenderingEnable", c_bool),
    ]

# 网页配置结构体
class IDWebpageConfig(Structure):
    _pack_ = 1 
    _fields_ = [
        ("status", c_bool),
        ("port", c_int),
        ("imageQuality", c_int),
        ("resultDispaly", c_bool),
        ("imageDisplay", c_bool),
        ("displayInfo", c_char * 1024),
    ]

# FINS配置结构体
class IDFinsConfig(Structure):
    _pack_ = 1 
    _fields_ = [
        ("status", c_bool),
        ("isTcp", c_bool),
        ("serverIp", c_char * 20),
        ("port", c_uint),
        ("startAddress", c_uint),
        ("resultSwap", c_bool),
        ("resultSize", c_uint),
        ("resultTimeout", c_uint),
    ]

# HTTP配置结构体
class IDHttpConfig(Structure):
    _pack_ = 1 
    _fields_ = [
        ("status", c_bool),
        ("method", c_uint),
        ("httpURL", c_char * 1024),
    ]

# 网络配置结构体
class IDNetworkingConfig(Structure):
    _pack_ = 1 
    _fields_ = [
        ("networkingEnable", c_bool),
        ("isMaster", c_bool),
        ("communitionPort", c_uint),
        ("masterTimeout", c_uint),
        ("masterMaxConnectNumber", c_uint),
        ("slaveID", c_uint),
        ("isTriggerSlave", c_bool),
        ("masterIP", c_char * 20),
        ("isReceiveTrigger", c_bool),
        ("triggerDelayTime", c_uint),
        ("ConnectionStatus", c_bool),
        ("deviceRoiPlaceholder", c_bool),
    ]

# 设备信息结构体（扩展版）
class IDDeviceInfoExtended(Structure):
    _pack_ = 1 
    _fields_ = [
        ("networkIP", c_char * 20),
        ("networkMask", c_char * 256),
        ("networkGateway", c_char * 256),
        ("networkAdapterFriendName", c_char * 256),
        ("networkMac", c_char * 256),
        ("cameraIP", c_char * 20),
        ("cameraNetMask", c_char * 256),
        ("cameraGateWay", c_char * 256),
        ("cameraMac", c_char * 256),
        ("cameraSN", c_char * 256),
        ("cameraModel", c_char * 256),
        ("cameraManufucturer", c_char * 256),
        ("cameraSoftwareVersion", c_char * 256),
        ("cameraFirmwareVersion", c_char * 256),
        ("cameraAlias", c_char * 256),
        ("cameraType", c_char * 256),
        ("deviceFullType", c_char * 1024),
        ("cameraChipType", c_char * 1024),
        ("cameraImageWidth", c_uint),
        ("cameraImageHeight", c_uint),
        ("isRTDevice", c_bool),
        ("globalExposure", c_bool),
        ("autoFocus", c_bool),
        ("lightChannelNum", c_uint),
        ("diNum", c_uint),
        ("doNum", c_uint),
        ("blueToothInterface", c_bool),
        ("serialPortInterface", c_bool),
        ("usbInterface", c_bool),
        ("wirelessInterface", c_bool),
        ("ethernetInterface", c_bool),
        ("busyState", c_bool),
    ]

# QR码参数结构体
class IDQRCodeParam(Structure):
    _pack_ = 1 
    _fields_ = [
        ("modeType", c_int),
        ("polarity", c_int),
        ("version", c_int),
        ("sampleRate", c_int),
        ("edgeThreshod", c_int),
        ("mirror", c_int),
        ("codeNum", c_int),
        ("timeOut", c_int),
        ("outCandidate", c_bool),
        ("outModuleArray", c_bool),
        ("enable15415", c_bool),
        ("enable29158", c_bool),
    ]

# DM码参数结构体
class IDDMCodeParam(Structure):
    _pack_ = 1 
    _fields_ = [
        ("polarity", c_int),
        ("style", c_int),
        ("sampleRate", c_int),
        ("minContrast", c_int),
        ("mirror", c_int),
        ("codeNum", c_int),
        ("timeOut", c_int),
        ("outCandidate", c_bool),
        ("outModuleArray", c_bool),
        ("enable15415", c_bool),
        ("enable29158", c_bool),
        ("enableAS9132", c_bool),
    ]

# PDF417码参数结构体
class IDPDF417CodeParam(Structure):
    _pack_ = 1 
    _fields_ = [
        ("polarity", c_int),
        ("pdfRows", c_int),
        ("pdfCols", c_int),
        ("mirror", c_int),
        ("codeNum", c_int),
        ("timeOut", c_int),
        ("outCandidate", c_bool),
        ("enable15415", c_bool),
    ]

# 条形码参数结构体
class IDBarCodeParam(Structure):
    _pack_ = 1 
    _fields_ = [
        ("Type", c_uint),
        ("polarity", c_int),
        ("sampleRate", c_int),
        ("minContrast", c_int),
        ("decodeDirection", c_int),
        ("codeNum", c_int),
        ("timeOut", c_int),
        ("code39Check", c_int),
        ("ITFCheck", c_int),
        ("CodaBarCheck", c_int),
        ("sendStartEnd", c_int),
        ("enable15416", c_bool),
    ]

# MicroQR参数结构体
class IDMicroQRParam(Structure):
    _pack_ = 1 
    _fields_ = [
        ("polarity", c_int),
        ("version", c_int),
        ("mirror", c_int),
        ("codeNum", c_int),
        ("timeOut", c_int),
        ("outCandidate", c_int),
        ("outModuleArray", c_int),
        ("enable15415", c_bool),
        ("enable29158", c_bool),
    ]

# 光源通道结构体
class IDSolutionImageIlluminant(Structure):
    _pack_ = 1 
    _fields_ = [
        ("channel", c_int),
        ("enable", c_bool),
        ("brightness", c_int),
    ]

# 图像参数结构体
class IDSolutionImageParams(ctypes.Structure):
    _pack_ = 1 
    _fields_ = [
        ("paramIndex", c_int),
        ("exposure", c_double),
        ("gain", c_int),
        ("gamma", c_double),
        ("focusLocation", c_int),
        ("rowCount", c_int),
        ("rowFrequence", c_int),
        ("illuminantsCount", c_int),
    ]

# 图像结构体
class IDSolutionImage(Structure):
    _pack_ = 1 
    _fields_ = [
        ("autoExposureEnabled", c_bool),
        ("autoGainEnabled", c_bool),
        ("IDSolutionImageParamsLength", c_int),
    ]

# DI参数结构体
class IDDIParams(Structure):
    _pack_ = 1 
    _fields_ = [
        ("inputSource", c_uint),
        ("pin", c_uint),
    ]

# DO参数结构体
class IDDOParams(Structure):
    _pack_ = 1 
    _fields_ = [
        ("status", c_uint),
        ("pin", c_uint),
        ("doModel", c_uint),
        ("durationTime", c_uint),
        ("doSource", c_uint),
        ("condition", c_char * 256),
    ]

# MC配置结构体
class IDMcConfig(Structure):
    _pack_ = 1 
    _fields_ = [
        ("isEnabled", c_bool),
        ("isUdpCommunication", c_bool),
        ("brandModel", c_int),
        ("dataFormat", c_int),
        ("ipAddress", c_char * 256),
        ("port", c_int),
        ("startAddress", c_int),
        ("isResultSwapped", c_bool),
        ("resultSizeBytes", c_uint),
        ("resultTimeoutMs", c_uint),
    ]

# UDP配置结构体
class IDUdpConfig(Structure):
    _pack_ = 1 
    _fields_ = [
        ("isEnabled", c_bool),
        ("port", c_int),
        ("ipAddress", c_char * 256),
    ]

# 定义函数

# IDImage 相关函数
idviewer_lib.IDImage_Init.argtypes = [POINTER(IDImageHandle)]
idviewer_lib.IDImage_Init.restype = c_long

idviewer_lib.IDImage_CreateImage.argtypes = [IDImageHandle, POINTER(ctypes.c_ubyte), c_int, c_int, c_int, c_int, IDImageType]
idviewer_lib.IDImage_CreateImage.restype = c_long

idviewer_lib.IDImage_Destroy.argtypes = [POINTER(IDImageHandle)]
idviewer_lib.IDImage_Destroy.restype = None

idviewer_lib.IDImage_Width.argtypes = [IDImageHandle]
idviewer_lib.IDImage_Width.restype = c_long

idviewer_lib.IDImage_Height.argtypes = [IDImageHandle]
idviewer_lib.IDImage_Height.restype = c_long

idviewer_lib.IDImage_Step.argtypes = [IDImageHandle]
idviewer_lib.IDImage_Step.restype = c_long

idviewer_lib.IDImage_DeepCopy.argtypes = [IDImageHandle, POINTER(IDImageHandle)]
idviewer_lib.IDImage_DeepCopy.restype = c_long

idviewer_lib.IDImage_ShallowCopy.argtypes = [IDImageHandle, POINTER(IDImageHandle)]
idviewer_lib.IDImage_ShallowCopy.restype = c_long

idviewer_lib.IDImage_BitDepth.argtypes = [IDImageHandle, POINTER(IDImageTypeHandel)]
idviewer_lib.IDImage_BitDepth.restype = c_long

idviewer_lib.IDImage_Channels.argtypes = [IDImageHandle]
idviewer_lib.IDImage_Channels.restype = c_long

idviewer_lib.IDImage_ImageData.argtypes = [IDImageHandle]
idviewer_lib.IDImage_ImageData.restype = POINTER(c_ubyte)

idviewer_lib.IDImage_SaveImage.argtypes = [IDImageHandle, POINTER(ctypes.c_char),c_int]
idviewer_lib.IDImage_SaveImage.restype = c_long

idviewer_lib.IDImage_SaveImageW.argtypes = [IDImageHandle,POINTER(ctypes.c_wchar),ctypes.c_int]
idviewer_lib.IDImage_SaveImageW.restype = c_long

# VarPoint 相关函数
idviewer_lib.VarPoint_Create.argtypes = [POINTER(VarPointHandle)]
idviewer_lib.VarPoint_Create.restype = c_long

idviewer_lib.VarPoint_CreateWithValues.argtypes = [POINTER(VarPointHandle), c_double, c_double]
idviewer_lib.VarPoint_CreateWithValues.restype = c_long

idviewer_lib.VarPoint_Destroy.argtypes = [VarPointHandle]
idviewer_lib.VarPoint_Destroy.restype = None

# VarFlags 相关函数
idviewer_lib.VarFlags_Create.argtypes = [POINTER(VarFlagsHandle)]
idviewer_lib.VarFlags_Create.restype = c_long

idviewer_lib.VarFlags_CreateWithFlags.argtypes = [POINTER(VarFlagsHandle), c_ulonglong]
idviewer_lib.VarFlags_CreateWithFlags.restype = c_long

idviewer_lib.VarFlags_Set.argtypes = [VarFlagsHandle, c_ulonglong]
idviewer_lib.VarFlags_Set.restype = None

idviewer_lib.VarFlags_Unset.argtypes = [VarFlagsHandle, c_ulonglong]
idviewer_lib.VarFlags_Unset.restype = None

idviewer_lib.VarFlags_Reset.argtypes = [VarFlagsHandle]
idviewer_lib.VarFlags_Reset.restype = None

idviewer_lib.VarFlags_Check.argtypes = [VarFlagsHandle, c_ulonglong]
idviewer_lib.VarFlags_Check.restype = c_bool

idviewer_lib.VarFlags_Get.argtypes = [VarFlagsHandle]
idviewer_lib.VarFlags_Get.restype = c_ulonglong

idviewer_lib.VarFlags_Destroy.argtypes = [VarFlagsHandle]
idviewer_lib.VarFlags_Destroy.restype = None

# IDVariable 相关函数
idviewer_lib.IDVariab_CreateIDVariable.argtypes = []
idviewer_lib.IDVariab_CreateIDVariable.restype = IDVariableHandle

idviewer_lib.IDVariab_DestroyIDVariable.argtypes = [IDVariableHandle]
idviewer_lib.IDVariab_DestroyIDVariable.restype = None

idviewer_lib.IDVariab_SetDataDouble.argtypes = [IDVariableHandle, c_double, c_bool]
idviewer_lib.IDVariab_SetDataDouble.restype = None

idviewer_lib.IDVariab_SetDataChar.argtypes = [IDVariableHandle, c_char_p, c_bool]
idviewer_lib.IDVariab_SetDataChar.restype = None

idviewer_lib.IDVariab_SetDataString.argtypes = [IDVariableHandle, c_char_p, c_bool]
idviewer_lib.IDVariab_SetDataString.restype = None

idviewer_lib.IDVariab_SetDataBool.argtypes = [IDVariableHandle, c_bool, c_bool]
idviewer_lib.IDVariab_SetDataBool.restype = None

idviewer_lib.IDVariab_SetDataUnsignedInt.argtypes = [IDVariableHandle, c_uint, c_bool]
idviewer_lib.IDVariab_SetDataUnsignedInt.restype = None

idviewer_lib.IDVariab_SetDataVarPoint.argtypes = [IDVariableHandle, c_void_p, c_bool]
idviewer_lib.IDVariab_SetDataVarPoint.restype = None

idviewer_lib.IDVariab_SetDataVectorDouble.argtypes = [IDVariableHandle, POINTER(c_double), c_size_t, c_bool]
idviewer_lib.IDVariab_SetDataVectorDouble.restype = None

idviewer_lib.IDVariab_SetDataStringArray.argtypes = [IDVariableHandle, POINTER(c_char_p), c_size_t, c_bool]
idviewer_lib.IDVariab_SetDataStringArray.restype = None

idviewer_lib.IDVariab_SetDataBoolVector.argtypes = [IDVariableHandle, POINTER(c_bool), c_size_t, c_bool]
idviewer_lib.IDVariab_SetDataBoolVector.restype = None

idviewer_lib.IDVariab_SetDataVarFlags.argtypes = [IDVariableHandle, VarFlagsHandle, c_bool]
idviewer_lib.IDVariab_SetDataVarFlags.restype = None

idviewer_lib.IDVariable_ToNumber.argtypes = [IDVariableHandle]
idviewer_lib.IDVariable_ToNumber.restype = c_double

idviewer_lib.IDVariable_ToBool.argtypes = [IDVariableHandle]
idviewer_lib.IDVariable_ToBool.restype = c_bool

idviewer_lib.IDVariable_ToFlags.argtypes = [IDVariableHandle]
idviewer_lib.IDVariable_ToFlags.restype = VarFlagsHandle

# IDDevice 相关函数
idviewer_lib.IDDevice_Open.argtypes = [IDDeviceHandle]
idviewer_lib.IDDevice_Open.restype = c_long

idviewer_lib.IDDevice_IsOpen.argtypes = [IDDeviceHandle]
idviewer_lib.IDDevice_IsOpen.restype = c_long

idviewer_lib.IDDevice_StartRunning.argtypes = [IDDeviceHandle, c_int]
idviewer_lib.IDDevice_StartRunning.restype = c_long

idviewer_lib.IDDevice_StartDebugging.argtypes = [IDDeviceHandle]
idviewer_lib.IDDevice_StartDebugging.restype = c_long

idviewer_lib.IDDevice_IsRunning.argtypes = [IDDeviceHandle]
idviewer_lib.IDDevice_IsRunning.restype = c_long

idviewer_lib.IDDevice_IsConnected.argtypes = [IDDeviceHandle]
idviewer_lib.IDDevice_IsConnected.restype = c_long

idviewer_lib.IDDevice_Stop.argtypes = [IDDeviceHandle]
idviewer_lib.IDDevice_Stop.restype = c_long

idviewer_lib.IDDevice_Close.argtypes = [IDDeviceHandle]
idviewer_lib.IDDevice_Close.restype = c_long

#getDeviceInfo 获取设备信息(SN/MAC/IP/MODEL)
idviewer_lib.IDDevice_GetDeviceInfo.argtypes = [IDDeviceHandle,POINTER(IDDeviceInfo)]
idviewer_lib.IDDevice_GetDeviceInfo.restype = c_long

idviewer_lib.IDDevice_GetHardWareParams.argtypes = [IDDeviceHandle]
idviewer_lib.IDDevice_GetHardWareParams.restype = IDDeviceHarewareParams

idviewer_lib.IDDevice_GetSolutionList.argtypes = [IDDeviceHandle,c_int]
idviewer_lib.IDDevice_GetSolutionList.restype = POINTER(StringList)

idviewer_lib.IDDevice_SetRunningSolution.argtypes = [IDDeviceHandle,POINTER(ctypes.c_char),c_int]
idviewer_lib.IDDevice_SetRunningSolution.restype = c_long

idviewer_lib.IDDevice_GetRunningSolution.argtypes = [IDDeviceHandle,POINTER(ctypes.c_char),c_int]
idviewer_lib.IDDevice_GetRunningSolution.restype = c_long

idviewer_lib.IDDevice_UploadSolution.argtypes = [IDDeviceHandle,POINTER(ctypes.c_char),POINTER(ctypes.c_char),c_int]
idviewer_lib.IDDevice_UploadSolution.restype = c_long

idviewer_lib.IDDevice_DownLoadSolution.argtypes = [IDDeviceHandle,POINTER(ctypes.c_char),POINTER(ctypes.c_char),c_int]
idviewer_lib.IDDevice_DownLoadSolution.restype = c_long

idviewer_lib.IDDevice_DeleteSolution.argtypes = [IDDeviceHandle,POINTER(ctypes.c_char),c_int]
idviewer_lib.IDDevice_DeleteSolution.restype = c_long

idviewer_lib.IDDevice_Release.argtypes = [IDDeviceHandle]
idviewer_lib.IDDevice_Release.restype = None

idviewer_lib.IDDevice_FreeSolutionList.argtypes = [POINTER(StringList)]
idviewer_lib.IDDevice_FreeSolutionList.restype = None

# IDCodeParam 相关函数
idviewer_lib.IDCodeParam_Create.argtypes = []
idviewer_lib.IDCodeParam_Create.restype = IDCodeParamHandle

idviewer_lib.IDCodeParam_CreateCopy.argtypes = [IDCodeParamHandle]
idviewer_lib.IDCodeParam_CreateCopy.restype = IDCodeParamHandle

idviewer_lib.IDCodeParam_CreateFromQRCodeParam.argtypes = [POINTER(IDQRCodeParam)]
idviewer_lib.IDCodeParam_CreateFromQRCodeParam.restype = IDCodeParamHandle

idviewer_lib.IDCodeParam_CreateFromDMCodeParam.argtypes = [POINTER(IDDMCodeParam)]
idviewer_lib.IDCodeParam_CreateFromDMCodeParam.restype = IDCodeParamHandle

idviewer_lib.IDCodeParam_CreateFromPDF417CodeParam.argtypes = [POINTER(IDPDF417CodeParam)]
idviewer_lib.IDCodeParam_CreateFromPDF417CodeParam.restype = IDCodeParamHandle

idviewer_lib.IDCodeParam_CreateFromBarCodeParam.argtypes = [POINTER(IDBarCodeParam)]
idviewer_lib.IDCodeParam_CreateFromBarCodeParam.restype = IDCodeParamHandle

idviewer_lib.IDCodeParam_CreateFromMicroQRParam.argtypes = [POINTER(IDMicroQRParam)]
idviewer_lib.IDCodeParam_CreateFromMicroQRParam.restype = IDCodeParamHandle

idviewer_lib.IDCodeParam_Assign.argtypes = [IDCodeParamHandle, IDCodeParamHandle]
idviewer_lib.IDCodeParam_Assign.restype = None

idviewer_lib.IDCodeParam_SetQRCodeParam.argtypes = [IDCodeParamHandle, POINTER(IDQRCodeParam)]
idviewer_lib.IDCodeParam_SetQRCodeParam.restype = None

idviewer_lib.IDCodeParam_GetQRCodeParam.argtypes = [IDCodeParamHandle]
idviewer_lib.IDCodeParam_GetQRCodeParam.restype = POINTER(IDQRCodeParam)

idviewer_lib.IDCodeParam_SetDMCodeParam.argtypes = [IDCodeParamHandle, POINTER(IDDMCodeParam)]
idviewer_lib.IDCodeParam_SetDMCodeParam.restype = None

idviewer_lib.IDCodeParam_GetDMCodeParam.argtypes = [IDCodeParamHandle]
idviewer_lib.IDCodeParam_GetDMCodeParam.restype = POINTER(IDDMCodeParam)

idviewer_lib.IDCodeParam_SetStackedCodeParam.argtypes = [IDCodeParamHandle, POINTER(IDPDF417CodeParam)]
idviewer_lib.IDCodeParam_SetStackedCodeParam.restype = None

idviewer_lib.IDCodeParam_GetStackedCodeParam.argtypes = [IDCodeParamHandle]
idviewer_lib.IDCodeParam_GetStackedCodeParam.restype = POINTER(IDPDF417CodeParam)

idviewer_lib.IDCodeParam_SetBarCodeParam.argtypes = [IDCodeParamHandle, POINTER(IDBarCodeParam)]
idviewer_lib.IDCodeParam_SetBarCodeParam.restype = None

idviewer_lib.IDCodeParam_GetBarCodeParam.argtypes = [IDCodeParamHandle]
idviewer_lib.IDCodeParam_GetBarCodeParam.restype = POINTER(IDBarCodeParam)

idviewer_lib.IDCodeParam_SetMicroQRParam.argtypes = [IDCodeParamHandle, POINTER(IDMicroQRParam)]
idviewer_lib.IDCodeParam_SetMicroQRParam.restype = None

idviewer_lib.IDCodeParam_GetMicroQRParam.argtypes = [IDCodeParamHandle]
idviewer_lib.IDCodeParam_GetMicroQRParam.restype = POINTER(IDMicroQRParam)

idviewer_lib.IDCodeParam_GetType.argtypes = [IDCodeParamHandle]
idviewer_lib.IDCodeParam_GetType.restype = c_uint

# IDGeneralParam 相关函数
idviewer_lib.IDGeneralParam_Create.argtypes = []
idviewer_lib.IDGeneralParam_Create.restype = IDGeneralParamHandle

idviewer_lib.IDGeneralParam_Create_Bool.argtypes = [c_bool]
idviewer_lib.IDGeneralParam_Create_Bool.restype = IDGeneralParamHandle

idviewer_lib.IDGeneralParam_Create_Char.argtypes = [c_char_p]
idviewer_lib.IDGeneralParam_Create_Char.restype = IDGeneralParamHandle

idviewer_lib.IDGeneralParam_Create_UnsignedChar.argtypes = [c_ubyte]
idviewer_lib.IDGeneralParam_Create_UnsignedChar.restype = IDGeneralParamHandle

idviewer_lib.IDGeneralParam_Create_Float.argtypes = [c_float]
idviewer_lib.IDGeneralParam_Create_Float.restype = IDGeneralParamHandle

idviewer_lib.IDGeneralParam_Create_UnsignedShort.argtypes = [ctypes.c_ushort]
idviewer_lib.IDGeneralParam_Create_UnsignedShort.restype = IDGeneralParamHandle

idviewer_lib.IDGeneralParam_Create_UnsignedInt.argtypes = [c_uint]
idviewer_lib.IDGeneralParam_Create_UnsignedInt.restype = IDGeneralParamHandle

idviewer_lib.IDGeneralParam_Create_UnsignedLong.argtypes = [ctypes.c_ulong]
idviewer_lib.IDGeneralParam_Create_UnsignedLong.restype = IDGeneralParamHandle

idviewer_lib.IDGeneralParam_Create_Long.argtypes = [c_long]
idviewer_lib.IDGeneralParam_Create_Long.restype = IDGeneralParamHandle

idviewer_lib.IDGeneralParam_Create_Int.argtypes = [c_int]
idviewer_lib.IDGeneralParam_Create_Int.restype = IDGeneralParamHandle

idviewer_lib.IDGeneralParam_Create_Short.argtypes = [ctypes.c_short]
idviewer_lib.IDGeneralParam_Create_Short.restype = IDGeneralParamHandle

idviewer_lib.IDGeneralParam_Create_VarPoint.argtypes = [VarPointHandle]
idviewer_lib.IDGeneralParam_Create_VarPoint.restype = IDGeneralParamHandle

idviewer_lib.IDGeneralParam_Create_VarFlags.argtypes = [VarFlagsHandle]
idviewer_lib.IDGeneralParam_Create_VarFlags.restype = IDGeneralParamHandle

idviewer_lib.IDGeneralParam_Create_VectorDouble.argtypes = [POINTER(c_double), c_size_t]
idviewer_lib.IDGeneralParam_Create_VectorDouble.restype = IDGeneralParamHandle

idviewer_lib.IDGeneralParam_Create_VectorString.argtypes = [POINTER(c_char_p), c_size_t]
idviewer_lib.IDGeneralParam_Create_VectorString.restype = IDGeneralParamHandle

idviewer_lib.IDGeneralParam_Create_VectorBool.argtypes = [POINTER(c_bool), c_size_t]
idviewer_lib.IDGeneralParam_Create_VectorBool.restype = IDGeneralParamHandle

idviewer_lib.IDGeneralParam_SetName.argtypes = [IDGeneralParamHandle, c_char_p]
idviewer_lib.IDGeneralParam_SetName.restype = None

idviewer_lib.IDGeneralParam_GetName.argtypes = [IDGeneralParamHandle, c_char_p]
idviewer_lib.IDGeneralParam_GetName.restype = None

idviewer_lib.IDGeneralParam_GetType.argtypes = [IDGeneralParamHandle]
idviewer_lib.IDGeneralParam_GetType.restype = c_uint

idviewer_lib.IDGeneralParam_SetComment.argtypes = [IDGeneralParamHandle, c_char_p]
idviewer_lib.IDGeneralParam_SetComment.restype = None

idviewer_lib.IDGeneralParam_GetComment.argtypes = [IDGeneralParamHandle, c_char_p]
idviewer_lib.IDGeneralParam_GetComment.restype = None

idviewer_lib.IDGeneralParam_GetID.argtypes = [IDGeneralParamHandle]
idviewer_lib.IDGeneralParam_GetID.restype = c_int

idviewer_lib.IDGeneralParam_SetID.argtypes = [IDGeneralParamHandle, c_int]
idviewer_lib.IDGeneralParam_SetID.restype = None

idviewer_lib.IDGeneralParam_ToInt.argtypes = [IDGeneralParamHandle]
idviewer_lib.IDGeneralParam_ToInt.restype = c_int

idviewer_lib.IDGeneralParam_ToChar.argtypes = [IDGeneralParamHandle]
idviewer_lib.IDGeneralParam_ToChar.restype = c_ubyte

idviewer_lib.IDGeneralParam_ToFloat.argtypes = [IDGeneralParamHandle]
idviewer_lib.IDGeneralParam_ToFloat.restype = c_float

idviewer_lib.IDGeneralParam_ToUShort.argtypes = [IDGeneralParamHandle]
idviewer_lib.IDGeneralParam_ToUShort.restype = ctypes.c_ushort

idviewer_lib.IDGeneralParam_ToUInt.argtypes = [IDGeneralParamHandle]
idviewer_lib.IDGeneralParam_ToUInt.restype = c_uint

idviewer_lib.IDGeneralParam_ToULong.argtypes = [IDGeneralParamHandle]
idviewer_lib.IDGeneralParam_ToULong.restype = ctypes.c_ulong

idviewer_lib.IDGeneralParam_ToShort.argtypes = [IDGeneralParamHandle]
idviewer_lib.IDGeneralParam_ToShort.restype = ctypes.c_short

idviewer_lib.IDGeneralParam_ToLong.argtypes = [IDGeneralParamHandle]
idviewer_lib.IDGeneralParam_ToLong.restype = c_long

idviewer_lib.IDGeneralParam_ToCharItr.argtypes = [IDGeneralParamHandle]
idviewer_lib.IDGeneralParam_ToCharItr.restype = c_char_p

idviewer_lib.IDGeneralParam_ToBool.argtypes = [IDGeneralParamHandle]
idviewer_lib.IDGeneralParam_ToBool.restype = c_bool

idviewer_lib.IDGeneralParam_ToNumber.argtypes = [IDGeneralParamHandle]
idviewer_lib.IDGeneralParam_ToNumber.restype = c_double

idviewer_lib.IDGeneralParam_FreeCharItr.argtypes = [c_char_p]
idviewer_lib.IDGeneralParam_FreeCharItr.restype = None

#获取illuminanatbrightness 数量
idviewer_lib.IDDevice_GetIlluminanatbrightnessLength.argtypes = [IDDeviceHandle]
idviewer_lib.IDDevice_GetIlluminanatbrightnessLength.restype = c_long

#获取illuminanatbrightness
idviewer_lib.IDDevice_GetIlluminanatbrightness.argtypes = [IDDeviceHandle, c_uint]
idviewer_lib.IDDevice_GetIlluminanatbrightness.restype = c_long

#IDCallback

idviewer_lib.IDCallback_ResultNotify_.argtypes = [IDDeviceHandle, IDCallback_resultNotify]
idviewer_lib.IDCallback_ResultNotify_.restype = None

#当前ID解码结果信息
idviewer_lib.IDCallback_GetIDDecodeInfo.argtypes = [IDDecodeInfoHandel]
idviewer_lib.IDCallback_GetIDDecodeInfo.restype = IDDecodeInfo

#当前IDROI解码结果信息
idviewer_lib.IDCallback_GetIDDecodeROIInfo.argtypes = [IDDecodeInfoHandel,ctypes.c_uint]
idviewer_lib.IDCallback_GetIDDecodeROIInfo.restype = IDDecodeROIInfo

#当前IDResult解码结果信息
idviewer_lib.IDCallback_GetIDDecodeResult.argtypes = [IDDecodeInfoHandel,ctypes.c_uint,ctypes.c_uint]
idviewer_lib.IDCallback_GetIDDecodeResult.restype = IDDecodeResult

#当前DM解码结果信息
idviewer_lib.IDCallback_GetIDDMCodeResult.argtypes = [IDDecodeInfoHandel,c_uint, c_uint, c_uint, IDDMCodeResult]
idviewer_lib.IDCallback_GetIDDMCodeResult.restype = c_long

#当前QR解码结果信息
idviewer_lib.IDCallback_GetID_QR_CODE_Result.argtypes = [IDDecodeInfoHandel,c_uint, c_uint, c_uint, IDQRCodeResult]
idviewer_lib.IDCallback_GetID_QR_CODE_Result.restype = c_long

#当前PDF417解码结果信息
idviewer_lib.IDCallback_GetIDPDF417CodeResult.argtypes = [IDDecodeInfoHandel,c_uint, c_uint, c_uint, IDPDF417CodeResult]
idviewer_lib.IDCallback_GetIDPDF417CodeResult.restype = c_long

#当前BAR解码结果信息
idviewer_lib.IDCallback_GetIDBarCodeResult.argtypes = [IDDecodeInfoHandel,c_uint, c_uint, c_uint, IDBARCodeResult]
idviewer_lib.IDCallback_GetIDBarCodeResult.restype = c_long

# IDVIEWER 相关函数
idviewer_lib.IDVIEWER_Init_.argtypes = []
idviewer_lib.IDVIEWER_Init_.restype = c_long

idviewer_lib.IDVIEWER_DiscoveryDevices_.argtypes = [c_uint]
idviewer_lib.IDVIEWER_DiscoveryDevices_.restype = IDDevicesListHandle

idviewer_lib.IDVIEWER_GetDevicesLength_.argtypes = [IDDevicesListHandle]
idviewer_lib.IDVIEWER_GetDevicesLength_.restype = c_long

idviewer_lib.IDVIEWER_SelectIDDeviceInfo_.argtypes = [IDDevicesListHandle, POINTER(IDDeviceInfo), c_uint]
idviewer_lib.IDVIEWER_SelectIDDeviceInfo_.restype = c_long

idviewer_lib.IDVIEWER_SetIP_.argtypes = [POINTER(IDDeviceInfo), POINTER(c_char), POINTER(c_char), POINTER(c_char), c_bool]
idviewer_lib.IDVIEWER_SetIP_.restype = c_long

#idviewer_lib.IDVIEWER_CreateDevice_.argtypes = [POINTER(IDDeviceInfo), POINTER(IDDeviceHandle)]
#idviewer_lib.IDVIEWER_CreateDevice_.restype = c_long

idviewer_lib.IDVIEWER_CreateDeviceBySN_.argtypes = [POINTER(c_char), POINTER(IDDeviceHandle)]
idviewer_lib.IDVIEWER_CreateDeviceBySN_.restype = c_long

idviewer_lib.IDVIEWER_CreateDeviceByIP_.argtypes = [POINTER(c_char), POINTER(IDDeviceHandle)]
idviewer_lib.IDVIEWER_CreateDeviceByIP_.restype = c_long

idviewer_lib.IDVIEWER_UnInit_.argtypes = [IDDevicesListHandle]
idviewer_lib.IDVIEWER_UnInit_.restype = c_long

# 新增的IDDevice函数
idviewer_lib.IDDevice_CaptureImage.argtypes = [IDDeviceHandle, IDImageHandle]
idviewer_lib.IDDevice_CaptureImage.restype = c_long

idviewer_lib.IDDevice_SetLasersightEnable.argtypes = [IDDeviceHandle, c_bool]
idviewer_lib.IDDevice_SetLasersightEnable.restype = c_long

idviewer_lib.IDDevice_IsDebugging.argtypes = [IDDeviceHandle]
idviewer_lib.IDDevice_IsDebugging.restype = c_long

# ROI相关函数
idviewer_lib.IDDevice_getROIInfoLength.argtypes = [IDDeviceHandle]
idviewer_lib.IDDevice_getROIInfoLength.restype = c_long

idviewer_lib.IDDevice_getROIInfo.argtypes = [IDDeviceHandle, c_int]
idviewer_lib.IDDevice_getROIInfo.restype = IDROIInfo

idviewer_lib.IDDevice_DeleteROI.argtypes = [IDDeviceHandle, c_int]
idviewer_lib.IDDevice_DeleteROI.restype = c_long

idviewer_lib.IDDevice_AddROI.argtypes = [IDDeviceHandle, IDROIInfo]
idviewer_lib.IDDevice_AddROI.restype = c_long

idviewer_lib.IDDevice_ModifyROI.argtypes = [IDDeviceHandle, c_int, IDPoint, IDPoint]
idviewer_lib.IDDevice_ModifyROI.restype = c_long

idviewer_lib.IDDevice_ClearROI.argtypes = [IDDeviceHandle]
idviewer_lib.IDDevice_ClearROI.restype = c_long

idviewer_lib.IDDevice_SetROICodeNum.argtypes = [IDDeviceHandle, c_int, c_int]
idviewer_lib.IDDevice_SetROICodeNum.restype = c_long

# 图像ROI相关函数
idviewer_lib.IDDevice_AddImageROI.argtypes = [IDDeviceHandle, POINTER(IDImageROI)]
idviewer_lib.IDDevice_AddImageROI.restype = c_long

idviewer_lib.IDDevice_DeleteImageROI.argtypes = [IDDeviceHandle, c_int]
idviewer_lib.IDDevice_DeleteImageROI.restype = c_long

idviewer_lib.IDDevice_ModifyImageROI.argtypes = [IDDeviceHandle, c_int, IDPoint, IDPoint]
idviewer_lib.IDDevice_ModifyImageROI.restype = c_long

idviewer_lib.IDDevice_GetImageROIsLength.argtypes = [IDDeviceHandle]
idviewer_lib.IDDevice_GetImageROIsLength.restype = c_long

idviewer_lib.IDDevice_GetImageROIsInfo.argtypes = [IDDeviceHandle, c_uint]
idviewer_lib.IDDevice_GetImageROIsInfo.restype = IDImageROI

idviewer_lib.IDDevice_ClearImageROI.argtypes = [IDDeviceHandle]
idviewer_lib.IDDevice_ClearImageROI.restype = c_long

# 代码类型相关函数
idviewer_lib.IDDevice_AddCodeType.argtypes = [IDDeviceHandle, c_uint]
idviewer_lib.IDDevice_AddCodeType.restype = c_long

idviewer_lib.IDDevice_DeleteCodeType.argtypes = [IDDeviceHandle, c_uint]
idviewer_lib.IDDevice_DeleteCodeType.restype = c_long

idviewer_lib.IDDevice_ClearCodeType.argtypes = [IDDeviceHandle]
idviewer_lib.IDDevice_ClearCodeType.restype = c_long

idviewer_lib.IDDevice_GetCodeTypesLength.argtypes = [IDDeviceHandle]
idviewer_lib.IDDevice_GetCodeTypesLength.restype = c_long

idviewer_lib.IDDevice_GetCodeTypesInfo.argtypes = [IDDeviceHandle, c_uint]
idviewer_lib.IDDevice_GetCodeTypesInfo.restype = c_uint

idviewer_lib.IDDevice_SetCodeCategoryParam.argtypes = [IDDeviceHandle, c_uint, IDCodeParamHandle]
idviewer_lib.IDDevice_SetCodeCategoryParam.restype = c_long

# 对焦相关函数
idviewer_lib.IDDevice_GetFocusLocation.argtypes = [IDDeviceHandle, POINTER(c_int)]
idviewer_lib.IDDevice_GetFocusLocation.restype = c_long

idviewer_lib.IDDevice_AutoFocus.argtypes = [IDDeviceHandle, c_int, POINTER(c_int)]
idviewer_lib.IDDevice_AutoFocus.restype = c_long

idviewer_lib.IDDevice_SetFocusLocation.argtypes = [IDDeviceHandle, c_int, c_int]
idviewer_lib.IDDevice_SetFocusLocation.restype = c_long

# 曝光、增益、伽马相关函数
idviewer_lib.IDDevice_SetExposure.argtypes = [IDDeviceHandle, c_int, c_double]
idviewer_lib.IDDevice_SetExposure.restype = c_long

idviewer_lib.IDDevice_SetGain.argtypes = [IDDeviceHandle, c_int, c_int]
idviewer_lib.IDDevice_SetGain.restype = c_long

idviewer_lib.IDDevice_SetGamma.argtypes = [IDDeviceHandle, c_int, c_double]
idviewer_lib.IDDevice_SetGamma.restype = c_long

idviewer_lib.IDDevice_SetIlluminate.argtypes = [IDDeviceHandle, c_int, c_int, c_int]
idviewer_lib.IDDevice_SetIlluminate.restype = c_long

idviewer_lib.IDDevice_SetIlluminateEnable.argtypes = [IDDeviceHandle, c_int, c_int, c_bool]
idviewer_lib.IDDevice_SetIlluminateEnable.restype = c_long

idviewer_lib.IDDevice_GetIlluminanatbrightness.argtypes = [IDDeviceHandle, c_uint]
idviewer_lib.IDDevice_GetIlluminanatbrightness.restype = IDNodeParam

# 获取所有参数函数
idviewer_lib.IDDevice_GetTriggerAllParams.argtypes = [IDDeviceHandle, IDTriggerParams, IDHardwareTrigger, 
    IDTcpServerTrigger, IDTcpClientTrigger, IDSerialPortTrigger, IDUDPTrigger]
idviewer_lib.IDDevice_GetTriggerAllParams.restype = c_long

idviewer_lib.IDDevice_GetDataconfigAllParams.argtypes = [IDDeviceHandle, IDFilterInfo, IDFilterRules, IDDataConfig]
idviewer_lib.IDDevice_GetDataconfigAllParams.restype = c_long

idviewer_lib.IDDevice_GetCommunicationAllParams.argtypes = [IDDeviceHandle, IDTcpServerCommunication, IDTcpClientCommunication, 
    IDSerialPortCommunication, IDKeyboardConfig, IDEipConfig, IDModbusConfig, IDProfinetConfig, IDFtpConfig, 
    IDWebpageConfig, IDFinsConfig, IDHttpConfig, IDNetworkingConfig]
idviewer_lib.IDDevice_GetCommunicationAllParams.restype = c_long

idviewer_lib.IDDevice_GetCommunicationAllParams_V2.argtypes = [IDDeviceHandle, IDTcpServerCommunication, IDTcpClientCommunication, 
    IDSerialPortCommunication, IDKeyboardConfig, IDEipConfig, IDModbusConfig, IDProfinetConfig, IDFtpConfig, 
    IDWebpageConfig, IDFinsConfig, IDHttpConfig, IDNetworkingConfig, POINTER(IDMcConfig), POINTER(IDUdpConfig)]
idviewer_lib.IDDevice_GetCommunicationAllParams_V2.restype = c_long

# 方案下载
idviewer_lib.IDDevice_DownLoadCurrentSolution.argtypes = [IDDeviceHandle]
idviewer_lib.IDDevice_DownLoadCurrentSolution.restype = c_long

# MC相关函数
idviewer_lib.IDDevice_OpenMC.argtypes = [IDDeviceHandle, c_uint, c_uint, c_char_p, c_int, c_int, c_bool, c_int, c_int]
idviewer_lib.IDDevice_OpenMC.restype = c_long

idviewer_lib.IDDevice_CloseMC.argtypes = [IDDeviceHandle]
idviewer_lib.IDDevice_CloseMC.restype = c_long

idviewer_lib.IDDevice_GetMcInfo.argtypes = [IDDeviceHandle, POINTER(c_uint), POINTER(c_uint), POINTER(c_char_p), 
    POINTER(c_int), POINTER(c_int), POINTER(c_bool), POINTER(c_int), POINTER(c_int)]
idviewer_lib.IDDevice_GetMcInfo.restype = c_long

# 封装一些常用函数
def init_idviewer():
    return idviewer_lib.IDVIEWER_Init_()

def discover_devices(discovery_time=200):
    return idviewer_lib.IDVIEWER_DiscoveryDevices_(discovery_time)

def get_devices_length(devices_list):
    return idviewer_lib.IDVIEWER_GetDevicesLength_(devices_list)

def select_device_info(device_list_handle, index):
   device_info = IDDeviceInfo()
   result_code = idviewer_lib.IDVIEWER_SelectIDDeviceInfo_(device_list_handle,byref(device_info),c_uint(index))
   return result_code,device_info

# def create_device(device_info):
#     device_handle = IDDeviceHandle()
#     result = idviewer_lib.IDVIEWER_CreateDevice_(ctypes.byref(device_info), ctypes.byref(device_handle))
#     return result, device_handle

def uninit_idviewer(devices_list):
    return idviewer_lib.IDVIEWER_UnInit_(devices_list)

# 回调函数相关
idviewer_lib.IDCallback_ResultNotify_.argtypes = [IDDeviceHandle, IDCallback_resultNotify]
idviewer_lib.IDCallback_ResultNotify_.restype = None

idviewer_lib.IDCallback_ResultNotify_Image_.argtypes = [IDDeviceHandle, IDCallback_resultNotify_Image]
idviewer_lib.IDCallback_ResultNotify_Image_.restype = None

# 解码信息相关函数
idviewer_lib.IDCallback_GetIDDecodeInfo.argtypes = [IDDecodeInfoHandel]
idviewer_lib.IDCallback_GetIDDecodeInfo.restype = IDDecodeInfo

idviewer_lib.IDCallback_GetIDDecodeInfo_A.argtypes = [IDDecodeInfoHandel, POINTER(IDDecodeInfo)]
idviewer_lib.IDCallback_GetIDDecodeInfo_A.restype = c_long

idviewer_lib.IDCallback_GetIDDecodeROIInfo.argtypes = [IDDecodeInfoHandel, c_uint]
idviewer_lib.IDCallback_GetIDDecodeROIInfo.restype = IDDecodeROIInfo

idviewer_lib.IDCallback_GetIDDecodeResult.argtypes = [IDDecodeInfoHandel, c_uint]
idviewer_lib.IDCallback_GetIDDecodeResult.restype = IDDecodeResult

idviewer_lib.IDCallback_CheckDeCodeTypeResult.argtypes = [IDDecodeInfoHandel, c_uint, c_uint]
idviewer_lib.IDCallback_CheckDeCodeTypeResult.restype = c_long

# DM码相关函数
idviewer_lib.IDCallback_GetIDDMCodeResult.argtypes = [IDDecodeInfoHandel, c_uint, c_uint, POINTER(IDDMCodeResult)]
idviewer_lib.IDCallback_GetIDDMCodeResult.restype = c_long

idviewer_lib.IDCallback_GetIDDMCodeResult_QualityDM15415.argtypes = [IDDecodeInfoHandel, c_uint, c_uint, POINTER(IDQualityDM15415)]
idviewer_lib.IDCallback_GetIDDMCodeResult_QualityDM15415.restype = c_long

idviewer_lib.IDCallback_GetIDDMCodeResult_QUALITY_DM_29158.argtypes = [IDDecodeInfoHandel, c_uint, c_uint, POINTER(IDQualityDM29158)]
idviewer_lib.IDCallback_GetIDDMCodeResult_QUALITY_DM_29158.restype = c_long

# QR码相关函数
idviewer_lib.IDCallback_GetID_QR_CODE_Result.argtypes = [IDDecodeInfoHandel, c_uint, c_uint, POINTER(IDQRCodeResult)]
idviewer_lib.IDCallback_GetID_QR_CODE_Result.restype = c_long

idviewer_lib.IDCallback_GetID_QR_CODE_Result_IDQualityQR15415.argtypes = [IDDecodeInfoHandel, c_uint, c_uint, POINTER(IDQualityQR15415)]
idviewer_lib.IDCallback_GetID_QR_CODE_Result_IDQualityQR15415.restype = c_long

# idviewer_lib.IDCallback_GetID_QR_CODE_Result_IDQualityQR29518.argtypes = [IDDecodeInfoHandel, c_uint, c_uint, POINTER(IDQualityQR29518)]
# idviewer_lib.IDCallback_GetID_QR_CODE_Result_IDQualityQR29518.restype = c_long

# PDF417码相关函数
idviewer_lib.IDCallback_GetIDPDF417CodeResult.argtypes = [IDDecodeInfoHandel, c_uint, c_uint, POINTER(IDPDF417CodeResult)]
idviewer_lib.IDCallback_GetIDPDF417CodeResult.restype = c_long

# idviewer_lib.IDCallback_GetIDPDF417CodeResult_IDQualityPDF417_15415.argtypes = [IDDecodeInfoHandel, c_uint, c_uint, POINTER(IDQualityPDF41715415)]
# idviewer_lib.IDCallback_GetIDPDF417CodeResult_IDQualityPDF417_15415.restype = c_long

# 条形码相关函数
idviewer_lib.IDCallback_GetIDBarCodeResult.argtypes = [IDDecodeInfoHandel, c_uint, c_uint, POINTER(IDBARCodeResult)]
idviewer_lib.IDCallback_GetIDBarCodeResult.restype = c_long

idviewer_lib.IDCallback_GetIDBarCodeResult_IDQuality15416.argtypes = [IDDecodeInfoHandel, c_uint, c_uint, POINTER(IDQuality15416)]
idviewer_lib.IDCallback_GetIDBarCodeResult_IDQuality15416.restype = c_long

# 位置相关函数
idviewer_lib.IDCallback_GetIDResultPosition.argtypes = [IDDecodeInfoHandel, c_uint, c_uint, c_uint, c_uint, POINTER(IDPoint)]
idviewer_lib.IDCallback_GetIDResultPosition.restype = c_long

# 更多设备函数
idviewer_lib.IDDevice_GetSolutionImage.argtypes = [IDDeviceHandle, POINTER(IDSolutionImage)]
idviewer_lib.IDDevice_GetSolutionImage.restype = c_long

idviewer_lib.IDDevice_GetSolutionImageParams.argtypes = [IDDeviceHandle, c_int, POINTER(IDSolutionImageParams)]
idviewer_lib.IDDevice_GetSolutionImageParams.restype = c_long

idviewer_lib.IDDevice_GetSolutionImageIlluminant.argtypes = [IDDeviceHandle, c_int, c_int, POINTER(IDSolutionImageIlluminant)]
idviewer_lib.IDDevice_GetSolutionImageIlluminant.restype = c_long

idviewer_lib.IDDevice_AppendLastImageParam.argtypes = [IDDeviceHandle]
idviewer_lib.IDDevice_AppendLastImageParam.restype = c_long

idviewer_lib.IDDevice_DeleteImageParamAtIndex.argtypes = [IDDeviceHandle, c_int]
idviewer_lib.IDDevice_DeleteImageParamAtIndex.restype = c_long

idviewer_lib.IDDevice_SetAutoExposureEnabled.argtypes = [IDDeviceHandle, c_bool]
idviewer_lib.IDDevice_SetAutoExposureEnabled.restype = c_long

idviewer_lib.IDDevice_GetExposure.argtypes = [IDDeviceHandle, POINTER(c_double)]
idviewer_lib.IDDevice_GetExposure.restype = c_long

idviewer_lib.IDDevice_SetAutoGainEnabled.argtypes = [IDDeviceHandle, c_bool]
idviewer_lib.IDDevice_SetAutoGainEnabled.restype = c_long

idviewer_lib.IDDevice_GetGainCount.argtypes = [IDDeviceHandle, POINTER(c_int)]
idviewer_lib.IDDevice_GetGainCount.restype = c_long

idviewer_lib.IDDevice_GetGain.argtypes = [IDDeviceHandle, POINTER(c_int)]
idviewer_lib.IDDevice_GetGain.restype = c_long

idviewer_lib.IDDevice_GetGain_1330.argtypes = [IDDeviceHandle, c_int, POINTER(c_double)]
idviewer_lib.IDDevice_GetGain_1330.restype = c_long

idviewer_lib.IDDevice_GetGainValueByIndex_1330.argtypes = [IDDeviceHandle, c_int, POINTER(c_double)]
idviewer_lib.IDDevice_GetGainValueByIndex_1330.restype = c_long

idviewer_lib.IDDevice_GetGamma.argtypes = [IDDeviceHandle, POINTER(c_double)]
idviewer_lib.IDDevice_GetGamma.restype = c_long

# DI/DO参数相关函数
idviewer_lib.IDDevice_SetDIParam.argtypes = [IDDeviceHandle, c_uint, POINTER(IDDIParams)]
idviewer_lib.IDDevice_SetDIParam.restype = c_long

idviewer_lib.IDDevice_SetDOParam.argtypes = [IDDeviceHandle, c_uint, POINTER(IDDOParams)]
idviewer_lib.IDDevice_SetDOParam.restype = c_long

idviewer_lib.getIOConfigInputParamsLength.argtypes = [IDDeviceHandle]
idviewer_lib.getIOConfigInputParamsLength.restype = c_long

idviewer_lib.getIOConfigInputParamsInfo.argtypes = [IDDeviceHandle, c_uint, IDDIParams]
idviewer_lib.getIOConfigInputParamsInfo.restype = c_long

idviewer_lib.addDOParam.argtypes = [IDDeviceHandle, POINTER(IDDOParams)]
idviewer_lib.addDOParam.restype = c_long

idviewer_lib.getIOConfigOutputParamsLength.argtypes = [IDDeviceHandle]
idviewer_lib.getIOConfigOutputParamsLength.restype = c_long

idviewer_lib.getIOConfigOutputParamsInfo.argtypes = [IDDeviceHandle, c_uint, IDDOParams]
idviewer_lib.getIOConfigOutputParamsInfo.restype = c_long

# 过滤规则相关函数
idviewer_lib.IDDevice_SetFilterRules.argtypes = [IDDeviceHandle, IDFilterRules]
idviewer_lib.IDDevice_SetFilterRules.restype = c_long

idviewer_lib.IDDevice_RemoveFilterRules.argtypes = [IDDeviceHandle]
idviewer_lib.IDDevice_RemoveFilterRules.restype = c_long

# 环境变量相关函数
idviewer_lib.IDDevice_AddEnvironmentVariable.argtypes = [IDDeviceHandle, c_char_p, IDGeneralParamHandle]
idviewer_lib.IDDevice_AddEnvironmentVariable.restype = c_long

idviewer_lib.IDDevice_DeleteEnvironmentVariable.argtypes = [IDDeviceHandle, c_char_p]
idviewer_lib.IDDevice_DeleteEnvironmentVariable.restype = c_long

idviewer_lib.IDDevice_GetEnvironmentVariableNamesEX.argtypes = [IDDeviceHandle]
idviewer_lib.IDDevice_GetEnvironmentVariableNamesEX.restype = POINTER(StringList)

idviewer_lib.IDDevice_GetEnvironmentVariable.argtypes = [IDDeviceHandle, POINTER(c_char_p), IDGeneralParamHandle]
idviewer_lib.IDDevice_GetEnvironmentVariable.restype = c_long

# 参数值相关函数
idviewer_lib.IDDevice_GetParamValue.argtypes = [IDDeviceHandle, c_uint, IDGeneralParamHandle]
idviewer_lib.IDDevice_GetParamValue.restype = c_long

idviewer_lib.IDDevice_SetParamValue.argtypes = [IDDeviceHandle, c_uint, IDGeneralParamHandle]
idviewer_lib.IDDevice_SetParamValue.restype = c_long
