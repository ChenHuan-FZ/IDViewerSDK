#pragma once

#include <stdio.h>
#include <stdlib.h>

#ifdef _MSC_VER
#if _MSC_VER > 1500
#include <inttypes.h>
#endif // _MSC_VER > 1500
#endif // _MSC_VER


#if defined(_WIN32) || defined(_WIN64)
#include <Windows.h>
#else

#endif

// ch:打印主菜单
void ShowMainMenu();

// ch:打印抬头
void ShowInfoTitle(void);
// ch:打印菜单
void ShowMenu(const char* menuStr[], const unsigned int count);
// ch:清空控制台输出
void ClrScreen(void);
// ch:等待用户输入数字
int WaitForNumInput(bool isLimit, int min, int max);
// ch:等待用户输入浮点数
double WaitForDoubleNumInput();
// ch:等待用户输入任意键结束
void waitEnterAnyKeyContinue();
// ch:等待用户输入Bool数
bool WaitForBoolInput();
std::string WaitForStringInput();

void FlushInputBuffer();
int CrossPlatformScan_Int(int* number);
int CrossPlatformScan_Double(double* number);
