#include "SdkOperate.h"

void ShowMainMenu()
{
	const char* mainMenu[] = {
		"[ 0] 退出",
		"[ 1] 打开设备",
		"[ 2] 关闭设备",
		"[ 3] 开始运行",
		"[ 4] 开始调试",
		"[ 5] 停止",
		"[ 6] 检查设备是否打开",
		"[ 7] 检查是否运行中",
		"[ 8] 检查是否调试中",
		"[ 9] 检查是否已连接",
		"[10] 设置激光瞄准器",
		"[11] 捕获图像",
		"[12] 获取设备信息",
		"[13] 获取硬件参数",
		"[14] 获取当前硬件参数",
		"[15] 获取方案列表",
		"[16] 设置运行方案",
		"[17] 获取运行方案",
		"[18] 上传方案",
		"[19] 下载方案",
		"[20] 删除方案",
		"[21] 获取ROI信息",
		"[22] 添加ROI",
		"[23] 删除ROI",
		"[24] 修改ROI",
		"[25] 清除ROI",
		"[26] 设置ROI码数目",
		"[27] 获取算法ROI信息",
		"[28] 添加算法ROI",
		"[29] 清除算法ROI",
		"[30] 删除算法ROI",
		"[31] 修改算法ROI",
		"[32] 设置自动曝光",
		"[33] 设置曝光值",
		"[34] 获取曝光值",
		"[35] 设置自动增益",
		"[36] 设置增益值",
		"[37] 获取增益值",
		"[38] 自动对焦",
		"[39] 获取焦点位置",
		"[40] 设置焦点位置",
		"[41] 下载当前方案",
		"[42] 释放设备",
		"[43] 注册回调",
		"[44] 取消注册回调",
		"[45] 设置IP",
		"[46] 获取当前方案图像设置页参数",
		"[47] 基于最后一个参数节点新增图像参数组",
		"[48] 删除图像参数组",
		"[49] 使能参数组",
		"[50] 设置DI参数",
		"[51] 添加DI参数",
		"[52] 设置DO参数",
		"[53] 添加DO参数",
		"[54] 获取所有IO配置参数",
		"[55] 添加环境变量",
		"[56] 删除指定环境变量",
		"[57] 获取所有环境变量",
		"[58] 获取所有环境变量名",
		"[59] 根据变量名获取环境变量值",
		"[60] 打开MC(配置品牌型号、格式、IP、端口、起始地址等)",
		"[61] 关闭MC",
		"[62] 获取当前MC连接配置信息",
		"[63] 设置方案参数",
		"[64] 获取方案参数",
		"[65] 设置配置参数",
		"[66] 获取配置参数",
		"[67] 获取所有触发参数",
		"[68] 获取所有数据配置参数",
		"[69] 获取通信参数 (版本1)",
		"[70] 获取通信参数 (版本2)",
		"[71] 设置过滤规则",
		"[72] 删除过滤规则",
		"[73] 设置增益",
		"[74] 获取增益个数",
		"[75] 获取当前增益 (无参)",
		"[76] 获取当前增益 (指定参数组)",
		"[77] 获取增益列表指定索引值",
		"[78] 设置伽马",
		"[79] 获取伽马",
		"[80] 设置通道亮度",
		"[81] 获取通道亮度",
		"[82] 设置通道亮度使能",
		"[83] 添加图像ROI",
		"[84] 删除图像ROI",
		"[85] 修改图像ROI",
		"[86] 获取图像ROI列表",
		"[87] 清除所有图像ROI",
		"[88] 添加码制",
		"[89] 删除码制",
		"[90] 清除所有码制",
		"[91] 获取码制列表",
		"[92] 获取条码算法参数",
		"[93] 设置条码算法参数",
		"[94] 添加OCR",
		"[95] 删除OCR",
		"[96] 获取OCR",
		"[97] 获取算法参数",
		"[98] 设置算法参数",
	};

	while (true) {
		ClrScreen();
		ShowInfoTitle();
		ShowMenu(mainMenu, sizeof(mainMenu) / sizeof(mainMenu[0]));
		int op = WaitForNumInput(true, 0, 98);

		if (op == 0) {
			menuItem_ReleaseDevice();
			break;
		}

		switch (op) {
		case 1:
			menuItem_OpenDevice();
			break;
		case 2:
			menuItem_CloseDevice();
			break;
		case 3:
			menuItem_startRunning();
			break;
		case 4:
			menuItem_startDebugging();
			break;
		case 5:
			menuItem_Stop();
			break;
		case 6:
			menuItem_IsOpen();
			break;
		case 7:
			menuItem_IsRunning();
			break;
		case 8:
			menuItem_IsDebugging();
			break;
		case 9:
			menuItem_IsConnected();
			break;
		case 10:
			menuItem_SetLasersightEnable();
			break;
		case 11:
			menuItem_CaptureImage();
			break;
		case 12:
			menuItem_GetDeviceInfo();
			break;
		case 13:
			menuItem_GetHardwareParams();
			break;
		case 14:
			menuItem_GetCurrentHardwareParams();
			break;
		case 15:
			menuItem_GetSolutionList();
			break;
		case 16:
			menuItem_SetRunningSolution();
			break;
		case 17:
			menuItem_GetRunningSolution();
			break;
		case 18:
			menuItem_UploadSolution();
			break;
		case 19:
			menuItem_DownloadSolution();
			break;
		case 20:
			menuItem_DeleteSolution();
			break;
		case 21:
			menuItem_GetROIInfo();
			break;
		case 22:
			menuItem_AddROI();
			break;
		case 23:
			menuItem_DeleteROI();
			break;
		case 24:
			menuItem_ModifyROI();
			break;
		case 25:
			menuItem_ClearROI();
			break;
		case 26:
			menuItem_SetROICodeNum();
			break;
		case 27:
			menuItem_GetAlgorithmROIInfo();
			break;
		case 28:
			menuItem_AddAlgorithmROI();
			break;
		case 29:
			menuItem_ClearAlgorithmROI();
			break;
		case 30:
			menuItem_DeleteAlgorithmROI();
			break;
		case 31:
			menuItem_ModifyAlgorithmROI();
			break;
		case 32:
			menuItem_SetAutoExposureEnabled();
			break;
		case 33:
			menuItem_SetExposure();
			break;
		case 34:
			menuItem_GetExposure();
			break;
		case 35:
			menuItem_SetAutoGainEnabled();
			break;
		case 36:
			menuItem_SetGain();
			break;
		case 37:
			menuItem_GetGain();
			break;
		case 38:
			menuItem_AutoFocus();
			break;
		case 39:
			menuItem_GetFocusLocation();
			break;
		case 40:
			menuItem_SetFocusLocation();
			break;
		case 41:
			menuItem_DownloadCurrentSolution();
			break;
		case 42:
			menuItem_ReleaseDevice();
			return;
		case 43:
			menuItem_RegisterCallBack();
			break;
		case 44:
			menuItem_UnRegisterCallBack();
			break;
		case 45:
			menuItem_setIP();
			return;
		case 46:
			menuItem_getSolutionImageParams();
			break;
		case 47:
			menuItem_appendLastImageParam();
			break;
		case 48:
			menuItem_deleteImageParamAtIndex();
			break;
		case 49:
			menuItem_setImageParamEnabled();
			break;
		case 50:
			menuItem_setDIParam();
			break;
		case 51:
			menuItem_addDIParam();
			break;
		case 52:
			menuItem_setDOParam();
			break;
		case 53:
			menuItem_addDOParam();
			break;
		case 54:
			menuItem_getIOConfigAllParams();
			break;
		case 55:
			menuItem_addEnvironmentVariable();
			break;
		case 56:
			menuItem_deleteEnvironmentVariable();
			break;
		case 57:
			menuItem_getEnvironmentVariables();
			break;
		case 58:
			menuItem_getEnvironmentVariableNames();
			break;
		case 59:
			menuItem_getEnvironmentVariable();
			break;
		case 60:
			menuItem_openMC();
			break;
		case 61:
			menuItem_closeMC();
			break;
		case 62:
			menuItem_getMcInfo();
			break;
		case 63:
			menuItem_setParamValue_V2();
			break;
		case 64:
			menuItem_getParamValue();
			break;
		case 65:
			menuItem_setConfigValue();
			break;
		case 66:
			menuItem_getConfigValue();
			break;
		case 67:
			menuItem_getTriggerAllParams();
			break;
		case 68:
			menuItem_getDataconfigAllParams();
			break;
		case 69:
			menuItem_getCommunicationAllParams_v1();
			break;
		case 70:
			menuItem_getCommunicationAllParams_v2();
			break;
		case 71:
			menuItem_setFilterRules();
			break;
		case 72:
			menuItem_removeFilterRules();
			break;
		case 73:
			menuItem_setGain();
			break;
		case 74:
			menuItem_getGainCount();
			break;
		case 75:
			menuItem_getGain_noParam();
			break;
		case 76:
			menuItem_getGain_paramIndex();
			break;
		case 77:
			menuItem_getGainValueByIndex();
			break;
		case 78:
			menuItem_setGamma();
			break;
		case 79:
			menuItem_getGamma();
			break;
		case 80:
			menuItem_setIlluminate();
			break;
		case 81:
			menuItem_getIlluminate();
			break;
		case 82:
			menuItem_setIlluminateEnable();
			break;
		case 83:
			menuItem_addImageROI();
			break;
		case 84:
			menuItem_deleteImageROI();
			break;
		case 85:
			menuItem_modifyImageROI();
			break;
		case 86:
			menuItem_getImageROIs();
			break;
		case 87:
			menuItem_clearImageROI();
			break;
		case 88:
			menuItem_addCodeType();
			break;
		case 89:
			menuItem_deleteCodeType();
			break;
		case 90:
			menuItem_clearCodeType();
			break;
		case 91:
			menuItem_getCodeTypes();
			break;
		case 92:
			menuItem_getCodeCategoryParams();
			break;
		case 93:
			menuItem_setCodeCategoryParam();
			break;
		case 94:
			menuItem_addOCR();
			break;
		case 95:
			menuItem_deleteOCR();
			break;
		case 96:
			menuItem_getOCR();
			break;
		case 97:
			menuItem_getAlgorithmParams();
			break;
		case 98:
			menuItem_setAlgorithmParams();
			break;
		default:
			break;

		}

		waitEnterAnyKeyContinue();
	}
}

void ShowInfoTitle(void)
{
	printf("*******************************************\n");
	printf("* %-39s *\n", "IDViewer SDK Demo");
	printf("*******************************************\n");
}

void ShowMenu(const char* menuStr[], const unsigned int count)
{
	printf("-------------------------------------------\n");
	for (int index = 0; index < count; ++index)
	{
		printf("%s\n", menuStr[index]);
	}
	printf("-------------------------------------------\n");
	printf("Please enter your choice based on the menu option number: ");
}

void ClrScreen(void)
{
#if defined(_MSC_VER) || defined(_WIN32) || defined(_WIN64)
	system("cls");
#else
	system("clear");
#endif  // defined(_MSC_VER) || defined(_WIN32) || defined(_WIN64)
}

// 定义跨平台的输入函数
int CrossPlatformScan_Int(int* number)
{
#if defined(_WIN32) || defined(_WIN64)
	return scanf_s("%d", number);
#else
	return scanf("%d", number);
#endif
}

int CrossPlatformScan_Double(double* number)
{
#if defined(_WIN32) || defined(_WIN64)
	return scanf_s("%lf", number);
#else
	return scanf("%lf", number);
#endif
}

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

double WaitForDoubleNumInput()
{
	double dVal;
	while (true)
	{
		if (CrossPlatformScan_Double(&dVal) == 1)
		{
			break;
		}
		else
		{
			FlushInputBuffer();
			printf("Input error, please enter again: ");
		}
	}

	return dVal;
}

void waitEnterAnyKeyContinue()
{
#if defined(_MSC_VER) || defined(_WIN32) || defined(_WIN64)
	system("pause");
#else
	std::cout << "Press any key + enter to continue";

	//int numInput;
	//std::cin >> numInput;
	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
	std::cin.get();
#endif
}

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
            } else {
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

