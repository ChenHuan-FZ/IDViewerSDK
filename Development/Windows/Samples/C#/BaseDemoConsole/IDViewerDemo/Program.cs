using System;
using System.CodeDom.Compiler;
using System.Collections;
using System.Collections.Generic;
using System.ComponentModel;
using System.Diagnostics;
using System.IO;
using System.IO.Ports;
using System.Linq;
using System.Net.NetworkInformation;
using System.Reflection;
using System.Reflection.Emit;
using System.Runtime.InteropServices;
using System.Runtime.InteropServices.ComTypes;
using System.Text;
using System.Text.RegularExpressions;
using System.Threading;
using System.Threading.Tasks;
using System.Timers;
using System.Xml;
using System.Xml.Linq;
using static IDViewerDemo.IDViewerDefines;
using static IDViewerDemo.IDViewerSDK;
using static System.Net.Mime.MediaTypeNames;

namespace IDViewerDemo
{
    delegate void IDViewerCallBack(IntPtr device, IntPtr image, IntPtr decodeInfoHandel);
    class Program
    {
        static List<double> gainList = new List<double>();
        static string filepath = "D:\\text.bmp";
        static IDDOParamsCreate iDDOParamsCreate = new IDDOParamsCreate();
        static IDDOParams iDDOParams = iDDOParamsCreate.create();
        static IDDIParams iDDIParams = new IDDIParams();

        static IDDeviceInfo info = new IDDeviceInfo();
        static void Main(string[] args)
        {
            int option = 0;
            long result = IDViewerSDK.IDVIEWER_Init_();
            DiscoveryIDViewer();

            while (0 == result)
            {
                ClearScreen();
                Console.WriteLine("0) 退出程序");
                Console.WriteLine("1) 读码器操作");
                if (GetInputOption(ref option) == false) continue;
                switch (option)
                {
                    case 0:
                        return;
                    case 1:
                        MenuIDViewer();
                        break;
                    default:
                        break;
                }

            }
        }

        static void MenuIDViewer()
        {
            int option = 0;
            while (true)
            {
                ClearScreen();
                Console.WriteLine("0) 返回上一级");
                Console.WriteLine("1) 扫描所有读码器");
                Console.WriteLine("2) 通过SN号连接读码器");
                Console.WriteLine("3) 通过IP连接读码器");
                if (GetInputOption(ref option) == false) continue;
                switch (option)
                {
                    case 0:
                        return;
                    case 1:
                        DiscoveryIDViewer();
                        system("pause");
                        break;
                    case 2:
                        DiscoveryIDViewer_SN();
                        system("pause");
                        break;
                    case 3:
                        DiscoveryIDViewer_IP();
                        system("pause");
                        break;
                    default:
                        break;
                }
            }
        }


        static void DiscoveryIDViewer()
        {
            IntPtr deviceList = IDVIEWER_DiscoveryDevices_();
            long length = IDVIEWER_GetDevicesLength_(deviceList);
            Console.WriteLine("获取到读码器个数为：" + length);
            for (uint i = 0; i < length; i++)
            {
                IDVIEWER_SelectIDDeviceInfo_(deviceList, ref info, i);
                Console.WriteLine("[" + i + "]" + "SN:" + info.cameraSN + ",IP:" + info.cameraIP + ",Model:" +
              info.cameraModel + ",Adpter IP:" + info.networkIP);
            }
        }


        static void DiscoveryIDViewer_SN()
        {
            IntPtr device = IntPtr.Zero;
            IntPtr image = IntPtr.Zero;
            Console.WriteLine("请输入SN号");
            IDImage_Init(ref image);
            //String serialNum = "E23B290005";
            String serialNum = Console.ReadLine();
            long result = IDVIEWER_CreateDeviceBySN_(serialNum, ref device);
            Console.WriteLine(result);

            if (device != IntPtr.Zero && result == 0)
            {
                // 调用自定义的方法来处理设备操作
                OPT_DEVICE_OPEND(device, image, "" , serialNum);
            }
            else
            {
                Console.WriteLine("无法连接到设备。");
            }
        }

        static unsafe void DiscoveryIDViewer_IP()
        {
            IntPtr device = IntPtr.Zero;
            IntPtr image = IntPtr.Zero;
            Console.WriteLine("请输入读码器IP地址");
            IDImage_Init(ref image);
            String serialNum = "192.168.3.90";
            //String serialNum = Console.ReadLine();
            long result = IDVIEWER_CreateDeviceByIP_(serialNum, ref device);
            Console.WriteLine(result);

            if (device != IntPtr.Zero && result == 0)
            {
                // 调用自定义的方法来处理设备操作
                OPT_DEVICE_OPEND(device, image, serialNum ,"");
            }
            else
            {
                Console.WriteLine("无法连接到设备。");
            }
        }

        static void OPT_DEVICE_OPEND(IntPtr device, IntPtr image, String IP , string SN)
        {
            int option = 0;
            while (true)
            {
                ClearScreen();
                Console.WriteLine("0) 返回上一级");
                Console.WriteLine("1) 1330_打开设备");
                Console.WriteLine("2) 1400_打开设备");
                Console.WriteLine("3) 设置IP");
                if (GetInputOption(ref option) == false) continue;
                switch (option)
                {
                    case 0:
                        return;
                    case 1:
                        long reta1 = IDDevice_Open(device);
                        if (reta1 != 0){
                            Console.WriteLine("设备被占用! ret:" + reta1);
                            return;
                        }
                        Refresh_ImageParameter(device);
                        HandleDeviceOperations_1330(device, image);
                        break;
                    case 2:
                        long reta2 = IDDevice_Open(device);
                        if (reta2 != 0)
                        {
                            Console.WriteLine("设备被占用! ret:" + reta2);
                            return;
                        }
                        HandleDeviceOperations_1400(device, image);
                        break;
                    case 3:
                        IntPtr deviceList = IDVIEWER_DiscoveryDevices_();
                        long length = IDVIEWER_GetDevicesLength_(deviceList);
                        for (uint i = 0; i < length; i++)
                        {
                            IDVIEWER_SelectIDDeviceInfo_(deviceList, ref info, i);
                            string NIP = Regex.Replace(IP, @"\D", "");
                            string MIP = Regex.Replace(info.cameraIP, @"\D", "");
                            string NSN = Regex.Replace(SN, @"\D", "");
                            string MSN = Regex.Replace(info.cameraSN, @"\D", "");

                            if (NIP == MIP || NSN == MSN)
                            {
                                Console.WriteLine("请设置新的读码器IP");
                                String newIP = Console.ReadLine();
                                string cameraNetMaskString = info.cameraNetMask;
                                string cameraGateWayString = info.cameraGateWay;
                                long setIPRet = IDVIEWER_SetIP_(ref info, newIP, cameraNetMaskString, cameraGateWayString, true);
                                Console.WriteLine("1:" + cameraNetMaskString);
                                Console.WriteLine("2:" + cameraGateWayString);
                                Console.WriteLine("3:" + setIPRet);

                                if (setIPRet == 0)
                                {
                                    Console.WriteLine("设置IP成功，当前IP为：" + newIP);
                                }
                                else
                                {
                                    Console.WriteLine(setIPRet + ",设置IP失败" + newIP);
                                }
                                return;
                            }

                        }

                        return;
                    default:
                        break;
                }
            }
        }

        /******1330版本设备******/
        static void HandleDeviceOperations_1330(IntPtr device , IntPtr image)
        {
            if (device != IntPtr.Zero)
            {
                int option = 0;

                while (true)
                {
                    //ClearScreen();
                    Console.WriteLine("0) 返回上一级");
                    Console.WriteLine("1) 运行");
                    Console.WriteLine("2) 停止");
                    Console.WriteLine("3) 调试");
                    Console.WriteLine("4) 断开设备");
                    Console.WriteLine("5) 自动对焦");
                    Console.WriteLine("6) 获取图像参数");
                    Console.WriteLine("7) 设置图像参数");
                    Console.WriteLine("8) 采集一次");
                    Console.WriteLine("9) 添加ROI");
                    Console.WriteLine("10) 删除、获取ROI");
                    Console.WriteLine("11) 码过滤");
                    Console.WriteLine("12) 输入/输出");
                    Console.WriteLine("13) 通讯配置");
                    Console.WriteLine("14) 获取设备信息");
                    Console.WriteLine("15) 打开MC协议");
                    Console.WriteLine("16) 关闭MC协议");
                    Console.WriteLine("17) 获取MC协议");
                    Console.WriteLine("18) 添加环境变量");
                    Console.WriteLine("19) 删除指定环境变量");
                    Console.WriteLine("20) 获取所有环境变量名");
                    Console.WriteLine("21) 根据变量名获取环境变量");
                    Console.WriteLine("98) 另存、下载方案");
                    Console.WriteLine("99) 保存方案");
                    if (GetInputOption(ref option) == false) continue;

                    switch (option)
                    {
                        case 0:
                            return;

                        case 1:
                            Device_StartRunning(device);
                            break;

                        case 2:
                            bool TriggerBool1 = true;
                            IntPtr TriggerBoolPort1 = IDGeneralParam_Create_Bool(TriggerBool1);
                            IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_TRIGGER_STATUS, TriggerBoolPort1);

                            long retb = IDDevice_Stop(device);
                            long retb1 = IDDevice_IsDebugging(device);
                            Console.WriteLine("调试模式状态ret：" + retb1);
                            Console.WriteLine(retb);
                            break;

                        case 3:
                            bool TriggerBool2 = false;
                            IntPtr TriggerBoolPort2 = IDGeneralParam_Create_Bool(TriggerBool2);
                            IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_TRIGGER_STATUS, TriggerBoolPort2);

                            Device_StartDebugging(device);
                            long retc2 = IDDevice_IsDebugging(device);
                            Console.WriteLine("调试模式状态ret：" + retc2);
                            break;

                        case 4:
                            long retd = IDDevice_Close(device);
                            Console.WriteLine(retd);
                            return;

                        case 5:
                            {
                                int focusingInt = 0;
                                long rete = IDDevice_AutoFocus(device, 0, ref focusingInt);
                                Console.WriteLine(rete);
                                break;
                            }

                        case 6:
                            /******获取增益******/
                            int count = 0;
                            long retf = IDDevice_GetGainCount(device, ref count);
                            Console.WriteLine("ret " + retf);
                            Console.WriteLine("当前增益数组一共有： " + count + "组参数。");
                            double getGain = 0.0;
                            IDDevice_GetGain_1330(device, 0, ref getGain);
                            double searchValue = getGain;
                            // 在 List 中查找该增益值
                            int index = gainList.IndexOf(searchValue);

                            if (index >= 0)
                            {
                                Console.WriteLine("当前增益值为 " + searchValue + " 在第 " + index + "组");
                            }
                            else
                            {
                                Console.WriteLine("未找到增益值 " + index);
                            }

                            IDSolutionImage solutionImage = new IDSolutionImage();
                            long retf1 = IDDevice_GetSolutionImage( device , ref solutionImage);

                            if (retf1 == 0)
                            {
                                for (int i = 0; i < solutionImage.IDSolutionImageParamsLength; i++)
                                {
                                    IDSolutionImageParams curImageParas = new IDSolutionImageParams();
                                    long retf2 = IDDevice_GetSolutionImageParams(device, i, ref curImageParas);

                                    double exposure = curImageParas.exposure;
                                    double gamma = curImageParas.gamma;
                                    int focusLocation = curImageParas.focusLocation;

                                    Console.WriteLine("曝光：" + exposure + ";伽马：" + gamma + ";聚焦位置：" + focusLocation);
                                }
                            }
                            else
                            {
                                Console.WriteLine("ret:" + retf1);
                            }

                            Console.WriteLine("当前增益:" + getGain);

                            //获取光源通道参数
                            IDSolutionImage iDSolutionImage = new IDSolutionImage();
                            long retf3 = IDDevice_GetSolutionImage(device, ref iDSolutionImage);

                            Console.WriteLine("ret：" + retf3);
                            Console.WriteLine("autoExposureEnabled：" + iDSolutionImage.autoExposureEnabled);
                            Console.WriteLine("resultSolutionImage：" + iDSolutionImage.autoGainEnabled);

                            int length = iDSolutionImage.IDSolutionImageParamsLength;
                            Console.WriteLine("length：" + length);
                            for (int i = 0; i < length; i++)
                            {
                                Console.WriteLine("开始遍历");

                                IDSolutionImageParams iDSolutionImageParams = new IDSolutionImageParams();
                                long retf4 = IDDevice_GetSolutionImageParams(device, i, ref iDSolutionImageParams);
                                Console.WriteLine("ret：" + retf4);

                                int light = iDSolutionImageParams.illuminantsCount;
                                Console.WriteLine("light:" + light);
                                for (int j = 0; j < light; j++)
                                {
                                    IDSolutionImageIlluminant iDSolutionImageIlluminant = new IDSolutionImageIlluminant();
                                    IDDevice_GetSolutionImageIlluminant(device, i, j, ref iDSolutionImageIlluminant);

                                    Console.WriteLine("通道：" + iDSolutionImageIlluminant.channel);
                                    Console.WriteLine("开关：" + iDSolutionImageIlluminant.enable);
                                    Console.WriteLine("亮度值：" + iDSolutionImageIlluminant.brightness);
                                }
                            }

                            break;

                        case 7:
                            double searchValue1 = 2;
                            // 在 List 中查找该增益值
                            int index1 = gainList.IndexOf(searchValue1);

                            if (index1 >= 0)
                            {
                                long retg1 = IDDevice_SetGain(device, 0, index1);  
                                Console.WriteLine("增益ret:" + retg1);
                                Console.WriteLine("找到增益值 " + searchValue1 + " 在下标 " + index1 + "已成功设置增益");
                            }
                            else
                            {
                                Console.WriteLine("未找到增益值 " + searchValue1);
                            }

                            long retg2 = IDDevice_SetExposure(device, 0, 740);             //设置曝光
                            long retg3 = IDDevice_SetGamma(device, 0, 0.8);                //设置伽马
                            long retg4 = IDDevice_SetFocusLocation(device, 0, 78);         //设置焦距-
                            Console.WriteLine("设置曝光，ret:" + retg2);
                            Console.WriteLine("设置伽马，ret:" + retg3);
                            Console.WriteLine("设置焦距，ret:" + retg4);

                            long retg5 = IDDevice_SetIlluminate(device, 0, 0, 200);
                            long retg6 = IDDevice_SetIlluminate(device, 0, 1, 100);
                            long retg7 = IDDevice_SetIlluminate(device, 0, 2, 190);
                            long retg8 = IDDevice_SetIlluminate(device, 0, 3, 160);

                            long retg9 = IDDevice_SetIlluminateEnable(device, 0, 0, false);
                            long retg10 = IDDevice_SetIlluminateEnable(device, 0, 1, true);
                            long retg11 = IDDevice_SetIlluminateEnable(device, 0, 2, false);
                            long retg12 = IDDevice_SetIlluminateEnable(device, 0, 3, true);

                            Console.WriteLine("通道亮度，ret:" + retg5 + retg6 + retg7 + retg8);
                            Console.WriteLine("通道亮度开关，ret:" + retg9 + retg10 + retg11 + retg12);
                            break;
                        
                        case 8:
                            //采集一次
                            Stopwatch stopwatch = Stopwatch.StartNew();
                            long reth1 = IDDevice_CaptureImage(device, image);
                            stopwatch.Stop();
                            TimeSpan elapsed = stopwatch.Elapsed;
                            Console.WriteLine($"IDDevice_CaptureImage 耗时: {elapsed.TotalMilliseconds} 毫秒");
                            long reth2 = IDImage_SaveImage(image, filepath, 6);
                            Console.WriteLine(reth1);
                            Console.WriteLine(reth2);
                            break;

                        case 9:
                            //添加ROI
                            IDROIInfo curRoi = new IDROIInfo();

                            curRoi.codeNum = 4;
                            curRoi.timeout = 1000;
                            curRoi.codeType = IDCodeType.IDODETYPEODE128;
                            curRoi.topLeftPoint.x = 0;
                            curRoi.topLeftPoint.y = 0;
                            curRoi.bottomRightPoint.x = 1920;
                            curRoi.bottomRightPoint.y = 1200;

                            long reth = IDDevice_AddROI(device, curRoi);
                            Console.WriteLine(reth);
                            break;

                        case 10:
                            //删除ROI
                            Console.WriteLine("删除ROI，请选择操作:");
                            Console.WriteLine("1、删除 ROI");
                            Console.WriteLine("2、退出");
                            Console.WriteLine("请输入操作编号:");

                            string userInput = Console.ReadLine();

                            if (userInput == "1")
                            {
                                Console.WriteLine("请输入需要删除的ROI编号:");
                                int roibumBer = int.Parse(Console.ReadLine());
                                long retj1 = IDDevice_DeleteROI(device, roibumBer);
                                Console.WriteLine("ret:" + retj1 + "ROI 删除成功！删除编号：" + roibumBer);
                            }
                            else
                            {
                                Console.WriteLine("退出");
                            }


                            //修改ROI码数目
                            Console.WriteLine("=========================================");
                            Console.WriteLine("修改ROI码数目，请选择操作:");
                            Console.WriteLine("1、修改码数目");
                            Console.WriteLine("2、退出");
                            Console.WriteLine("请输入操作编号:");

                            string userInput1 = Console.ReadLine();
                            if (userInput1 == "1")
                            {
                                Console.WriteLine("请输入需要修改的ROI编号:");
                                int roibumBer1 = int.Parse(Console.ReadLine());
                                Console.WriteLine("请输入需要修改码数目:");
                                int roibumBer2 = int.Parse(Console.ReadLine());
                                long retj2 = IDDevice_SetROICodeNum(device, roibumBer1, roibumBer2);
                                Console.WriteLine("ret:" + retj2 + "ROI 码数目修改成成功！修改码数目为：" + roibumBer2);
                            }
                            else
                            {
                                Console.WriteLine("退出");
                            }

                            //获取ROI
                            IDDeviceROI iDDeviceROI = new IDDeviceROI();
                            IDROIInfo roiInfo = iDDeviceROI.CreateIDROIInfo();

                            // 获取ROI个数
                            long reti = IDDevice_getROIInfoLength(device);
                            Console.WriteLine("ROI个数: " + reti);


                            for (int i = 0; i < reti; i++) 
                            {
                                roiInfo = IDDevice_getROIInfo(device, i);
                                Console.WriteLine("ROI Index:" + roiInfo.roiIndex + ";Code Number:" + roiInfo.codeNum + ";Timeout:" + roiInfo.timeout + ";topLeftPoint:"
                                    + roiInfo.topLeftPoint.x + "," + roiInfo.topLeftPoint.y + ";codeType:" + roiInfo.codeType + ";codeNum:" + roiInfo.codeNum + ";timeout:" + roiInfo.timeout);
                            }
                            
                            break;

                        case 11:
                            /******码过滤******/
                            //设置预防重读
                            uint setPreventiveRereadingInt = 100;
                            IntPtr setPreventiveRereadingIntParam = IDGeneralParam_Create_UnsignedInt(setPreventiveRereadingInt);
                            long retk1 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_FILTER_PREVENT_DUPLICATE , setPreventiveRereadingIntParam);
                            Console.WriteLine("设置重读的时间为: " + setPreventiveRereadingInt + "；ret: " + retk1);

                            bool setPreventiveRereadingBool = true;
                            IntPtr setPreventiveRereadingBoolParam = IDGeneralParam_Create_Bool(setPreventiveRereadingBool);
                            long retk2 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_FILTER_PREVENT_DUPLICATE_ENABLE, setPreventiveRereadingBoolParam);
                            Console.WriteLine("设置重读使能: " + setPreventiveRereadingBool + "；ret: " + retk2);

                            //获取预防重读
                            IntPtr getPreventiveRereadingInt = IDGeneralParam_Create();
                            long retk3 = IDDevice_GetParamValue(device, IDGeneralParamsName.ID_PARAM_FILTER_PREVENT_DUPLICATE, getPreventiveRereadingInt);
                            uint getPreventiveRereadingIntParam = IDGeneralParam_ToUInt(getPreventiveRereadingInt);
                            Console.WriteLine("获取重读的时间为: " + getPreventiveRereadingIntParam + "；ret: " + retk3);

                            IntPtr getPreventiveRereadingBool = IDGeneralParam_Create();
                            long retk4 = IDDevice_GetParamValue(device, IDGeneralParamsName.ID_PARAM_FILTER_PREVENT_DUPLICATE_ENABLE, getPreventiveRereadingBool);
                            bool getPreventiveRereadingBoolParam = IDVariable_ToBool(getPreventiveRereadingBool);
                            Console.WriteLine("获取重读使能: " + getPreventiveRereadingBoolParam + "；ret: " + retk4);

                            // 设置历史过滤次数
                            uint setHistoryTimesInt = 50;
                            IntPtr setHistoryTimesIntParam = IDGeneralParam_Create_UnsignedInt(setHistoryTimesInt);
                            long retk5 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_FILTER_HISTORY_TIMES, setHistoryTimesIntParam);
                            Console.WriteLine("设置历史过滤次数为: " + setHistoryTimesInt + "；ret: " + retk5);

                            bool setHistoryTimesBool = true;
                            IntPtr setHistoryTimesBoolParam = IDGeneralParam_Create_Bool(setHistoryTimesBool);
                            long retk6 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_FILTER_HISTORY_TIMES_ENABLE, setHistoryTimesBoolParam);
                            Console.WriteLine("设置历史过滤使能: " + setHistoryTimesBool + "；ret: " + retk6);

                            // 获取历史过滤次数
                            IntPtr getHistoryTimesInt = IDGeneralParam_Create();
                            long retk7 = IDDevice_GetParamValue(device, IDGeneralParamsName.ID_PARAM_FILTER_HISTORY_TIMES, getHistoryTimesInt);
                            uint getHistoryTimesIntParam = IDGeneralParam_ToUInt(getHistoryTimesInt);
                            Console.WriteLine("获取历史过滤次数为: " + getHistoryTimesIntParam + "；ret: " + retk7);

                            IntPtr getHistoryTimesBool = IDGeneralParam_Create();
                            long retk8 = IDDevice_GetParamValue(device, IDGeneralParamsName.ID_PARAM_FILTER_HISTORY_TIMES_ENABLE, getHistoryTimesBool);
                            bool getHistoryTimesBoolParam = IDVariable_ToBool(getHistoryTimesBool);
                            Console.WriteLine("获取历史过滤使能为: " + getHistoryTimesBoolParam + "；ret: " + retk8);

                            // 设置阈值过滤
                            uint setThresholdInt = 200;
                            IntPtr setThresholdIntParam = IDGeneralParam_Create_UnsignedInt(setThresholdInt);
                            long retk9 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_FILTER_READ_THRESHOLD, setThresholdIntParam);
                            Console.WriteLine("设置阈值过滤为: " + setThresholdInt + "；ret: " + retk9);

                            bool setThresholdBool = true;
                            IntPtr setThresholdBoolParam = IDGeneralParam_Create_Bool(setThresholdBool);
                            long retk10 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_FILTER_READ_THRESHOLD_ENABLE, setThresholdBoolParam);
                            Console.WriteLine("设置阈值过滤使能: " + setThresholdBool + "；ret: " + retk10);

                            // 获取阈值过滤
                            IntPtr getThresholdInt = IDGeneralParam_Create();
                            long retk11 = IDDevice_GetParamValue(device, IDGeneralParamsName.ID_PARAM_FILTER_READ_THRESHOLD, getThresholdInt);
                            uint getThresholdIntParam = IDGeneralParam_ToUInt(getThresholdInt);
                            Console.WriteLine("获取阈值过滤为: " + getThresholdIntParam + "；ret: " + retk11);

                            IntPtr getThresholdBool = IDGeneralParam_Create();
                            long retk12 = IDDevice_GetParamValue(device, IDGeneralParamsName.ID_PARAM_FILTER_READ_THRESHOLD_ENABLE, getThresholdBool);
                            bool getThresholdBoolParam = IDVariable_ToBool(getThresholdBool);
                            Console.WriteLine("获取阈值过滤使能为: " + getThresholdBoolParam + "；ret: " + retk12);


                            // 去除重复使能
                            bool setRemoveDuplicateBool = true;
                            IntPtr setRemoveDuplicateBoolParam = IDGeneralParam_Create_Bool(setRemoveDuplicateBool);
                            long retk13 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_FILTER_REMOVE_DUPLICATE_ENABLE, setRemoveDuplicateBoolParam);
                            Console.WriteLine("设置去除重复使能: " + setRemoveDuplicateBool + "；ret: " + retk13);

                            IntPtr getRemoveDuplicateBool = IDGeneralParam_Create();
                            long retk14 = IDDevice_GetParamValue(device, IDGeneralParamsName.ID_PARAM_FILTER_REMOVE_DUPLICATE_ENABLE, getRemoveDuplicateBool);
                            bool getRemoveDuplicateBoolParam = IDVariable_ToBool(getRemoveDuplicateBool);
                            Console.WriteLine("获取去除重复使能为: " + getRemoveDuplicateBoolParam + "；ret: " + retk14);

                            // 逐帧过滤使能
                            bool setFrameDuplicateBool = true;
                            IntPtr setFrameDuplicateBoolParam = IDGeneralParam_Create_Bool(setFrameDuplicateBool);
                            long retk15 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_FILTER_FRAME_DUPLICATE_ENABLE, setFrameDuplicateBoolParam);
                            Console.WriteLine("设置逐帧过滤使能: " + setFrameDuplicateBool + "；ret: " + retk15);

                            IntPtr getFrameDuplicateBool = IDGeneralParam_Create();
                            long retk16 = IDDevice_GetParamValue(device, IDGeneralParamsName.ID_PARAM_FILTER_FRAME_DUPLICATE_ENABLE, getFrameDuplicateBool);
                            bool getFrameDuplicateBoolParam = IDVariable_ToBool(getFrameDuplicateBool);
                            Console.WriteLine("获取逐帧过滤使能为: " + getFrameDuplicateBoolParam + "；ret: " + retk16);

                            // 设置角度初始值、偏移值、使能
                            uint setAngleInitInt = 30;
                            IntPtr setAngleInitIntParam = IDGeneralParam_Create_UnsignedInt(setAngleInitInt);
                            long retk17 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_FILTER_ANGLE_INIT, setAngleInitIntParam);
                            Console.WriteLine("设置角度初始值为: " + setAngleInitInt + "；ret: " + retk17);

                            uint setAngleOffsetInt = 10;
                            IntPtr setAngleOffsetIntParam = IDGeneralParam_Create_UnsignedInt(setAngleOffsetInt);
                            long retk18 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_FILTER_ANGLE_OFFSET, setAngleOffsetIntParam);
                            Console.WriteLine("设置角度偏移值为: " + setAngleOffsetInt + "；ret: " + retk18);

                            bool setAngleEnableBool = true;
                            IntPtr setAngleEnableBoolParam = IDGeneralParam_Create_Bool(setAngleEnableBool);
                            long retk19 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_FILTER_ANGLE_ENABLE, setAngleEnableBoolParam);
                            Console.WriteLine("设置角度使能: " + setAngleEnableBool + "；ret: " + retk19);

                            // 获取角度初始值、偏移值、使能
                            IntPtr getAngleInitInt = IDGeneralParam_Create();
                            long retk20 = IDDevice_GetParamValue(device, IDGeneralParamsName.ID_PARAM_FILTER_ANGLE_INIT, getAngleInitInt);
                            uint getAngleInitIntParam = IDGeneralParam_ToUInt(getAngleInitInt);
                            Console.WriteLine("获取角度初始值为: " + getAngleInitIntParam + "；ret: " + retk20);

                            IntPtr getAngleOffsetInt = IDGeneralParam_Create();
                            long retk21 = IDDevice_GetParamValue(device, IDGeneralParamsName.ID_PARAM_FILTER_ANGLE_OFFSET, getAngleOffsetInt);
                            uint getAngleOffsetIntParam = IDGeneralParam_ToUInt(getAngleOffsetInt);
                            Console.WriteLine("获取角度偏移值为: " + getAngleOffsetIntParam + "；ret: " + retk21);

                            IntPtr getAngleEnableBool = IDGeneralParam_Create();
                            long retk22 = IDDevice_GetParamValue(device, IDGeneralParamsName.ID_PARAM_FILTER_ANGLE_ENABLE, getAngleEnableBool);
                            bool getAngleEnableBoolParam = IDVariable_ToBool(getAngleEnableBool);
                            Console.WriteLine("获取角度使能为: " + getAngleEnableBoolParam + "；ret: " + retk22);

                            //码过滤规则设置
                            IDFilterRulesCreate iDFilterRulesCreate = new IDFilterRulesCreate();
                            IDFilterRules iDFilterRules = iDFilterRulesCreate.createIDFilterRules();
                            iDFilterRules.minlength = 123;
                            iDFilterRules.maxlength = 346;
                            iDFilterRules.minvalue = 11;
                            iDFilterRules.maxvalue = 999;

                            iDFilterRules.caseSensitive = true;
                            iDFilterRules.onlyDigital = true;
                            iDFilterRules.onlyAlpha = true;

                            iDFilterRules.startstring = "123";
                            iDFilterRules.endstring = "456";
                            iDFilterRules.constring = "88";
                            iDFilterRules.NotConstring = "3";
                            iDFilterRules.wildcardstring = "11123";

                            long retk23 = IDDevice_SetFilterRules(device, iDFilterRules);
                            Console.WriteLine("设置过滤规则ret:" + retk23);

                            IDFilterInfo filterInfo = new IDFilterInfo();
                            IDFilterRules filterRules = new IDFilterRules();
                            IDDataConfig dataConfig = new IDDataConfig();

                            long retk99 = IDDevice_GetDataconfigAllParams(device, ref filterInfo, ref filterRules, ref dataConfig);
                            bool preventDuplicatEnable = filterInfo.preventDuplicatEnable;
                            bool removeDuplicateEnable = filterInfo.removeDuplicateEnable;
                            bool historyTimesEnable = filterInfo.historyTimesEnable;
                            uint preventDuplicate = filterInfo.preventDuplicate;
                            uint historyTimes = filterInfo.historyTimes;
                            uint readCountThreshold = filterInfo.readCountThreshold;

                            Console.WriteLine("预防重复读取使能:" + preventDuplicatEnable + " ;去除重复使能: " + removeDuplicateEnable + ";历史过滤使能：" + historyTimesEnable
                                + ";预防重复读取时间：" + preventDuplicate + ";历史过滤帧数：" + historyTimes + ";读取次数阈次数：" + readCountThreshold);

                            int minlength = filterRules.minlength;
                            int maxlength = filterRules.maxlength;
                            string constring = filterRules.constring;
                            string wildcardstring = filterRules.wildcardstring;
                            Console.WriteLine("ret:" + retk99 + " 最小条码长度: " + minlength + ";最大条码长度：" + maxlength
                                + ";包含指定字符串：" + constring + ";使用通配符：" + wildcardstring);

                            //码过滤规则设置
                            //long retk24 = IDDevice_RemoveFilterRules(device);
                            //Console.WriteLine("删除过滤规则，ret:" + retk24);

                            /******数据编辑******/
                            //设置无读补齐
                            string setUnreadString = "NG_6";
                            IntPtr setUnreadStringParam = IDGeneralParam_Create_Char(setUnreadString);
                            long retk24 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_DATACONFIG_NOREAD, setUnreadStringParam);
                            Console.WriteLine("设置无读补齐内容:" + setUnreadString + " ;ret: " + retk24);

                            bool setUnreadBool = true;
                            IntPtr setUnreadBoolParam = IDGeneralParam_Create_Bool(setUnreadBool);
                            long retk25 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_DATACONFIG_NOREAD_ENABLE, setUnreadBoolParam);
                            Console.WriteLine("设置无读补齐使能:" + setUnreadBool + " ;ret: " + retk25);

                            //获取无读补齐
                            IntPtr getUnreadString = IDGeneralParam_Create();
                            long retk26 = IDDevice_GetParamValue(device, IDGeneralParamsName.ID_PARAM_DATACONFIG_NOREAD, getUnreadString);
                            IntPtr charPtr = IDGeneralParam_ToCharItr(getUnreadString);
                            string getUnreadStringParam = Marshal.PtrToStringAnsi(charPtr);
                            Console.WriteLine($"获取无读补齐内容:{getUnreadStringParam} ;ret: {retk25} ");
                            IDGeneralParam_FreeCharItr(charPtr);

                            IntPtr getUnreadBool = IDGeneralParam_Create();
                            long retk27 = IDDevice_GetParamValue(device, IDGeneralParamsName.ID_PARAM_FILTER_FRAME_DUPLICATE_ENABLE, getUnreadBool);
                            bool getUnreadBoolParam = IDVariable_ToBool(getUnreadBool);
                            Console.WriteLine("获取逐帧过滤使能: " + getUnreadBoolParam + "；ret: " + retk27);

                            //设置输出条件
                            string setConditionString = "Condition_1";
                            IntPtr setConditionStringParam = IDGeneralParam_Create_Char(setConditionString);
                            long retk28 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_DATACONFIG_CONDITION, setConditionStringParam);
                            Console.WriteLine("设置输出条件:" + setConditionString + " ;ret: " + retk28);

                            bool setConditionEnableBool = true;
                            IntPtr setConditionEnableBoolParam = IDGeneralParam_Create_Bool(setConditionEnableBool);
                            long retk29 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_DATACONFIG_CONDITION_ENABLE, setConditionEnableBoolParam);
                            Console.WriteLine("设置输出条件使能:" + setConditionEnableBool + " ;ret: " + retk29);

                            //获取输出条件
                            IntPtr getConditionString = IDGeneralParam_Create();
                            long retk30 = IDDevice_GetParamValue(device, IDGeneralParamsName.ID_PARAM_DATACONFIG_CONDITION, getConditionString);
                            IntPtr charPtrCondition = IDGeneralParam_ToCharItr(getConditionString);
                            string getConditionStringParam = Marshal.PtrToStringAnsi(charPtrCondition);
                            Console.WriteLine($"获取输出条件:{getConditionStringParam} ;ret: {retk30}");
                            IDGeneralParam_FreeCharItr(charPtrCondition);

                            IntPtr getConditionEnableBool = IDGeneralParam_Create();
                            long retk31 = IDDevice_GetParamValue(device, IDGeneralParamsName.ID_PARAM_DATACONFIG_CONDITION_ENABLE, getConditionEnableBool);
                            bool getConditionEnableBoolParam = IDVariable_ToBool(getConditionEnableBool);
                            Console.WriteLine("获取输出条件使能: " + getConditionEnableBoolParam + "；ret: " + retk31);

                            //数据处理格式化内容
                            string setFormatInfoString = "Format_1";
                            IntPtr setFormatInfoStringParam = IDGeneralParam_Create_Char(setFormatInfoString);
                            long retk32 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_DATACONFIG_FORMAT_INFO, setFormatInfoStringParam);
                            Console.WriteLine("设置数据处理格式化内容:" + setFormatInfoString + " ;ret: " + retk32);

                            IntPtr getFormatInfoString = IDGeneralParam_Create();
                            long retk33 = IDDevice_GetParamValue(device, IDGeneralParamsName.ID_PARAM_DATACONFIG_FORMAT_INFO, getFormatInfoString);
                            IntPtr charPtrFormatInfo = IDGeneralParam_ToCharItr(getFormatInfoString);
                            string getFormatInfoStringParam = Marshal.PtrToStringAnsi(charPtrFormatInfo);
                            Console.WriteLine($"获取数据处理格式化内容:{getFormatInfoStringParam} ;ret: {retk33}");
                            IDGeneralParam_FreeCharItr(charPtrFormatInfo);

                            //起始插入内容
                            string setHeadInfoString = "Header_1";
                            IntPtr setHeadInfoStringParam = IDGeneralParam_Create_Char(setHeadInfoString);
                            long retk34 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_DATACONFIG_HEAD_INFO, setHeadInfoStringParam);
                            Console.WriteLine("设置起始插入内容:" + setHeadInfoString + " ;ret: " + retk34);

                            IntPtr getHeadInfoString = IDGeneralParam_Create();
                            long retk35 = IDDevice_GetParamValue(device, IDGeneralParamsName.ID_PARAM_DATACONFIG_HEAD_INFO, getHeadInfoString);
                            IntPtr charPtrHeadInfo = IDGeneralParam_ToCharItr(getHeadInfoString);
                            string getHeadInfoStringParam = Marshal.PtrToStringAnsi(charPtrHeadInfo);
                            Console.WriteLine($"获取起始插入内容:{getHeadInfoStringParam} ;ret: {retk35}");
                            IDGeneralParam_FreeCharItr(charPtrHeadInfo);

                            //结尾插入内容
                            string setTailInfoString = "Tail_1";
                            IntPtr setTailInfoStringParam = IDGeneralParam_Create_Char(setTailInfoString);
                            long retk36 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_DATACONFIG_TAIL_INFO, setTailInfoStringParam);
                            Console.WriteLine("设置结尾插入内容:" + setTailInfoString + " ;ret: " + retk36);

                            IntPtr getTailInfoString = IDGeneralParam_Create();
                            long retk37 = IDDevice_GetParamValue(device, IDGeneralParamsName.ID_PARAM_DATACONFIG_TAIL_INFO, getTailInfoString);
                            IntPtr charPtrTailInfo = IDGeneralParam_ToCharItr(getTailInfoString);
                            string getTailInfoStringParam = Marshal.PtrToStringAnsi(charPtrTailInfo);
                            Console.WriteLine($"获取结尾插入内容:{getTailInfoStringParam} ;ret: {retk37}");
                            IDGeneralParam_FreeCharItr(charPtrTailInfo);

                            //结束回车符使能
                            bool setEnterEnableBool = true;
                            IntPtr setEnterEnableBoolParam = IDGeneralParam_Create_Bool(setEnterEnableBool);
                            long retk38 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_DATACONFIG_ENTER_ENABLE, setEnterEnableBoolParam);
                            Console.WriteLine("设置结束回车符使能:" + setEnterEnableBool + " ;ret: " + retk38);

                            IntPtr getEnterEnableBool = IDGeneralParam_Create();
                            long retk39 = IDDevice_GetParamValue(device, IDGeneralParamsName.ID_PARAM_DATACONFIG_ENTER_ENABLE, getEnterEnableBool);
                            bool getEnterEnableBoolParam = IDVariable_ToBool(getEnterEnableBool);
                            Console.WriteLine("获取结束回车符使能: " + getEnterEnableBoolParam + "；ret: " + retk39);

                            //设置换行符使能
                            bool setLineFeedEnableBool = true;
                            IntPtr setLineFeedEnableBoolParam = IDGeneralParam_Create_Bool(setLineFeedEnableBool);
                            long retk40 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_DATACONFIG_LINEFEED_ENABLE, setLineFeedEnableBoolParam);
                            Console.WriteLine("设置结束换行符使能:" + setLineFeedEnableBool + " ;ret: " + retk40);

                            IntPtr getLineFeedEnableBool = IDGeneralParam_Create();
                            long retk41 = IDDevice_GetParamValue(device, IDGeneralParamsName.ID_PARAM_DATACONFIG_LINEFEED_ENABLE, getLineFeedEnableBool);
                            bool getLineFeedEnableBoolParam = IDVariable_ToBool(getLineFeedEnableBool);
                            Console.WriteLine("获取结束换行符使能: " + getLineFeedEnableBoolParam + "；ret: " + retk41);

                            //输出条件不满足时输出
                            string setFalseInfoString = "False_Condition";
                            IntPtr setFalseInfoStringParam = IDGeneralParam_Create_Char(setFalseInfoString);
                            long retk42 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_DATACONFIG_FALSE_INFO, setFalseInfoStringParam);
                            Console.WriteLine("设置输出条件不满足时输出:" + setFalseInfoString + " ;ret: " + retk42);

                            IntPtr getFalseInfoString = IDGeneralParam_Create();
                            long retk43 = IDDevice_GetParamValue(device, IDGeneralParamsName.ID_PARAM_DATACONFIG_FALSE_INFO, getFalseInfoString);
                            IntPtr charPtrFalseInfo = IDGeneralParam_ToCharItr(getFalseInfoString);
                            string getFalseInfoStringParam = Marshal.PtrToStringAnsi(charPtrFalseInfo);
                            Console.WriteLine($"获取输出条件不满足时输出:{getFalseInfoStringParam} ;ret: {retk43}");
                            IDGeneralParam_FreeCharItr(charPtrFalseInfo);

                            //发送空结果使能
                            bool setEmptySendEnableBool = true;
                            IntPtr setEmptySendEnableBoolParam = IDGeneralParam_Create_Bool(setEmptySendEnableBool);
                            long retk46 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_DATACONFIG_EMPTY_SEND_ENABLE, setEmptySendEnableBoolParam);
                            Console.WriteLine("设置发送空结果使能:" + setEmptySendEnableBool + " ;ret: " + retk46);

                            IntPtr getEmptySendEnableBool = IDGeneralParam_Create();
                            long retk47 = IDDevice_GetParamValue(device, IDGeneralParamsName.ID_PARAM_DATACONFIG_EMPTY_SEND_ENABLE, getEmptySendEnableBool);
                            bool getEmptySendEnableBoolParam = IDVariable_ToBool(getEmptySendEnableBool);
                            Console.WriteLine("获取发送空结果使能: " + getEmptySendEnableBoolParam + "；ret: " + retk47);

                            //立即输出使能
                            bool setInstantOutputEnableBool = true;
                            IntPtr setInstantOutputEnableBoolParam = IDGeneralParam_Create_Bool(setInstantOutputEnableBool);
                            long retk48 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_DATACONFIG_INSTANT_OUTPUT_ENABLE, setInstantOutputEnableBoolParam);
                            Console.WriteLine("设置立即输出使能:" + setInstantOutputEnableBool + " ;ret: " + retk48);

                            IntPtr getInstantOutputEnableBool = IDGeneralParam_Create();
                            long retk49 = IDDevice_GetParamValue(device, IDGeneralParamsName.ID_PARAM_DATACONFIG_INSTANT_OUTPUT_ENABLE, getInstantOutputEnableBool);
                            bool getInstantOutputEnableBoolParam = IDVariable_ToBool(getInstantOutputEnableBool);
                            Console.WriteLine("获取立即输出使能: " + getInstantOutputEnableBoolParam + "；ret: " + retk49);
                            break;

                        case 12:
                            /******输入/输出******/
                            IDTriggerParamsCreate iDTriggerParamsCreate = new IDTriggerParamsCreate();
                            IDTriggerParams triggerParams = iDTriggerParamsCreate.createIDTriggerParams();
                            IDHardwareTriggerCreate iDHardwareTriggerCreate = new IDHardwareTriggerCreate();
                            IDHardwareTrigger hardwareTrigger = iDHardwareTriggerCreate.createIDHardwareTrigger();
                            IDTcpServerTriggerCreate iDTcpServerTriggerCreate = new IDTcpServerTriggerCreate();
                            IDTcpServerTrigger tcpserverTrigger = iDTcpServerTriggerCreate.createIDTcpServerTrigger();
                            IDTcpClientTriggerCreate iDTcpClientTriggerCreate = new IDTcpClientTriggerCreate();
                            IDTcpClientTrigger tcpclientTriggers = iDTcpClientTriggerCreate.createIDTcpClientTrigger();
                            IDSerialPortTriggerCreate iDSerialPortTriggerCreate = new IDSerialPortTriggerCreate();
                            IDSerialPortTrigger serialPortTrigger = iDSerialPortTriggerCreate.createIDSerialPortTrigger();
                            IDUDPTriggerCreate iDUDPTriggerCreate = new IDUDPTriggerCreate();
                            IDUDPTrigger udpTrigger = iDUDPTriggerCreate.createIDUDPTrigger();
                            
                            long retm = IDDevice_GetTriggerAllParams(device, ref triggerParams, ref hardwareTrigger, ref tcpserverTrigger, ref tcpclientTriggers
                                , ref serialPortTrigger, ref udpTrigger);
                            Console.WriteLine("ret: " + retm);
                            if (triggerParams.triggerStatus)
                            {
                                Console.WriteLine("触发模式开启");

                                Console.WriteLine(triggerParams.triggerModel);
                                switch (triggerParams.triggerModel)
                                {

                                    case IDTriggerModel.ID_TRIGGER_HOLD_MODEL_SINGLE_FRAME:
                                        Console.WriteLine("当前模式: 单帧触发");
                                        break;
                                    case IDTriggerModel.ID_TRIGGER_HOLD_MODEL_MULTI_FRAME:
                                        Console.WriteLine($"当前模式: 多帧触发 (采集帧数: {triggerParams.triggerFrames})");
                                        break;
                                    case IDTriggerModel.ID_TRIGGER_HOLD_MODEL_HOLD:
                                        Console.WriteLine("当前模式: 触发保持");
                                        break;
                                    case IDTriggerModel.ID_TRIGGER_HOLD_MODEL_READ_SUCCESS:
                                        Console.WriteLine($"当前模式: 读取成功输出 (目标条码数: {triggerParams.triggerCodeNum})");
                                        if (triggerParams.statisticByCodeNum)
                                        {
                                            Console.WriteLine("已启用码数目统计");
                                        }
                                        break;
                                    default:
                                        Console.WriteLine("未知触发模式");
                                        break;

                                }
                            }
                            else
                            {
                                Console.WriteLine("触发模式关闭");
                            }

                            bool TriggerBool = true;
                            IntPtr TriggerBoolPort = IDGeneralParam_Create_Bool(TriggerBool);
                            long retm60 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_TRIGGER_STATUS, TriggerBoolPort);
                            Console.WriteLine("设置触发使能: " + TriggerBool + " ret：" + retm60);

                            uint TriggerDelayInt = 102;
                            IntPtr TriggerDelayIntPort = IDGeneralParam_Create_UnsignedInt(TriggerDelayInt);
                            long retm1 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_TRIGGER_DELAY, TriggerDelayIntPort);
                            Console.WriteLine("设置触发延时: " + TriggerDelayInt + " ret：" + retm1);

                            IDTriggerSource m_iDTriggerSource; //触发源
                            uint TriggerSourceInt = 13;
                            IntPtr TriggerSourceIntPort = IDGeneralParam_Create_UnsignedInt(TriggerSourceInt);
                            long retm2 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_TRIGGER_SOURCE, TriggerSourceIntPort);
                            Console.WriteLine("设置触发源: " + TriggerSourceInt + " ret：" + retm2);

                            uint TriggerEscapeTimeInt = 101;
                            IntPtr TriggerEscapeTimeIntPort = IDGeneralParam_Create_UnsignedInt(TriggerEscapeTimeInt);
                            long retm58 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_HARDWARE_TRIGGER_DEBOUNCETIME, TriggerEscapeTimeIntPort);
                            Console.WriteLine("设置消抖时间: " + TriggerSourceInt + " ret：" + retm58);

                            uint TriggerPolarityInt = 2;      //上升沿
                            IntPtr TriggerPolarityIntPort = IDGeneralParam_Create_UnsignedInt(TriggerPolarityInt);
                            long retm59 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_HARDWARE_TRIGGER_POLARITY, TriggerPolarityIntPort);
                            Console.WriteLine("设置触发极性: " + TriggerSourceInt + " ret：" + retm59);

                            uint tcpServerPort = 1066;
                            IntPtr UinttcpServerPort = IDGeneralParam_Create_UnsignedInt(tcpServerPort);
                            long retm3 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_TCPSEVER_TRIGGER_PORT, UinttcpServerPort);
                            Console.WriteLine("设置TCP服务器端口为: " + " " + tcpServerPort + " ret：" + retm3);

                            string TcpStartTriggerString = "starty";
                            IntPtr TcpStartTriggerStringParam = IDGeneralParam_Create_Char(TcpStartTriggerString);
                            long retm4 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_TCPSEVER_TRIGGER_START_CMD, TcpStartTriggerStringParam);
                            Console.WriteLine("开始触发指令：" + TcpStartTriggerString + " ;ret: " + retm4);

                            string TcpStopTriggerString = "stopu";
                            IntPtr TcpStopTriggerStringParam = IDGeneralParam_Create_Char(TcpStopTriggerString);
                            long retm5 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_TCPSEVER_TRIGGER_STOP_CMD, TcpStopTriggerStringParam);
                            Console.WriteLine("停止触发指令：" + TcpStopTriggerString + " ;ret: " + retm5);

                            IntPtr CreatetcpServerPort = IDGeneralParam_Create();
                            long retm6 = IDDevice_GetParamValue(device, IDGeneralParamsName.ID_PARAM_TCPSEVER_TRIGGER_PORT, CreatetcpServerPort);
                            uint port = IDGeneralParam_ToUInt(CreatetcpServerPort);
                            Console.WriteLine("获取TCP服务器端口为: " + port + " " + "ret：" + retm6);


                            /******设置IO引脚******/
                            //获取
                            uint pinInt = 2;
                            long retm9 = getIOConfigOutputParamsInfo(device, pinInt, ref iDDOParams);
                            Console.WriteLine("获取ret :" + retm9);
                            Console.WriteLine("DO引脚 :" + iDDOParams.pin);
                            Console.WriteLine("DO状态 :" + iDDOParams.status);
                            Console.WriteLine("DO电平 :" + iDDOParams.doModel);
                            Console.WriteLine("持续时间 :" + iDDOParams.durationTime + "ms");
                            Console.WriteLine("DO状态 :" + iDDOParams.status);
                            Console.WriteLine("DO事件源 :" + iDDOParams.doSource);
                            Console.WriteLine("DO条件 :" + iDDOParams.condition);

                            //设置
                            Console.WriteLine("----------------------");
                            iDDOParams.pin = pinInt;
                            iDDOParams.status = 1;
                            iDDOParams.doModel = 1;
                            iDDOParams.durationTime = 197;
                            iDDOParams.doSource = IDDoEventSource.EVENT_SOURCE_READ_SUCCESS_C;

                            long retm7 = IDDevice_SetDOParam(device, pinInt, iDDOParams);
                            Console.WriteLine("设置IO引脚，ret :" + retm7);

                            long rel8 = IDDevice_DownLoadCurrentSolution(device);       //保存方案

                            //校验结果
                            long retm10 = getIOConfigOutputParamsInfo(device, pinInt, ref iDDOParams);
                            Console.WriteLine("ret :" + retm10);
                            Console.WriteLine("DO引脚 :" + iDDOParams.pin);
                            Console.WriteLine("DO状态 :" + iDDOParams.status);
                            Console.WriteLine("DO电平 :" + iDDOParams.doModel);
                            Console.WriteLine("持续时间 :" + iDDOParams.durationTime + "ms");
                            Console.WriteLine("DO状态 :" + iDDOParams.status);
                            Console.WriteLine("DO事件源 :" + iDDOParams.doSource);
                            Console.WriteLine("DO条件 :" + iDDOParams.condition);
                            break;

                        case 13:
                            /******通讯配置******/
                            //Tcp服务端
                            bool TcpServerEnabledBool = true;
                            IntPtr TcpServerEnabledBoolParam = IDGeneralParam_Create_Bool(TcpServerEnabledBool);
                            long retN1 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_TCPSEVER_ENABLE, TcpServerEnabledBoolParam);
                            Console.WriteLine("tcp服务端输出使能：" + TcpServerEnabledBool + " ;ret: " + retN1);

                            uint TcpServerPortInt = 1026;
                            IntPtr TcpServerPortIntParam = IDGeneralParam_Create_UnsignedInt(TcpServerPortInt);
                            long retN2 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_TCPSEVER_PORT, TcpServerPortIntParam);
                            Console.WriteLine("tcp服务端输出端口：" + TcpServerPortInt + " ;ret: " + retN2);

                            //TCP客户端
                            uint TcpClientPortInt = 1027;
                            IntPtr TcpClientPortIntParam = IDGeneralParam_Create_UnsignedInt(TcpClientPortInt);
                            long retN3 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_TCPCLIENT_PORT, TcpClientPortIntParam);
                            Console.WriteLine("tcp客户端输出端口：" + TcpClientPortInt + " ;ret: " + retN3);

                            string TcpClientIpAddress = "192.168.3.163";
                            IntPtr TcpClientIpAddressParam = IDGeneralParam_Create_Char(TcpClientIpAddress);
                            long retN4 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_TCPCLIENT_IP, TcpClientIpAddressParam);
                            Console.WriteLine("tcp客户端输出地址：" + TcpClientIpAddress + " ;ret: " + retN4);

                            bool TcpClientHeartbeatEnabledBool = true;
                            IntPtr TcpClientHeartbeatEnabledBoolParam = IDGeneralParam_Create_Bool(TcpClientHeartbeatEnabledBool);
                            long retN5 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_TCPCLIENT_HEARTBEAT_ENABLE, TcpClientHeartbeatEnabledBoolParam);
                            Console.WriteLine("tcp客户端心跳使能：" + TcpClientHeartbeatEnabledBool + " ;ret: " + retN5);

                            string TcpClientHeartbeatCmd = "PING";
                            IntPtr TcpClientHeartbeatCmdParam = IDGeneralParam_Create_Char(TcpClientHeartbeatCmd);
                            long retN6 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_TCPCLIENT_HEARTBEAT_CMD, TcpClientHeartbeatCmdParam);
                            Console.WriteLine("tcp客户端心跳指令：" + TcpClientHeartbeatCmd + " ;ret: " + retN6);

                            uint TcpClientHeartbeatPeriodInt = 300; 
                            IntPtr TcpClientHeartbeatPeriodIntParam = IDGeneralParam_Create_UnsignedInt(TcpClientHeartbeatPeriodInt);
                            long retN7 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_TCPCLIENT_HEARTBEAT_PERIOD, TcpClientHeartbeatPeriodIntParam);
                            Console.WriteLine("tcp客户端心跳周期：" + TcpClientHeartbeatPeriodInt + "秒 ;ret: " + retN7);

                            bool TcpClientHexEnabledBool = true;
                            IntPtr TcpClientHexEnabledBoolParam = IDGeneralParam_Create_Bool(TcpClientHexEnabledBool);
                            long retN8 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_TCPCLIENT_HEX_ENABLE, TcpClientHexEnabledBoolParam);
                            Console.WriteLine("tcp客户端16进制使能：" + TcpClientHexEnabledBool + " ;ret: " + retN8);

                            bool TcpClientEnabledBool = true;
                            IntPtr TcpClientEnabledBoolParam = IDGeneralParam_Create_Bool(TcpClientEnabledBool);
                            long retN9 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_TCPCLIENT_ENABLE, TcpClientEnabledBoolParam);
                            Console.WriteLine("tcp客户端输出使能：" + TcpClientEnabledBool + " ;ret: " + retN9);

                            //串口通讯
                            bool SerialPortBool = true;
                            IntPtr SerialPortBoolParam = IDGeneralParam_Create_Bool(SerialPortBool);
                            long retN10 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_SERIALPORT_ENABLE, SerialPortBoolParam);
                            Console.WriteLine("串口输出使能：" + SerialPortBool + " ;ret: " + retN10);

                            uint PorterRateInt = 2;
                            IntPtr PorterRateIntParam = IDGeneralParam_Create_UnsignedInt(PorterRateInt);
                            long retN11 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_SERIALPORT_BAUDRATE, PorterRateIntParam);
                            Console.WriteLine("设置的波特率下标是：" + PorterRateInt + " ;ret: " + retN11);

                            uint StopBitInt = 1;
                            IntPtr StopBitIntParam = IDGeneralParam_Create_UnsignedInt(StopBitInt);
                            long retN12 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_SERIALPORT_STOPBITS, StopBitIntParam);
                            Console.WriteLine("设置的停止位下标是：" + StopBitInt + " ;ret: " + retN12);

                            uint ParityBitInt = 1;
                            IntPtr ParityBitIntParam = IDGeneralParam_Create_UnsignedInt(ParityBitInt);
                            long retN13 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_SERIALPORT_PARITY, ParityBitIntParam);
                            Console.WriteLine("设置的奇偶校验位下标是：" + ParityBitInt + " ;ret: " + retN13);

                            uint DataBitInt = 2;
                            IntPtr DataBitIntParam = IDGeneralParam_Create_UnsignedInt(DataBitInt);
                            long retN14 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_SERIALPORT_DATABIT, DataBitIntParam);
                            Console.WriteLine("设置的数据位下标是：" + DataBitInt + " ;ret: " + retN14);

                            //虚拟键盘
                            bool VirtualKeyboardBool = true;
                            IntPtr VirtualKeyboardBoolParam = IDGeneralParam_Create_Bool(VirtualKeyboardBool);
                            long retN15 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_KEYBOARD_ENABLE, VirtualKeyboardBoolParam);
                            Console.WriteLine("虚拟键盘使能：" + VirtualKeyboardBool + " ;ret: " + retN15);

                            //EIP通讯
                            bool EipCommunicationBool = true;
                            IntPtr EipCommunicationBoolParam = IDGeneralParam_Create_Bool(EipCommunicationBool);
                            long retN16 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_EIP_ENABLE, EipCommunicationBoolParam);
                            Console.WriteLine("EIP通讯使能：" + EipCommunicationBool + " ;ret: " + retN16);

                            uint InputComponentInt = 201;
                            IntPtr InputComponentIntParam = IDGeneralParam_Create_UnsignedInt(InputComponentInt);
                            long retN17 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_EIP_INPUT_SIZE, InputComponentIntParam);
                            Console.WriteLine("EIP输入组件大小：" + InputComponentInt + " ;ret: " + retN17);

                            uint OutputComponentInt = 202;
                            IntPtr OutputComponentIntParam = IDGeneralParam_Create_UnsignedInt(OutputComponentInt);
                            long retN18 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_EIP_OUTPUT_SIZE, OutputComponentIntParam);
                            Console.WriteLine("EIP输出组件大小：" + OutputComponentInt + " ;ret: " + retN18);

                            bool ByteSwapBool = true;
                            IntPtr ByteSwapBoolParam = IDGeneralParam_Create_Bool(ByteSwapBool);
                            long retN19 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_EIP_RESULT_SWAP_ENABLE, ByteSwapBoolParam);
                            Console.WriteLine("EIP结果字节交换使能：" + ByteSwapBool + " ;ret: " + retN19);

                            uint EipResultTimeoutInt = 2002;
                            IntPtr EipResultTimeoutIntParam = IDGeneralParam_Create_UnsignedInt(EipResultTimeoutInt);
                            long retN20 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_EIP_RESULT_TIMEOUT, EipResultTimeoutIntParam);
                            Console.WriteLine("结果超时(毫秒)：" + EipResultTimeoutInt + " ;ret: " + retN20);

                            //modbus通讯
                            bool ModbusCommunicationBool = true;
                            IntPtr ModbusCommunicationBoolParam = IDGeneralParam_Create_Bool(ModbusCommunicationBool);
                            long retN21 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_MODBUS_ENABLE, ModbusCommunicationBoolParam);
                            Console.WriteLine("Modbus通讯使能：" + ModbusCommunicationBool + " ;ret: " + retN21);

                            uint ModbusSetUpInt = 0;    //0主  1从
                            IntPtr ModbusSetUpIntParam = IDGeneralParam_Create_UnsignedInt(ModbusSetUpInt);
                            long retN22 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_MODBUS_ROLE, ModbusSetUpIntParam);
                            Console.WriteLine("选择主从：" + ModbusSetUpInt + " ;ret: " + retN22);

                            uint ModbusPlacementInt = 0;    //0 tcp ;  1 COM-RTU
                            IntPtr ModbusPlacementIntParam = IDGeneralParam_Create_UnsignedInt(ModbusPlacementInt);
                            long retN23 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_MODBUS_CONNECTIONTYPE, ModbusPlacementIntParam);
                            Console.WriteLine("连接方式：" + ModbusPlacementInt + " ;ret: " + retN23);
                            
                            string ModbusTCPIpString = "192.168.3.103";
                            IntPtr ModbusTCPIpStringParam = IDGeneralParam_Create_Char(ModbusTCPIpString);
                            long retN43 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_MODBUS_TCPSEVER_IP, ModbusTCPIpStringParam);
                            Console.WriteLine("服务器端口：" + ModbusTCPIpString + " ;ret: " + retN43);

                            uint ModbusTCPPortInt = 516; 
                            IntPtr ModbusTCPPortIntParam = IDGeneralParam_Create_UnsignedInt(ModbusTCPPortInt);
                            long retN24 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_MODBUS_TCPSEVER_PORT, ModbusTCPPortIntParam);
                            Console.WriteLine("服务器端口：" + ModbusTCPPortInt + " ;ret: " + retN24);

                            uint ModbusTimeoutInt = 4001;
                            IntPtr ModbusTimeoutIntParam = IDGeneralParam_Create_UnsignedInt(ModbusTimeoutInt);
                            long retN25 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_MODBUS_TIMEOUT, ModbusTimeoutIntParam);
                            Console.WriteLine("超时：" + ModbusTimeoutInt + " ;ret: " + retN25);

                            uint ModbusRetryInt = 301;
                            IntPtr ModbusRetryIntParam = IDGeneralParam_Create_UnsignedInt(ModbusRetryInt);
                            long retN42 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_MODBUS_RETRIES_NUM, ModbusRetryIntParam);
                            Console.WriteLine("重试次数：" + ModbusTimeoutInt + " ;ret: " + retN42);

                            uint ModbusFunctionInt = 0; 
                            IntPtr ModbusFunctionIntParam = IDGeneralParam_Create_UnsignedInt(ModbusFunctionInt);
                            long retN26 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_MODBUS_FUNCATION, ModbusFunctionIntParam);
                            Console.WriteLine("表格：" + ModbusFunctionInt + " ;ret: " + retN26);

                            uint ModbusServerAddress = 2; 
                            IntPtr ModbusServerAddressParam = IDGeneralParam_Create_UnsignedInt(ModbusServerAddress);
                            long retN27 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_MODBUS_SERVER_ADDRESS, ModbusServerAddressParam);
                            Console.WriteLine("服务器地址：" + ModbusServerAddress + " ;ret: " + retN27);

                            uint ModbusStartAddressInt = 66;
                            IntPtr ModbusStartAddressIntParam = IDGeneralParam_Create_UnsignedInt(ModbusStartAddressInt);
                            long retN28 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_MODBUS_STARTADDRESS, ModbusStartAddressIntParam);
                            Console.WriteLine("开始地址：" + ModbusStartAddressInt + " ;ret: " + retN28);

                            bool ModbusResultSwapEnableBool = true; 
                            IntPtr ModbusResultSwapEnableBoolParam = IDGeneralParam_Create_Bool(ModbusResultSwapEnableBool);
                            long retN29 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_MODBUS_RESULT_SWAP_ENABLE, ModbusResultSwapEnableBoolParam);
                            Console.WriteLine("结果交换使能：" + ModbusResultSwapEnableBool + " ;ret: " + retN29);

                            //结果超时
                            uint ModbusResultTimeoutInt = 2000;
                            IntPtr ModbusResultTimeoutIntParam = IDGeneralParam_Create_UnsignedInt(ModbusResultTimeoutInt);
                            long retN30 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_MODBUS_RESULT_TIMEOUT, ModbusResultTimeoutIntParam);
                            Console.WriteLine("结果超时时间：" + ModbusResultTimeoutInt + " ;ret: " + retN30);

                            /******获取通讯参数******/
                            IDTcpServerCommunicationCreate iDTcpServerCommunicationCreate = new IDTcpServerCommunicationCreate();
                            IDTcpServerCommunication temIDTcpServerCommunication = iDTcpServerCommunicationCreate.createIDTcpServerCommunication();

                            IDTcpClientCommunication temIDTcpClientCommunication = new IDTcpClientCommunication();
                            IDSerialPortCommunication temIDSerialPortCommunication = new IDSerialPortCommunication();           //串口
                            IDKeyboardConfig temIDKeyboardConfig = new IDKeyboardConfig();
                            IDEipConfig temIDEipConfig = new IDEipConfig();
                            IDModbusConfig temIDModbusConfig = new IDModbusConfig();
                            IDProfinetConfig temIDProfinetConfig = new IDProfinetConfig();
                            IDFtpConfig temIDFtpConfig = new IDFtpConfig();

                            IDWebpageConfigCreate iDWebpageConfigCreate = new IDWebpageConfigCreate();
                            IDWebpageConfig temIDWebpageConfig = iDWebpageConfigCreate.createIDWebpageConfig();

                            IDFinsConfig temIDFinsConfig = new IDFinsConfig();
                            IDHttpConfig temIDHttpConfig = new IDHttpConfig();

                            IDNetworkingConfigCreate iDNetworkingConfigCreate = new IDNetworkingConfigCreate();
                            IDNetworkingConfig temIDNetworkingConfig = iDNetworkingConfigCreate.createIDNetworkingConfig();

                            long retn = IDDevice_GetCommunicationAllParams(device,
                                ref temIDTcpServerCommunication,
                                ref temIDTcpClientCommunication,
                                ref temIDSerialPortCommunication,
                                ref temIDKeyboardConfig,
                                ref temIDEipConfig,
                                ref temIDModbusConfig,
                                ref temIDProfinetConfig,
                                ref temIDFtpConfig,
                                ref temIDWebpageConfig,
                                ref temIDFinsConfig,
                                ref temIDHttpConfig,
                                ref temIDNetworkingConfig
                                );
                            Console.WriteLine("**********************************************************************");
                            Console.WriteLine("获取通信部分参数ret:" + retn);
                            Console.WriteLine("TCP服务器输出使能：" + temIDTcpServerCommunication.status + ",端口：" + temIDTcpServerCommunication.port);
                            Console.WriteLine("TCP客户端输出使能：" + temIDTcpClientCommunication.status + ",ip：" + temIDTcpClientCommunication.ipAdress + ",端口：" + temIDTcpClientCommunication.port
                                + ",心跳使能：" + temIDTcpClientCommunication.heartBeatEnable + ",心跳指令：" + temIDTcpClientCommunication.heartBeatCmd + ",心跳周期：" + temIDTcpClientCommunication.heartBeatPeriod);
                            Console.WriteLine("串口通讯输出使能：" + temIDSerialPortCommunication.status + ",波特率：" + temIDSerialPortCommunication.baudRate + ",校验位：" + temIDSerialPortCommunication.parity
                                + ",数据位：" + temIDSerialPortCommunication.databits + ",停止位：" + temIDSerialPortCommunication.stopbits);
                            Console.WriteLine("虚拟键盘使能："+ temIDKeyboardConfig.status);
                            Console.WriteLine("EIP使能：" + temIDEipConfig.enable + ",输入组件：" + temIDEipConfig.inputSize + ",输出组件：" + temIDEipConfig.outputSize
                                + ",结果超时：" + temIDEipConfig.resultTimeout);
                            Console.WriteLine("modbus使能：" + temIDModbusConfig.status + ",主从：" + temIDModbusConfig.role + ",连接类型：" + temIDModbusConfig.connectionType
                                + ",从站端口：" + temIDModbusConfig.tcpPort + ",超时：" + temIDModbusConfig.timeout + ",服务器地址：" + temIDModbusConfig.serverAddress + ",开始地址："
                                + temIDModbusConfig.startAddress + ",结果字节交换：" + temIDModbusConfig.resultSwap + ",结果超时：" + temIDModbusConfig.resultTimeout);
                            Console.WriteLine("网页端输出状态：" + temIDWebpageConfig.status + ",端口：" + temIDWebpageConfig.port + ",是否显示结果:" + temIDWebpageConfig.resultDispaly + ",是否显示图像：" + temIDWebpageConfig.imageDisplay);

                            IDDevice_DownLoadCurrentSolution(device);   //保存方案
                            break;

                        case 14:
                            IDDeviceInfo info = new IDDeviceInfo();
                            long getInfoResult = IDDevice_GetDeviceInfo(device, ref info);

                            if (getInfoResult == 0)
                            {
                                PrintDetailedDeviceInfo(info);
                            }
                            else
                            {
                                Console.WriteLine($"获取设备信息失败，错误码: {getInfoResult}");
                            }
                            Console.WriteLine("\n按任意键继续...");
                            Console.ReadKey();
                            break;

                        case 15:
                            //设置mc使能
                            string McEnableNmae = "PLC_ENABLE";
                            bool McEnableBool = true;

                            IntPtr McValuePtr = IDGeneralParam_Create_Bool(McEnableBool);

                            long retp1 = IDDevice_AddEnvironmentVariable(device, McEnableNmae, McValuePtr);
                            Console.WriteLine("retp:" + retp1);

                            
                            IDMcBrandModel plcModel = IDMcBrandModel.ID_MC_BRAND_L_C;           // 设置PLC型号为L系列
                            IDMcDataFormat dataFormat = IDMcDataFormat.ID_MC_DATA_BIN_C;        // 设置数据格式为二进制
                            string plcIp = "192.168.3.163";             // PLCIP地址
                            int plcPort = 6006;                         // PLC端口
                            int startAddress = 100;                     // 起始地址
                            bool swapResult = false;                    // 是否交换结果（根据PLC配置设置）
                            int resultSize = 200;                       // 结果大小（字节）
                            int timeout = 5000;                         // 超时时间（毫秒）

                            long result = IDDevice_OpenMC(
                                device,
                                plcModel,
                                dataFormat,
                                plcIp,
                                plcPort,
                                startAddress,
                                swapResult,
                                resultSize,
                                timeout
                            );

                            if (result == 0)
                            {
                                Console.WriteLine("PLC连接成功");
                            }
                            else
                            {
                                Console.WriteLine($"PLC连接失败，错误码: {result}");
                            }
                            break;

                        case 16:
                            //关闭MC使能
                            string McEnableNmae1 = "PLC_ENABLE";
                            bool McEnableBool1 = false;

                            IntPtr McValuePtr1 = IDGeneralParam_Create_Bool(McEnableBool1);

                            long retq1 = IDDevice_AddEnvironmentVariable(device, McEnableNmae1, McValuePtr1);
                            Console.WriteLine("retp:" + retq1);

                            //断开mc协议，删除变量。
                            //long closeMcResult = IDDevice_CloseMC(device);
                            //Console.WriteLine($"关闭MC协议: {closeMcResult}");

                            break;

                        case 17:
                            // 获取设备信息
                            IDMcBrandModel model = new IDMcBrandModel();
                            IDMcDataFormat format = new IDMcDataFormat();
                            string ip = "";
                            int port1 = 0;
                            int startAddress1 = 0;
                            bool resultSwap1 = false;
                            int resultSize1 = 0;
                            int timeout1 = 0;

                            long retr1 = IDDevice_GetMcInfo(
                                device,
                                ref model,
                                ref format,
                                ref ip,
                                ref port1,
                                ref startAddress1,
                                ref resultSwap1,
                                ref resultSize1,
                                ref timeout1
                            );

                            Console.WriteLine("获取设备信息结果ret：" + retr1 + ";上位机型号：" + model + ";数据格式：" + format + ";IP地址：" + ip + ";端口号：" + port1
                                + ";开始地址：" + startAddress1 + ";数据交换使能：" + resultSwap1 + ";结果大小(字节)：" + resultSize1 + ";结果超时：" + timeout1);
                            break;

                        case 18:
                            // 添加环境变量
                            string envName = "TEST_VAR";
                            string envValue = "12345";
                            IntPtr valuePtr = IDGeneralParam_Create_Char(envValue);

                            long rets1 = IDDevice_AddEnvironmentVariable(device, envName, valuePtr);
                            Console.WriteLine($"添加环境变量 {envName} 结果：{rets1}");

                            Marshal.FreeHGlobal(valuePtr);
                            break;

                        case 19:
                            // 删除环境变量
                            string deleteVarName = "TEST_VAR";
                            long rett1 = IDDevice_DeleteEnvironmentVariable(device, deleteVarName);
                            Console.WriteLine($"删除环境变量 {deleteVarName} 结果：{rett1}");
                            break;

                        case 20:
                            unsafe
                            {
                                StringList varNames = IDDevice_GetEnvironmentVariableNamesEX(device);

                                Console.WriteLine("环境变量列表：");
                                for (int i = 0; i < varNames.size; i++)
                                {
                                    // 通过 Marshal 类获取字符串
                                    IntPtr itemPtr = Marshal.ReadIntPtr((IntPtr)varNames.items, i * IntPtr.Size);
                                    string varName = Marshal.PtrToStringAnsi(itemPtr);

                                    Console.WriteLine($"  {i + 1}. {varName}");
                                }
                                IDDevice_FreeSolutionList(varNames);
                            }
                            break;

                        case 21:
                            // 获取指定环境变量值
                            string targetVarNameString = "PLC_IP";
                            IntPtr value1 = IDGeneralParam_Create();
                            long retv1 = IDDevice_GetEnvironmentVariable(device, ref targetVarNameString, value1);
                            IntPtr strPtr1 = IDGeneralParam_ToCharItr(value1);
                            string varValue = Marshal.PtrToStringAnsi(strPtr1);

                            Console.WriteLine("获取字符串类型环境变量" + targetVarNameString + "ret：" + retv1);
                            Console.WriteLine("变量值：" + varValue);
                            IDGeneralParam_FreeCharItr(value1);         

                            string targetVarNameBool = "PLC_ENABLE";
                            IntPtr value2 = IDGeneralParam_Create(); 
                            long retv2 = IDDevice_GetEnvironmentVariable(device, ref targetVarNameBool, value2);
                            bool strPtr2 = IDGeneralParam_ToBool(value2);

                            Console.WriteLine("获取布尔类型环境变量" + targetVarNameBool + "ret：" + retv2);
                            Console.WriteLine("变量值：" + strPtr2);

                            string targetVarNameMumber = "PLC_PORT";
                            IntPtr value3 = IDGeneralParam_Create();
                            long retv3 = IDDevice_GetEnvironmentVariable(device, ref targetVarNameMumber, value3);
                            double strPtr3 = IDGeneralParam_ToNumber(value3);

                            Console.WriteLine("获取数据类型环境变量" + targetVarNameMumber + "ret：" + retv3);
                            Console.WriteLine("变量值：" + strPtr3);
                            break;

                        case 98:
                            string Way = "C:\\Users\\xieyumin\\Desktop\\untitled_6.xml";
                            string WayName = "untitled_6.xml";

                            Console.WriteLine("请选择操作：");
                            Console.WriteLine("1、另存方案");
                            Console.WriteLine("2、下载方案");
                            Console.WriteLine("请输入操作编号:");

                            string select = Console.ReadLine();

                            if (select == "1")
                            {
                                IDDevice_DownLoadCurrentSolution(device);  //保存方案

                                //获取当前方案名
                                byte[] solutionName = new byte[1024];
                                long retz90 = IDDevice_GetRunningSolution(device, solutionName);

                                string newStr = Encoding.UTF8.GetString(solutionName);
                                Console.WriteLine("retz:" + retz90 + ";方案名称:" + newStr);

                                string solutionData = "";
                                long retz91 = IDDevice_DownLoadSolution(device, ref solutionData, newStr);
                                Console.WriteLine("retz:" + retz91 + ";方案数据:" + solutionData);

                                if (!Way.EndsWith(".xml"))
                                {
                                    Way += ".xml";
                                }

                                try
                                {
                                    // 使用 File.WriteAllText 将数据写入文件
                                    File.WriteAllText(Way, solutionData);
                                    Console.WriteLine($"方案已保存为: {Way}");
                                }
                                catch (Exception ex)
                                {
                                    Console.WriteLine($"保存文件时发生错误: {ex.Message}");
                                }

                            }

                            else if (select == "2")
                            {
                                try
                                {
                                    // 读取整个文件内容
                                    byte[] fileBytes = File.ReadAllBytes(Way);
                                    // 将字节数组转换为字符串
                                    string solutionData = Encoding.Default.GetString(fileBytes);
                                    Console.WriteLine(solutionData);

                                    long retz92 = IDDevice_UploadSolution(device, solutionData, WayName);
                                    Console.WriteLine("retz:" + retz92);

                                    long retz93 = IDDevice_SetRunningSolution(device, WayName);


                                    //断开设备
                                    IDDevice_Close(device);
                                    Thread.Sleep(500);
                                    //重连设备
                                    IDDevice_Open(device);

                                }
                                catch (Exception ex)
                                {
                                    Console.WriteLine("打开文件失败: " + ex.Message);
                                }
                            }
                            break;

                        case 99:
                            long rez99 = IDDevice_DownLoadCurrentSolution(device);
                            Console.WriteLine(rez99);
                            break;
                        default:
                            break;
                    }
                    system("pause");
                }
            }
        }

        /******1400版本设备******/
        static void HandleDeviceOperations_1400(IntPtr device, IntPtr image)
        {
            if (device != IntPtr.Zero)
            {
                int option = 0;

                while (true)
                {
                    ClearScreen();
                    Console.WriteLine("0) 返回上一级");
                    Console.WriteLine("1) 运行");
                    Console.WriteLine("2) 停止");
                    Console.WriteLine("3) 调试");
                    Console.WriteLine("4) 断开设备");
                    Console.WriteLine("5) 自动对焦");
                    Console.WriteLine("6) 获取图像参数");
                    Console.WriteLine("7) 设置图像参数");
                    Console.WriteLine("8) 采集一次");
                    Console.WriteLine("9) 添加算法");
                    Console.WriteLine("10) ROI操作");
                    Console.WriteLine("11) 码过滤");
                    Console.WriteLine("12) 输入/输出");
                    Console.WriteLine("13) 通讯配置");
                    Console.WriteLine("14) 获取设备信息");
                    Console.WriteLine("15) 添加环境变量");
                    Console.WriteLine("16) 删除环境变量");
                    Console.WriteLine("17) 获取所有环境变量名");
                    Console.WriteLine("18) 根据变量名获取环境变量");
                    Console.WriteLine("98) 另存、下载方案");
                    Console.WriteLine("99) 保存方案");
                    if (GetInputOption(ref option) == false) continue;

                    switch (option)
                    {
                        case 0:
                            return;

                        case 1:
                            Device_StartRunning(device);
                            break;

                        case 2:
                            bool TriggerBool1 = true;
                            IntPtr TriggerBoolPort1 = IDGeneralParam_Create_Bool(TriggerBool1);
                            IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_TRIGGER_STATUS, TriggerBoolPort1);

                            long retb = IDDevice_Stop(device);
                            long retb1 = IDDevice_IsDebugging(device);
                            Console.WriteLine("调试模式状态ret：" + retb1);
                            Console.WriteLine(retb);
                            break;

                        case 3:
                            bool TriggerBool2 = false;
                            IntPtr TriggerBoolPort2 = IDGeneralParam_Create_Bool(TriggerBool2);
                            IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_TRIGGER_STATUS, TriggerBoolPort2);

                            Device_StartDebugging(device);
                            long retc2 = IDDevice_IsDebugging(device);
                            Console.WriteLine("调试模式状态ret：" + retc2);
                            break;

                        case 4:
                            long retd = IDDevice_Close(device);
                            Console.WriteLine(retd);
                            return;

                        case 5:
                            {
                                int focusingInt = 0;
                                long rete = IDDevice_AutoFocus(device, 0, ref focusingInt);
                                Console.WriteLine(rete);
                                break;
                            }

                        case 6:
                            /******获取增益******/
                            int gain = 0;
                            long retf = IDDevice_GetGain(device, ref gain);

                            IDSolutionImage solutionImage = new IDSolutionImage();
                            long retf1 = IDDevice_GetSolutionImage(device, ref solutionImage);

                            if (retf1 == 0)
                            {
                                for (int i = 0; i < solutionImage.IDSolutionImageParamsLength; i++)
                                {
                                    IDSolutionImageParams curImageParas = new IDSolutionImageParams();
                                    long retf2 = IDDevice_GetSolutionImageParams(device, i, ref curImageParas);

                                    double exposure = curImageParas.exposure;
                                    double gamma = curImageParas.gamma;
                                    int focusLocation = curImageParas.focusLocation;

                                    Console.WriteLine("曝光：" + exposure + ";增益：" + gain + ";伽马：" + gamma + ";聚焦位置：" + focusLocation);
                                }
                            }
                            else
                            {
                                Console.WriteLine("ret:" + retf1);
                            }

                            //获取光源通道参数
                            IDSolutionImage iDSolutionImage = new IDSolutionImage();
                            long retf3 = IDDevice_GetSolutionImage(device, ref iDSolutionImage);

                            Console.WriteLine("ret：" + retf3);
                            Console.WriteLine("autoExposureEnabled：" + iDSolutionImage.autoExposureEnabled);
                            Console.WriteLine("resultSolutionImage：" + iDSolutionImage.autoGainEnabled);

                            int length = iDSolutionImage.IDSolutionImageParamsLength;
                            Console.WriteLine("length：" + length);
                            for (int i = 0; i < length; i++)
                            {
                                Console.WriteLine("开始遍历");

                                IDSolutionImageParams iDSolutionImageParams = new IDSolutionImageParams();
                                long retf4 = IDDevice_GetSolutionImageParams(device, i, ref iDSolutionImageParams);
                                Console.WriteLine("ret：" + retf4);

                                int light = iDSolutionImageParams.illuminantsCount;
                                Console.WriteLine("light:" + light);
                                for (int j = 0; j < light; j++)
                                {
                                    IDSolutionImageIlluminant iDSolutionImageIlluminant = new IDSolutionImageIlluminant();
                                    IDDevice_GetSolutionImageIlluminant(device, i, j, ref iDSolutionImageIlluminant);

                                    Console.WriteLine("通道：" + iDSolutionImageIlluminant.channel);
                                    Console.WriteLine("开关：" + iDSolutionImageIlluminant.enable);
                                    Console.WriteLine("亮度值：" + iDSolutionImageIlluminant.brightness);
                                }
                            }

                            break;

                        case 7:

                            long retg1 = IDDevice_SetGain(device, 0, 8);                   //设置增益
                            long retg2 = IDDevice_SetExposure(device, 0, 2000);            //设置曝光
                            long retg3 = IDDevice_SetGamma(device, 0, 1.1);                //设置伽马
                            long retg4 = IDDevice_SetFocusLocation(device, 0, 175);        //设置焦距
                            Console.WriteLine("设置增益，ret:" + retg1);
                            Console.WriteLine("设置曝光，ret:" + retg2);
                            Console.WriteLine("设置伽马，ret:" + retg3);
                            Console.WriteLine("设置焦距，ret:" + retg4);

                            long retg5 = IDDevice_SetIlluminate(device, 0, 0, 250);
                            long retg6 = IDDevice_SetIlluminate(device, 0, 1, 249);
                            long retg7 = IDDevice_SetIlluminate(device, 0, 2, 248);
                            long retg8 = IDDevice_SetIlluminate(device, 0, 3, 247);

                            long retg9 = IDDevice_SetIlluminateEnable(device, 0, 0, true);
                            long retg10 = IDDevice_SetIlluminateEnable(device, 0, 1, true);
                            long retg11 = IDDevice_SetIlluminateEnable(device, 0, 2, true);
                            long retg12 = IDDevice_SetIlluminateEnable(device, 0, 3, false);

                            Console.WriteLine("通道亮度，ret:" + retg5 + retg6 + retg7 + retg8);
                            Console.WriteLine("通道亮度开关，ret:" + retg9 + retg10 + retg11 + retg12);
                            break;

                        case 8:
                            //采集一次
                            Stopwatch stopwatch = Stopwatch.StartNew();
                            long reth1 = IDDevice_CaptureImage(device, image);
                            stopwatch.Stop();
                            TimeSpan elapsed = stopwatch.Elapsed;
                            Console.WriteLine($"IDDevice_CaptureImage 耗时: {elapsed.TotalMilliseconds} 毫秒");
                            long reth2 = IDImage_SaveImage(image, filepath, 6);
                            Console.WriteLine(reth1);
                            Console.WriteLine(reth2);
                            break;

                        case 9:
                            Console.WriteLine("请选择操作：");
                            Console.WriteLine("1、添加一维码");
                            Console.WriteLine("2、添加 QR 码");
                            Console.WriteLine("3、添加 MicroQR 码");
                            Console.WriteLine("4、添加 Data Matrix 码");
                            Console.WriteLine("5、添加堆叠码");
                            Console.WriteLine("6、删除码算法");
                            Console.WriteLine("请输入操作编号:");

                            string codeNum = Console.ReadLine();

                            if (codeNum == "1")
                            {
                                //1.1、添加Code128码
                                IDCodeType codeType = IDCodeType.IDODETYPEODE128;
                                long retia1 = IDDevice_AddCodeType(device, codeType);
                                Console.WriteLine("添加一维码，ret:" + retia1);

                                //1.2、设置一维码算法相关参数
                                IDCodeCategory codeCategoryType = IDCodeCategory.ID_CATEGORY_LINEAR_BARCODE_C;
                                IDBarCodeParamCreate iDBarCodeParamCreate = new IDBarCodeParamCreate();
                                IDBarCodeParam barCodeParam = iDBarCodeParamCreate.create();

                                barCodeParam.Type = (uint)codeType;
                                barCodeParam.polarity = 1;
                                barCodeParam.decodeDirection = 2;
                                barCodeParam.codeNum = 2;
                                barCodeParam.decodeThreshod = 3;
                                barCodeParam.enable15416 = true;

                                IntPtr barptr = IDCodeParam_CreateFromBarCodeParam(ref barCodeParam);
                                long retia2 = IDDevice_SetCodeCategoryParam(device, codeCategoryType, barptr);
                                Console.WriteLine("设置一维码算法参数状态，ret：" + retia2);
                            }
                            else if (codeNum == "2")
                            {
                                //2.1、添加QR码
                                IDCodeType codeType = IDCodeType.IDODETYPE_QRCODE;
                                long retib1 = IDDevice_AddCodeType(device, codeType);
                                Console.WriteLine("添加二维码QR，ret:" + retib1);

                                //2.2、设置QR码算法相关参数
                                IDCodeCategory codeCategoryType = IDCodeCategory.ID_CATEGORY_QR_CODE_C;
                                IDQRCodeParamCreate iDQRCodeParamCreate = new IDQRCodeParamCreate();
                                IDQRCodeParam qRCodeParam = iDQRCodeParamCreate.create();

                                qRCodeParam.polarity = 1;          //极性
                                qRCodeParam.sampleRate = 1;        //降采样
                                qRCodeParam.codeNum = 3;           //码数目
                                qRCodeParam.timeOut = 1001;        //算法超时
                                qRCodeParam.version = 1;           //样式
                                qRCodeParam.mirror = 1;            //镜像
                                qRCodeParam.enable29158 = true;    //评级

                                IntPtr qrptr = IDCodeParam_CreateFromQRCodeParam(ref qRCodeParam);
                                long retib2 = IDDevice_SetCodeCategoryParam(device, codeCategoryType, qrptr);
                                Console.WriteLine("设置QR码算法参数状态，ret：" + retib2);
                            }
                            else if (codeNum == "3")
                            {
                                //3.1、添加MicroQR
                                IDCodeType codeType = IDCodeType.IDODETYPE_MICROQR;
                                long retic1 = IDDevice_AddCodeType(device, codeType);
                                Console.WriteLine("添加二维码MicroQR，ret:" + retic1);

                                //3.2、设置MicroQR码算法相关参数
                                IDCodeCategory codeCategoryType = IDCodeCategory.ID_CATEGORY_MICROQR_CODE_C;
                                IDMicroQRParamCreate microQRParamCreate = new IDMicroQRParamCreate();
                                IDMicroQRParam microQRParam = microQRParamCreate.create();

                                microQRParam.polarity = 1;
                                microQRParam.version = 0;
                                microQRParam.mirror = 1;
                                microQRParam.codeNum = 4;
                                microQRParam.timeOut = 1002;
                                microQRParam.enable29158 = true;

                                IntPtr microQRptr = IDCodeParam_CreateFromMicroQRParam(ref microQRParam);
                                long retic2 = IDDevice_SetCodeCategoryParam(device, codeCategoryType, microQRptr);
                                Console.WriteLine("设置MicroQR码算法参数状态，ret：" + retic2);
                            }
                            else if (codeNum == "4")
                            {
                                //4.1、添加Data Matrix
                                IDCodeType codeType = IDCodeType.IDODETYPE_DATAMATRIX;
                                long retid1 = IDDevice_AddCodeType(device, codeType);
                                Console.WriteLine("添加DM码，ret:" + retid1);

                                //3.2、设置Data Matrix码算法相关参数
                                IDCodeCategory codeCategoryType = IDCodeCategory.ID_CATEGORY_DATAMATRIX_CODE_C;
                                IDDMCodeParamCreate dMCodeParamCreate = new IDDMCodeParamCreate();
                                IDDMCodeParam dMCodeParam = dMCodeParamCreate.create();

                                dMCodeParam.polarity = 1;
                                dMCodeParam.style = 0;
                                dMCodeParam.sampleRate = 1;
                                dMCodeParam.minContrast = 2;
                                dMCodeParam.mirror = 1;
                                dMCodeParam.codeNum = 5;
                                dMCodeParam.timeOut = 1003;
                                dMCodeParam.enable29158 = true;

                                IntPtr DMptr = IDCodeParam_CreateFromDMCodeParam(ref dMCodeParam);
                                long retid2 = IDDevice_SetCodeCategoryParam(device, codeCategoryType, DMptr);
                                Console.WriteLine("设置DM码算法参数状态，ret：" + retid2);
                            }
                            else if (codeNum == "5")
                            {
                                //5.1、添加堆叠码
                                IDCodeType codeType = IDCodeType.IDODETYPE_PDF417;
                                long retie1 = IDDevice_AddCodeType(device, codeType);
                                Console.WriteLine("添加堆叠码PDF417，ret:" + retie1);

                                //5.2、设置堆叠码算法相关参数
                                IDCodeCategory codeCategoryType = IDCodeCategory.ID_CATEGORY_STACKED_BARCODE_C;
                                IDPDF417CodeParamCreate iDPDF417CodeParamCreate = new IDPDF417CodeParamCreate();
                                IDPDF417CodeParam pDF417CodeParam = iDPDF417CodeParamCreate.create();

                                pDF417CodeParam.polarity = 1;           //极性
                                pDF417CodeParam.mirror = 1;             //镜像
                                pDF417CodeParam.codeNum = 6;            //码数目
                                pDF417CodeParam.timeOut = 1004;         //算法超时
                                pDF417CodeParam.enable15415 = true;     //评级

                                IntPtr qrptr = IDCodeParam_CreateFromPDF417CodeParam(ref pDF417CodeParam);
                                long retie2 = IDDevice_SetCodeCategoryParam(device, codeCategoryType, qrptr);
                                Console.WriteLine("设置PDF417码算法参数状态，ret：" + retie2);

                            }
                            else if (codeNum == "6")
                            {
                                //6.1删除算法
                                IDCodeType codebar128Type = IDCodeType.IDODETYPEODE128;
                                IDCodeType codeQRType = IDCodeType.IDODETYPE_QRCODE;
                                IDCodeType codeMicroQRType = IDCodeType.IDODETYPE_MICROQR;
                                IDCodeType codeDMType = IDCodeType.IDODETYPE_DATAMATRIX;
                                IDCodeType codePDF417Type = IDCodeType.IDODETYPE_PDF417;

                                IDDevice_DeleteCodeType(device, codebar128Type);
                                IDDevice_DeleteCodeType(device, codeQRType);
                                IDDevice_DeleteCodeType(device, codeMicroQRType);
                                IDDevice_DeleteCodeType(device, codeDMType);
                                IDDevice_DeleteCodeType(device, codePDF417Type);
                            }
                            else
                            {
                                Console.WriteLine("无效的操作编码。");
                            }
                            break;

                        case 10:
                            Console.WriteLine("请选择操作：");
                            Console.WriteLine("1、获取ROI");
                            Console.WriteLine("2、删除ROI");
                            Console.WriteLine("3、添加ROI");
                            Console.WriteLine("4、修改ROI");
                            Console.WriteLine("请输入操作编号:");

                            string roiNum = Console.ReadLine();

                            if (roiNum == "1")
                            {
                                //获取算法ROI信息
                                IDDeviceROI iDDeviceROI = new IDDeviceROI();
                                IDROIInfo roiInfo = iDDeviceROI.CreateIDROIInfo();
                                
                                long fetja1 = IDDevice_getROIInfoLength(device);
                                Console.WriteLine("ROI个数:" + fetja1);

                                for (int i = 0; i < fetja1; i++)
                                {
                                    roiInfo = IDDevice_getROIInfo(device, i);

                                    Console.WriteLine("ROI编号:" + roiInfo.codeNum + "; ROI 坐标_topLeftPoint：(" + roiInfo.topLeftPoint.x + "," + roiInfo.topLeftPoint.y + "）" + "坐标_bottomRightPoint：("
                                        + roiInfo.bottomRightPoint.x + "," + roiInfo.bottomRightPoint.y + ");");
                                }
                            }
                            else if (roiNum == "2")
                            {
                                Console.WriteLine("请输入需要删除的ROI编号:");
                                int roibumBer = int.Parse(Console.ReadLine());
                                long retjb1 = IDDevice_DeleteROI(device, roibumBer);
                                Console.WriteLine("ret:" + retjb1);
                                if (retjb1 == 0)
                                {
                                    Console.WriteLine("ROI 删除成功！删除编号：" + roibumBer);
                                }
                            }
                            else if (roiNum == "3")
                            {
                                //添加ROI
                                IDROIInfo curRoi = new IDROIInfo();

                                curRoi.topLeftPoint.x = 0;
                                curRoi.topLeftPoint.y = 0;
                                curRoi.bottomRightPoint.x = 1920;
                                curRoi.bottomRightPoint.y = 1200;
                                curRoi.codeNum = 9;

                                long retjc1 = IDDevice_AddROI(device, curRoi);
                                Console.WriteLine(retjc1);
                            }
                            else if (roiNum == "4")
                            {
                                //修改ROI
                                int roiIndex = 1;
                                IDPoint topLeftPoint, bottomRightPoint;
                                topLeftPoint.x = 100;
                                topLeftPoint.y = 100;
                                bottomRightPoint.x = 1000;
                                bottomRightPoint.y = 1000;

                                long retjd1 = IDDevice_ModifyROI(device, roiIndex, topLeftPoint, bottomRightPoint);
                                if (retjd1 == 0)
                                {
                                    Console.WriteLine("ROI修改成功,ret:" + retjd1);
                                }
                                else
                                {
                                    Console.WriteLine("ROI修改失败,ret:" + retjd1);
                                }
                            }
                            else
                            {
                                Console.WriteLine("无效的操作码。");
                            }
                            break;

                        case 11:
                            /******码过滤******/
                            //设置预防重读参数
                            uint setPreventiveRereadingInt = 100;
                            IntPtr setPreventiveRereadingIntParam = IDGeneralParam_Create_UnsignedInt(setPreventiveRereadingInt);
                            long retk1 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_FILTER_PREVENT_DUPLICATE, setPreventiveRereadingIntParam);
                            Console.WriteLine("设置重读的时间为: " + setPreventiveRereadingInt + "；ret: " + retk1);

                            bool setPreventiveRereadingBool = true;
                            IntPtr setPreventiveRereadingBoolParam = IDGeneralParam_Create_Bool(setPreventiveRereadingBool);
                            long retk2 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_FILTER_PREVENT_DUPLICATE_ENABLE, setPreventiveRereadingBoolParam);
                            Console.WriteLine("设置重读使能: " + setPreventiveRereadingBool + "；ret: " + retk2);

                            //获取预防重读参数
                            IntPtr getPreventiveRereadingInt = IDGeneralParam_Create();
                            long retk3 = IDDevice_GetParamValue(device, IDGeneralParamsName.ID_PARAM_FILTER_PREVENT_DUPLICATE, getPreventiveRereadingInt);
                            uint getPreventiveRereadingIntParam = IDGeneralParam_ToUInt(getPreventiveRereadingInt);
                            Console.WriteLine("获取重读的时间为: " + getPreventiveRereadingIntParam + "；ret: " + retk3);

                            IntPtr getPreventiveRereadingBool = IDGeneralParam_Create();
                            long retk4 = IDDevice_GetParamValue(device, IDGeneralParamsName.ID_PARAM_FILTER_PREVENT_DUPLICATE_ENABLE, getPreventiveRereadingBool);
                            bool getPreventiveRereadingBoolParam = IDVariable_ToBool(getPreventiveRereadingBool);
                            Console.WriteLine("获取重读使能: " + getPreventiveRereadingBoolParam + "；ret: " + retk4);

                            // 设置历史过滤次数
                            uint setHistoryTimesInt = 50;
                            IntPtr setHistoryTimesIntParam = IDGeneralParam_Create_UnsignedInt(setHistoryTimesInt);
                            long retk5 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_FILTER_HISTORY_TIMES, setHistoryTimesIntParam);
                            Console.WriteLine("设置历史过滤次数为: " + setHistoryTimesInt + "；ret: " + retk5);

                            bool setHistoryTimesBool = true;
                            IntPtr setHistoryTimesBoolParam = IDGeneralParam_Create_Bool(setHistoryTimesBool);
                            long retk6 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_FILTER_HISTORY_TIMES_ENABLE, setHistoryTimesBoolParam);
                            Console.WriteLine("设置历史过滤使能: " + setHistoryTimesBool + "；ret: " + retk6);

                            // 获取历史过滤次数
                            IntPtr getHistoryTimesInt = IDGeneralParam_Create();
                            long retk7 = IDDevice_GetParamValue(device, IDGeneralParamsName.ID_PARAM_FILTER_HISTORY_TIMES, getHistoryTimesInt);
                            uint getHistoryTimesIntParam = IDGeneralParam_ToUInt(getHistoryTimesInt);
                            Console.WriteLine("获取历史过滤次数为: " + getHistoryTimesIntParam + "；ret: " + retk7);

                            IntPtr getHistoryTimesBool = IDGeneralParam_Create();
                            long retk8 = IDDevice_GetParamValue(device, IDGeneralParamsName.ID_PARAM_FILTER_HISTORY_TIMES_ENABLE, getHistoryTimesBool);
                            bool getHistoryTimesBoolParam = IDVariable_ToBool(getHistoryTimesBool);
                            Console.WriteLine("获取历史过滤使能为: " + getHistoryTimesBoolParam + "；ret: " + retk8);

                            // 设置阈值过滤
                            uint setThresholdInt = 200;
                            IntPtr setThresholdIntParam = IDGeneralParam_Create_UnsignedInt(setThresholdInt);
                            long retk9 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_FILTER_READ_THRESHOLD, setThresholdIntParam);
                            Console.WriteLine("设置阈值过滤为: " + setThresholdInt + "；ret: " + retk9);

                            bool setThresholdBool = true;
                            IntPtr setThresholdBoolParam = IDGeneralParam_Create_Bool(setThresholdBool);
                            long retk10 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_FILTER_READ_THRESHOLD_ENABLE, setThresholdBoolParam);
                            Console.WriteLine("设置阈值过滤使能: " + setThresholdBool + "；ret: " + retk10);

                            // 获取阈值过滤
                            IntPtr getThresholdInt = IDGeneralParam_Create();
                            long retk11 = IDDevice_GetParamValue(device, IDGeneralParamsName.ID_PARAM_FILTER_READ_THRESHOLD, getThresholdInt);
                            uint getThresholdIntParam = IDGeneralParam_ToUInt(getThresholdInt);
                            Console.WriteLine("获取阈值过滤为: " + getThresholdIntParam + "；ret: " + retk11);

                            IntPtr getThresholdBool = IDGeneralParam_Create();
                            long retk12 = IDDevice_GetParamValue(device, IDGeneralParamsName.ID_PARAM_FILTER_READ_THRESHOLD_ENABLE, getThresholdBool);
                            bool getThresholdBoolParam = IDVariable_ToBool(getThresholdBool);
                            Console.WriteLine("获取阈值过滤使能为: " + getThresholdBoolParam + "；ret: " + retk12);

                            // 去除重复使能
                            bool setRemoveDuplicateBool = true;
                            IntPtr setRemoveDuplicateBoolParam = IDGeneralParam_Create_Bool(setRemoveDuplicateBool);
                            long retk13 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_FILTER_REMOVE_DUPLICATE_ENABLE, setRemoveDuplicateBoolParam);
                            Console.WriteLine("设置去除重复使能: " + setRemoveDuplicateBool + "；ret: " + retk13);

                            IntPtr getRemoveDuplicateBool = IDGeneralParam_Create();
                            long retk14 = IDDevice_GetParamValue(device, IDGeneralParamsName.ID_PARAM_FILTER_REMOVE_DUPLICATE_ENABLE, getRemoveDuplicateBool);
                            bool getRemoveDuplicateBoolParam = IDVariable_ToBool(getRemoveDuplicateBool);
                            Console.WriteLine("获取去除重复使能为: " + getRemoveDuplicateBoolParam + "；ret: " + retk14);

                            // 逐帧过滤使能
                            bool setFrameDuplicateBool = true;
                            IntPtr setFrameDuplicateBoolParam = IDGeneralParam_Create_Bool(setFrameDuplicateBool);
                            long retk15 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_FILTER_FRAME_DUPLICATE_ENABLE, setFrameDuplicateBoolParam);
                            Console.WriteLine("设置逐帧过滤使能: " + setFrameDuplicateBool + "；ret: " + retk15);

                            IntPtr getFrameDuplicateBool = IDGeneralParam_Create();
                            long retk16 = IDDevice_GetParamValue(device, IDGeneralParamsName.ID_PARAM_FILTER_FRAME_DUPLICATE_ENABLE, getFrameDuplicateBool);
                            bool getFrameDuplicateBoolParam = IDVariable_ToBool(getFrameDuplicateBool);
                            Console.WriteLine("获取逐帧过滤使能为: " + getFrameDuplicateBoolParam + "；ret: " + retk16);

                            // 设置角度初始值、偏移值、使能
                            bool setAngleEnableBool = true;
                            IntPtr setAngleEnableBoolParam = IDGeneralParam_Create_Bool(setAngleEnableBool);
                            long retk19 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_FILTER_ANGLE_ENABLE, setAngleEnableBoolParam);
                            Console.WriteLine("设置角度使能: " + setAngleEnableBool + "；ret: " + retk19);

                            uint setAngleInitInt = 30;
                            IntPtr setAngleInitIntParam = IDGeneralParam_Create_UnsignedInt(setAngleInitInt);
                            long retk17 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_FILTER_ANGLE_INIT, setAngleInitIntParam);
                            Console.WriteLine("设置角度初始值为: " + setAngleInitInt + "；ret: " + retk17);

                            uint setAngleOffsetInt = 10;
                            IntPtr setAngleOffsetIntParam = IDGeneralParam_Create_UnsignedInt(setAngleOffsetInt);
                            long retk18 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_FILTER_ANGLE_OFFSET, setAngleOffsetIntParam);
                            Console.WriteLine("设置角度偏移值为: " + setAngleOffsetInt + "；ret: " + retk18);

                            // 获取角度初始值、偏移值、使能
                            IntPtr getAngleInitInt = IDGeneralParam_Create();
                            long retk20 = IDDevice_GetParamValue(device, IDGeneralParamsName.ID_PARAM_FILTER_ANGLE_INIT, getAngleInitInt);
                            uint getAngleInitIntParam = IDGeneralParam_ToUInt(getAngleInitInt);
                            Console.WriteLine("获取角度初始值为: " + getAngleInitIntParam + "；ret: " + retk20);

                            IntPtr getAngleOffsetInt = IDGeneralParam_Create();
                            long retk21 = IDDevice_GetParamValue(device, IDGeneralParamsName.ID_PARAM_FILTER_ANGLE_OFFSET, getAngleOffsetInt);
                            uint getAngleOffsetIntParam = IDGeneralParam_ToUInt(getAngleOffsetInt);
                            Console.WriteLine("获取角度偏移值为: " + getAngleOffsetIntParam + "；ret: " + retk21);

                            IntPtr getAngleEnableBool = IDGeneralParam_Create();
                            long retk22 = IDDevice_GetParamValue(device, IDGeneralParamsName.ID_PARAM_FILTER_ANGLE_ENABLE, getAngleEnableBool);
                            bool getAngleEnableBoolParam = IDVariable_ToBool(getAngleEnableBool);
                            Console.WriteLine("获取角度使能为: " + getAngleEnableBoolParam + "；ret: " + retk22);

                            //码过滤规则设置
                            IDFilterRulesCreate iDFilterRulesCreate = new IDFilterRulesCreate();
                            IDFilterRules iDFilterRules = iDFilterRulesCreate.createIDFilterRules();
                            iDFilterRules.minlength = 123;
                            iDFilterRules.maxlength = 346;
                            iDFilterRules.minvalue = 11;
                            iDFilterRules.maxvalue = 999;

                            iDFilterRules.caseSensitive = true;
                            iDFilterRules.onlyDigital = true;
                            iDFilterRules.onlyAlpha = true;

                            iDFilterRules.startstring = "123";
                            iDFilterRules.endstring = "456";
                            iDFilterRules.constring = "88";
                            iDFilterRules.NotConstring = "3";
                            iDFilterRules.wildcardstring = "11123";

                            long retk23 = IDDevice_SetFilterRules(device, iDFilterRules);
                            Console.WriteLine("设置过滤规则ret:" + retk23);

                            IDFilterInfo filterInfo = new IDFilterInfo();
                            IDFilterRules filterRules = new IDFilterRules();
                            IDDataConfig dataConfig = new IDDataConfig();

                            long retk24 = IDDevice_GetDataconfigAllParams(device, ref filterInfo, ref filterRules, ref dataConfig);
                            bool preventDuplicatEnable = filterInfo.preventDuplicatEnable;
                            bool removeDuplicateEnable = filterInfo.removeDuplicateEnable;
                            bool historyTimesEnable = filterInfo.historyTimesEnable;
                            uint preventDuplicate = filterInfo.preventDuplicate;
                            uint historyTimes = filterInfo.historyTimes;
                            uint readCountThreshold = filterInfo.readCountThreshold;

                            Console.WriteLine("预防重复读取使能:" + preventDuplicatEnable + " ;去除重复使能: " + removeDuplicateEnable + ";历史过滤使能：" + historyTimesEnable
                                + ";预防重复读取时间：" + preventDuplicate + ";历史过滤帧数：" + historyTimes + ";读取次数阈次数：" + readCountThreshold);

                            int minlength = filterRules.minlength;
                            int maxlength = filterRules.maxlength;
                            string constring = filterRules.constring;
                            string wildcardstring = filterRules.wildcardstring;
                            Console.WriteLine("ret:" + retk24 + " 最小条码长度: " + minlength + ";最大条码长度：" + maxlength
                                + ";包含指定字符串：" + constring + ";使用通配符：" + wildcardstring);

                            /******比对控制******/
                            //比对使能
                            bool setComparisonControlBool = true;
                            IntPtr setComparisonControlBoolParam = IDGeneralParam_Create_Bool(setComparisonControlBool);
                            long retk25 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_COMPARE_CONTROL_ENABLE, setComparisonControlBoolParam);
                            Console.WriteLine("设置比对控制使能: " + setComparisonControlBool + "；ret: " + retk25);

                            IntPtr getComparisonControlBool = IDGeneralParam_Create();
                            long retk26 = IDDevice_GetParamValue(device, IDGeneralParamsName.ID_PARAM_COMPARE_CONTROL_ENABLE, getComparisonControlBool);
                            bool getComparisonControlBoolParam = IDVariable_ToBool(getComparisonControlBool);
                            Console.WriteLine("获取比对控制使能为: " + getComparisonControlBoolParam + "；ret: " + retk26);

                            //比对规则
                            uint setComparisonRulesInt = 1;
                            IntPtr setComparisonRulesIntParam = IDGeneralParam_Create_UnsignedInt(setComparisonRulesInt);
                            long retk27 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_COMPARE_RULE, setComparisonRulesIntParam);
                            Console.WriteLine("设置比对规则为: " + setAngleOffsetInt + "；ret: " + retk27);

                            IntPtr getComparisonRulesInt = IDGeneralParam_Create();
                            long retk28 = IDDevice_GetParamValue(device, IDGeneralParamsName.ID_PARAM_COMPARE_RULE, getComparisonRulesInt);
                            uint getComparisonRulesIntParam = IDGeneralParam_ToUInt(getComparisonRulesInt);
                            Console.WriteLine("获取比对规则为 " + getComparisonRulesIntParam + "；ret: " + retk28);

                            //预设数据
                            string setPreDataString = "666YYY";
                            IntPtr setPreDataStringgParam = IDGeneralParam_Create_Char(setPreDataString);
                            long retk29 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_COMPARE_PRESET_DATA, setPreDataStringgParam);
                            Console.WriteLine("设置预设数据内容:" + setPreDataString + " ;ret: " + retk29);

                            IntPtr getPreDataString = IDGeneralParam_Create();
                            long retk30 = IDDevice_GetParamValue(device, IDGeneralParamsName.ID_PARAM_COMPARE_PRESET_DATA, getPreDataString);
                            IntPtr PreDataPtr = IDGeneralParam_ToCharItr(getPreDataString);
                            string getPreDataStringParam = Marshal.PtrToStringAnsi(PreDataPtr);
                            Console.WriteLine("获取预设数据内容:" + getPreDataStringParam + " ;ret: " + retk30);
                            IDGeneralParam_FreeCharItr(PreDataPtr);

                            //起始位置
                            uint setInitialPositionInt = 2;
                            IntPtr setInitialPositionIntParam = IDGeneralParam_Create_UnsignedInt(setInitialPositionInt);
                            long retk31 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_COMPARE_START_POSITION, setInitialPositionIntParam);
                            Console.WriteLine("设置起始位置为: " + setInitialPositionInt + "；ret: " + retk31);

                            IntPtr getInitialPositionInt = IDGeneralParam_Create();
                            long retk32 = IDDevice_GetParamValue(device, IDGeneralParamsName.ID_PARAM_COMPARE_START_POSITION, getInitialPositionInt);
                            uint getInitialPositionIntParam = IDGeneralParam_ToUInt(getInitialPositionInt);
                            Console.WriteLine("获取起始位置为 " + getInitialPositionIntParam + "；ret: " + retk32);

                            //比对位数
                            uint setComparisonNumberInt = 3;
                            IntPtr setComparisonNumberIntParam = IDGeneralParam_Create_UnsignedInt(setComparisonNumberInt);
                            long retk33 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_COMPARE_DIGITS, setComparisonNumberIntParam);
                            Console.WriteLine("设置比对位数为: " + setComparisonNumberInt + "；ret: " + retk33);

                            IntPtr getComparisonNumberInt = IDGeneralParam_Create();
                            long retk34 = IDDevice_GetParamValue(device, IDGeneralParamsName.ID_PARAM_COMPARE_DIGITS, getComparisonNumberInt);
                            uint getComparisonNumberIntParam = IDGeneralParam_ToUInt(getComparisonNumberInt);
                            Console.WriteLine("获取比对位数为 " + getComparisonNumberIntParam + "；ret: " + retk34);

                            /******数据编辑******/
                            //排序规则
                            uint setOrderingRuleInt = 5;
                            IntPtr setOrderingRuleIntParam = IDGeneralParam_Create_UnsignedInt(setOrderingRuleInt);
                            long retk35 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_DATACONFIG_POSITION_RULES, setOrderingRuleIntParam);
                            Console.WriteLine("设置排序规则为: " + setOrderingRuleInt + "；ret: " + retk35);

                            IntPtr getOrderingRuleInt = IDGeneralParam_Create();
                            long retk36 = IDDevice_GetParamValue(device, IDGeneralParamsName.ID_PARAM_DATACONFIG_POSITION_RULES, getOrderingRuleInt);
                            uint getOrderingRuleIntParam = IDGeneralParam_ToUInt(getOrderingRuleInt);
                            Console.WriteLine("获取排序规则为 " + getOrderingRuleIntParam + "；ret: " + retk36);

                            //设置无读补齐
                            string setUnreadString = "NG_6";
                            IntPtr setUnreadStringParam = IDGeneralParam_Create_Char(setUnreadString);
                            long retk37 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_DATACONFIG_NOREAD, setUnreadStringParam);
                            Console.WriteLine("设置无读补齐内容:" + setUnreadString + " ;ret: " + retk37);

                            bool setUnreadBool = true;
                            IntPtr setUnreadBoolParam = IDGeneralParam_Create_Bool(setUnreadBool);
                            long retk38 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_DATACONFIG_NOREAD_ENABLE, setUnreadBoolParam);
                            Console.WriteLine("设置无读补齐使能:" + setUnreadBool + " ;ret: " + retk38);

                            IntPtr getUnreadString = IDGeneralParam_Create();
                            long retk39 = IDDevice_GetParamValue(device, IDGeneralParamsName.ID_PARAM_DATACONFIG_NOREAD, getUnreadString);
                            IntPtr charPtr = IDGeneralParam_ToCharItr(getUnreadString);
                            string getUnreadStringParam = Marshal.PtrToStringAnsi(charPtr);
                            Console.WriteLine("获取无读补齐内容:" + getUnreadStringParam + " ;ret:" + retk39);
                            IDGeneralParam_FreeCharItr(charPtr);

                            IntPtr getUnreadBool = IDGeneralParam_Create();
                            long retk40 = IDDevice_GetParamValue(device, IDGeneralParamsName.ID_PARAM_FILTER_FRAME_DUPLICATE_ENABLE, getUnreadBool);
                            bool getUnreadBoolParam = IDVariable_ToBool(getUnreadBool);
                            Console.WriteLine("获取逐帧过滤使能: " + getUnreadBoolParam + " ;ret: " + retk40);
   
                            //数据处理输出内容
                            string setFormatInfoString = "Format_1";
                            IntPtr setFormatInfoStringParam = IDGeneralParam_Create_Char(setFormatInfoString);
                            long retk41 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_DATACONFIG_FORMAT_INFO, setFormatInfoStringParam);
                            Console.WriteLine("设置数据处理输出内容:" + setFormatInfoString + " ;ret: " + retk41);

                            IntPtr getFormatInfoString = IDGeneralParam_Create();
                            long retk42 = IDDevice_GetParamValue(device, IDGeneralParamsName.ID_PARAM_DATACONFIG_FORMAT_INFO, getFormatInfoString);
                            IntPtr charPtrFormatInfo = IDGeneralParam_ToCharItr(getFormatInfoString);
                            string getFormatInfoStringParam = Marshal.PtrToStringAnsi(charPtrFormatInfo);
                            Console.WriteLine("获取数据处理输出内容:" + getFormatInfoStringParam +  " ;ret:" + retk42);
                            IDGeneralParam_FreeCharItr(charPtrFormatInfo);

                            //起始插入内容
                            string setHeadInfoString = "Header_1";
                            IntPtr setHeadInfoStringParam = IDGeneralParam_Create_Char(setHeadInfoString);
                            long retk43 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_DATACONFIG_HEAD_INFO, setHeadInfoStringParam);
                            Console.WriteLine("设置起始插入内容:" + setHeadInfoString + " ;ret: " + retk43);

                            IntPtr getHeadInfoString = IDGeneralParam_Create();
                            long retk44 = IDDevice_GetParamValue(device, IDGeneralParamsName.ID_PARAM_DATACONFIG_HEAD_INFO, getHeadInfoString);
                            IntPtr charPtrHeadInfo = IDGeneralParam_ToCharItr(getHeadInfoString);
                            string getHeadInfoStringParam = Marshal.PtrToStringAnsi(charPtrHeadInfo);
                            Console.WriteLine("获取起始插入内容:" + getHeadInfoStringParam + " ;ret:" + retk44);
                            IDGeneralParam_FreeCharItr(charPtrHeadInfo);

                            //结尾插入内容
                            string setTailInfoString = "Tail_1";
                            IntPtr setTailInfoStringParam = IDGeneralParam_Create_Char(setTailInfoString);
                            long retk45 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_DATACONFIG_TAIL_INFO, setTailInfoStringParam);
                            Console.WriteLine("设置结尾插入内容:" + setTailInfoString + " ;ret: " + retk45);

                            IntPtr getTailInfoString = IDGeneralParam_Create();
                            long retk46 = IDDevice_GetParamValue(device, IDGeneralParamsName.ID_PARAM_DATACONFIG_TAIL_INFO, getTailInfoString);
                            IntPtr charPtrTailInfo = IDGeneralParam_ToCharItr(getTailInfoString);
                            string getTailInfoStringParam = Marshal.PtrToStringAnsi(charPtrTailInfo);
                            Console.WriteLine("获取结尾插入内容:" +getTailInfoStringParam + " ;ret:" + retk46);
                            IDGeneralParam_FreeCharItr(charPtrTailInfo);

                            //结束回车符使能
                            bool setEnterEnableBool = true;
                            IntPtr setEnterEnableBoolParam = IDGeneralParam_Create_Bool(setEnterEnableBool);
                            long retk47 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_DATACONFIG_ENTER_ENABLE, setEnterEnableBoolParam);
                            Console.WriteLine("设置结束回车符使能:" + setEnterEnableBool + " ;ret: " + retk47);

                            IntPtr getEnterEnableBool = IDGeneralParam_Create();
                            long retk48 = IDDevice_GetParamValue(device, IDGeneralParamsName.ID_PARAM_DATACONFIG_ENTER_ENABLE, getEnterEnableBool);
                            bool getEnterEnableBoolParam = IDVariable_ToBool(getEnterEnableBool);
                            Console.WriteLine("获取结束回车符使能: " + getEnterEnableBoolParam + "；ret: " + retk48);

                            //设置换行符使能
                            bool setLineFeedEnableBool = true;
                            IntPtr setLineFeedEnableBoolParam = IDGeneralParam_Create_Bool(setLineFeedEnableBool);
                            long retk49 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_DATACONFIG_LINEFEED_ENABLE, setLineFeedEnableBoolParam);
                            Console.WriteLine("设置结束换行符使能:" + setLineFeedEnableBool + " ;ret: " + retk49);

                            IntPtr getLineFeedEnableBool = IDGeneralParam_Create();
                            long retk50 = IDDevice_GetParamValue(device, IDGeneralParamsName.ID_PARAM_DATACONFIG_LINEFEED_ENABLE, getLineFeedEnableBool);
                            bool getLineFeedEnableBoolParam = IDVariable_ToBool(getLineFeedEnableBool);
                            Console.WriteLine("获取结束换行符使能: " + getLineFeedEnableBoolParam + "；ret: " + retk50);

                            //发送空结果使能
                            bool setEmptySendEnableBool = true;
                            IntPtr setEmptySendEnableBoolParam = IDGeneralParam_Create_Bool(setEmptySendEnableBool);
                            long retk51 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_DATACONFIG_EMPTY_SEND_ENABLE, setEmptySendEnableBoolParam);
                            Console.WriteLine("设置发送空结果使能:" + setEmptySendEnableBool + " ;ret: " + retk51);

                            IntPtr getEmptySendEnableBool = IDGeneralParam_Create();
                            long retk52 = IDDevice_GetParamValue(device, IDGeneralParamsName.ID_PARAM_DATACONFIG_EMPTY_SEND_ENABLE, getEmptySendEnableBool);
                            bool getEmptySendEnableBoolParam = IDVariable_ToBool(getEmptySendEnableBool);
                            Console.WriteLine("获取发送空结果使能: " + getEmptySendEnableBoolParam + "；ret: " + retk52);

                            //立即输出使能
                            bool setInstantOutputEnableBool = true;
                            IntPtr setInstantOutputEnableBoolParam = IDGeneralParam_Create_Bool(setInstantOutputEnableBool);
                            long retk53 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_DATACONFIG_INSTANT_OUTPUT_ENABLE, setInstantOutputEnableBoolParam);
                            Console.WriteLine("设置立即输出使能:" + setInstantOutputEnableBool + " ;ret: " + retk53);

                            IntPtr getInstantOutputEnableBool = IDGeneralParam_Create();
                            long retk54 = IDDevice_GetParamValue(device, IDGeneralParamsName.ID_PARAM_DATACONFIG_INSTANT_OUTPUT_ENABLE, getInstantOutputEnableBool);
                            bool getInstantOutputEnableBoolParam = IDVariable_ToBool(getInstantOutputEnableBool);
                            Console.WriteLine("获取立即输出使能: " + getInstantOutputEnableBoolParam + "；ret: " + retk54);

                            //逐个发送
                            bool setSendOneByOneEnableBool = true;
                            IntPtr setSendOneByOneEnableBoolParam = IDGeneralParam_Create_Bool(setSendOneByOneEnableBool);
                            long retk55 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_DATACONFIG_ONE_BY_ONE_ENABLE, setSendOneByOneEnableBoolParam);
                            Console.WriteLine("设置立即输出使能:" + setSendOneByOneEnableBool + " ;ret: " + retk55);

                            IntPtr getSendOneByOneEnableBool = IDGeneralParam_Create();
                            long retk56 = IDDevice_GetParamValue(device, IDGeneralParamsName.ID_PARAM_DATACONFIG_ONE_BY_ONE_ENABLE, getSendOneByOneEnableBool);
                            bool getSendOneByOneEnableBoolParam = IDVariable_ToBool(getSendOneByOneEnableBool);
                            Console.WriteLine("获取立即输出使能: " + getSendOneByOneEnableBoolParam + "；ret: " + retk56);

                            uint setSendOneByOnePeriodInt = 102;
                            IntPtr setSendOneByOnePeriodIntParam = IDGeneralParam_Create_UnsignedInt(setSendOneByOnePeriodInt);
                            long retk57 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_DATACONFIG_ONE_BY_ONE_PERIOD, setSendOneByOnePeriodIntParam);
                            Console.WriteLine("设置比对规则为: " + setSendOneByOnePeriodInt + "；ret: " + retk57);

                            IntPtr getSendOneByOnePeriodInt = IDGeneralParam_Create();
                            long retk58 = IDDevice_GetParamValue(device, IDGeneralParamsName.ID_PARAM_DATACONFIG_ONE_BY_ONE_PERIOD, getSendOneByOnePeriodInt);
                            uint getSendOneByOnePeriodIntParam = IDGeneralParam_ToUInt(getSendOneByOnePeriodInt);
                            Console.WriteLine("获取比对规则为 " + getSendOneByOnePeriodIntParam + "；ret: " + retk58);

                            break;

                        case 12:
                            /******输入/输出******/
                            IDTriggerParamsCreate iDTriggerParamsCreate = new IDTriggerParamsCreate();
                            IDTriggerParams triggerParams = iDTriggerParamsCreate.createIDTriggerParams();
                            IDHardwareTriggerCreate iDHardwareTriggerCreate = new IDHardwareTriggerCreate();
                            IDHardwareTrigger hardwareTrigger = iDHardwareTriggerCreate.createIDHardwareTrigger();
                            IDTcpServerTriggerCreate iDTcpServerTriggerCreate = new IDTcpServerTriggerCreate();
                            IDTcpServerTrigger tcpserverTrigger = iDTcpServerTriggerCreate.createIDTcpServerTrigger();
                            IDTcpClientTriggerCreate iDTcpClientTriggerCreate = new IDTcpClientTriggerCreate();
                            IDTcpClientTrigger tcpclientTriggers = iDTcpClientTriggerCreate.createIDTcpClientTrigger();
                            IDSerialPortTriggerCreate iDSerialPortTriggerCreate = new IDSerialPortTriggerCreate();
                            IDSerialPortTrigger serialPortTrigger = iDSerialPortTriggerCreate.createIDSerialPortTrigger();
                            IDUDPTriggerCreate iDUDPTriggerCreate = new IDUDPTriggerCreate();
                            IDUDPTrigger udpTrigger = iDUDPTriggerCreate.createIDUDPTrigger();

                            long retl = IDDevice_GetTriggerAllParams(device, ref triggerParams, ref hardwareTrigger, ref tcpserverTrigger, ref tcpclientTriggers
                                , ref serialPortTrigger, ref udpTrigger);
                            Console.WriteLine("ret: " + retl);
                            if (triggerParams.triggerStatus)
                            {
                                Console.WriteLine("触发模式开启");

                                Console.WriteLine(triggerParams.triggerModel);
                                switch (triggerParams.triggerModel)
                                {

                                    case IDTriggerModel.ID_TRIGGER_HOLD_MODEL_SINGLE_FRAME:
                                        Console.WriteLine("当前模式: 单帧触发");
                                        break;
                                    case IDTriggerModel.ID_TRIGGER_HOLD_MODEL_MULTI_FRAME:
                                        Console.WriteLine($"当前模式: 多帧触发 (采集帧数: {triggerParams.triggerFrames})");
                                        break;
                                    case IDTriggerModel.ID_TRIGGER_HOLD_MODEL_HOLD:
                                        Console.WriteLine("当前模式: 触发保持");
                                        break;
                                    case IDTriggerModel.ID_TRIGGER_HOLD_MODEL_READ_SUCCESS:
                                        Console.WriteLine($"当前模式: 读取成功输出 (目标条码数: {triggerParams.triggerCodeNum})");
                                        if (triggerParams.statisticByCodeNum)
                                        {
                                            Console.WriteLine("已启用码数目统计");
                                        }
                                        break;
                                    default:
                                        Console.WriteLine("未知触发模式");
                                        break;

                                }
                            }
                            else
                            {
                                Console.WriteLine("触发模式关闭");
                            }

                            /******设置触发使能******/
                            bool TriggerBool = true;
                            IntPtr TriggerBoolPort = IDGeneralParam_Create_Bool(TriggerBool);
                            long retl1 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_TRIGGER_STATUS, TriggerBoolPort);
                            Console.WriteLine("设置触发使能: " + TriggerBool + " ret：" + retl1);

                            uint TriggerDelayInt = 102;
                            IntPtr TriggerDelayIntPort = IDGeneralParam_Create_UnsignedInt(TriggerDelayInt);
                            long retl2 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_TRIGGER_DELAY, TriggerDelayIntPort);
                            Console.WriteLine("设置触发延时: " + TriggerDelayInt + " ret：" + retl2);

                            /******设置触发源******/
                            IDTriggerSource m_iDTriggerSource; //触发源
                            uint TriggerSourceInt = 3;
                            IntPtr TriggerSourceIntPort = IDGeneralParam_Create_UnsignedInt(TriggerSourceInt);
                            long retl3 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_TRIGGER_SOURCE, TriggerSourceIntPort);
                            Console.WriteLine("设置触发源: " + TriggerSourceInt + " ret：" + retl3);

                            /*uint TriggerEscapeTimeInt = 101;
                            IntPtr TriggerEscapeTimeIntPort = IDGeneralParam_Create_UnsignedInt(TriggerEscapeTimeInt);
                            long retl4 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_HARDWARE_TRIGGER_DEBOUNCETIME, TriggerEscapeTimeIntPort);
                            Console.WriteLine("设置消抖时间: " + TriggerSourceInt + " ret：" + retl4);

                            uint TriggerPolarityInt = 2;      //上升沿
                            IntPtr TriggerPolarityIntPort = IDGeneralParam_Create_UnsignedInt(TriggerPolarityInt);
                            long retl5 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_HARDWARE_TRIGGER_POLARITY, TriggerPolarityIntPort);
                            Console.WriteLine("设置触发极性: " + TriggerSourceInt + " ret：" + retl15);*/

                            uint tcpServerPort = 1066;
                            IntPtr UinttcpServerPort = IDGeneralParam_Create_UnsignedInt(tcpServerPort);
                            long retl6 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_TCPSEVER_TRIGGER_PORT, UinttcpServerPort);
                            Console.WriteLine("设置TCP服务器端口为: " + " " + tcpServerPort + " ret：" + retl6);

                            string TcpStartTriggerString = "starty";
                            IntPtr TcpStartTriggerStringParam = IDGeneralParam_Create_Char(TcpStartTriggerString);
                            long retl7 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_TCPSEVER_TRIGGER_START_CMD, TcpStartTriggerStringParam);
                            Console.WriteLine("开始触发指令：" + TcpStartTriggerString + " ;ret: " + retl7);

                            string TcpStopTriggerString = "stopu";
                            IntPtr TcpStopTriggerStringParam = IDGeneralParam_Create_Char(TcpStopTriggerString);
                            long retl8 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_TCPSEVER_TRIGGER_STOP_CMD, TcpStopTriggerStringParam);
                            Console.WriteLine("停止触发指令：" + TcpStopTriggerString + " ;ret: " + retl8);

                            IntPtr CreatetcpServerPort = IDGeneralParam_Create();
                            long retl9 = IDDevice_GetParamValue(device, IDGeneralParamsName.ID_PARAM_TCPSEVER_TRIGGER_PORT, CreatetcpServerPort);
                            uint port = IDGeneralParam_ToUInt(CreatetcpServerPort);
                            Console.WriteLine("获取TCP服务器端口为: " + port + " " + "ret：" + retl9);


                            /******设置IO引脚******/
                            //输入
                            uint aa = 0;
                            uint bb = 2;

                            iDDIParams.inputSource = IDDiInputSource.INPUT_SOURCE_TRIGGER_C;
                            long retl10 = IDDevice_SetDIParam(device, aa, ref iDDIParams);
                            iDDIParams.inputSource = IDDiInputSource.INPUT_SOURCE_PRESET_COMPARE_C;
                            long retl11 = IDDevice_SetDIParam(device, bb, ref iDDIParams);
                            Console.WriteLine("设置DI输入，ret:" + retl10 + ";ret:" + retl11);

                            IDDIParams getIDDIParams = new IDDIParams();
                            for (uint i = 0; i < 3; i++)
                            {
                                long retl12 = getIOConfigInputParamsInfo(device, i, ref getIDDIParams);

                                Console.WriteLine("DI获取状态ret：" + retl12 + "; DI引脚:" + getIDDIParams.pin + "; 输入源:" + getIDDIParams.inputSource);
                            }

                            //输出
                            uint pinInt = 2;
                            long retl13 = getIOConfigOutputParamsInfo(device, pinInt, ref iDDOParams);
                            Console.WriteLine("获取输出DO,ret :" + retl13);
                            Console.WriteLine("DO引脚 :" + iDDOParams.pin);
                            Console.WriteLine("DO状态 :" + iDDOParams.status);
                            Console.WriteLine("DO电平 :" + iDDOParams.doModel);
                            Console.WriteLine("持续时间 :" + iDDOParams.durationTime + "ms");
                            Console.WriteLine("DO状态 :" + iDDOParams.status);
                            Console.WriteLine("DO事件源 :" + iDDOParams.doSource);
                            Console.WriteLine("DO条件 :" + iDDOParams.condition);

                            Console.WriteLine("----------------------");
                            iDDOParams.pin = pinInt;
                            iDDOParams.status = 1;
                            iDDOParams.doModel = 1;
                            iDDOParams.durationTime = 197;
                            iDDOParams.doSource = IDDoEventSource.EVENT_SOURCE_READ_SUCCESS_C;

                            long retl14 = IDDevice_SetDOParam(device, pinInt, iDDOParams);
                            Console.WriteLine("设置IO引脚，ret :" + retl14);

                            long rel8 = IDDevice_DownLoadCurrentSolution(device);       //保存方案

                            //校验结果
                            long retl15 = getIOConfigOutputParamsInfo(device, pinInt, ref iDDOParams);
                            Console.WriteLine("ret :" + retl15);
                            Console.WriteLine("DO引脚 :" + iDDOParams.pin);
                            Console.WriteLine("DO状态 :" + iDDOParams.status);
                            Console.WriteLine("DO电平 :" + iDDOParams.doModel);
                            Console.WriteLine("持续时间 :" + iDDOParams.durationTime + "ms");
                            Console.WriteLine("DO状态 :" + iDDOParams.status);
                            Console.WriteLine("DO事件源 :" + iDDOParams.doSource);
                            Console.WriteLine("DO条件 :" + iDDOParams.condition);
                            break;

                        case 13:
                            /******通讯配置******/
                            //Tcp服务端输出
                            bool TcpServerEnabledBool = true;
                            IntPtr TcpServerEnabledBoolParam = IDGeneralParam_Create_Bool(TcpServerEnabledBool);
                            long retm1 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_TCPSEVER_ENABLE, TcpServerEnabledBoolParam);
                            Console.WriteLine("tcp服务端输出使能：" + TcpServerEnabledBool + " ;ret: " + retm1);

                            uint TcpServerPortInt = 1026;
                            IntPtr TcpServerPortIntParam = IDGeneralParam_Create_UnsignedInt(TcpServerPortInt);
                            long retm2 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_TCPSEVER_PORT, TcpServerPortIntParam);
                            Console.WriteLine("tcp服务端输出端口：" + TcpServerPortInt + " ;ret: " + retm2);

                            //TCP客户端输出
                            uint TcpClientPortInt = 1027;
                            IntPtr TcpClientPortIntParam = IDGeneralParam_Create_UnsignedInt(TcpClientPortInt);
                            long retm3 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_TCPCLIENT_PORT, TcpClientPortIntParam);
                            Console.WriteLine("tcp客户端输出端口：" + TcpClientPortInt + " ;ret: " + retm3);

                            string TcpClientIpAddress = "192.168.3.163";
                            IntPtr TcpClientIpAddressParam = IDGeneralParam_Create_Char(TcpClientIpAddress);
                            long retm4 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_TCPCLIENT_IP, TcpClientIpAddressParam);
                            Console.WriteLine("tcp客户端输出地址：" + TcpClientIpAddress + " ;ret: " + retm4);

                            bool TcpClientHeartbeatEnabledBool = true;
                            IntPtr TcpClientHeartbeatEnabledBoolParam = IDGeneralParam_Create_Bool(TcpClientHeartbeatEnabledBool);
                            long retm5 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_TCPCLIENT_HEARTBEAT_ENABLE, TcpClientHeartbeatEnabledBoolParam);
                            Console.WriteLine("tcp客户端心跳使能：" + TcpClientHeartbeatEnabledBool + " ;ret: " + retm5);

                            string TcpClientHeartbeatCmd = "PING";
                            IntPtr TcpClientHeartbeatCmdParam = IDGeneralParam_Create_Char(TcpClientHeartbeatCmd);
                            long retm6 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_TCPCLIENT_HEARTBEAT_CMD, TcpClientHeartbeatCmdParam);
                            Console.WriteLine("tcp客户端心跳指令：" + TcpClientHeartbeatCmd + " ;ret: " + retm6);

                            uint TcpClientHeartbeatPeriodInt = 300;
                            IntPtr TcpClientHeartbeatPeriodIntParam = IDGeneralParam_Create_UnsignedInt(TcpClientHeartbeatPeriodInt);
                            long retm7 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_TCPCLIENT_HEARTBEAT_PERIOD, TcpClientHeartbeatPeriodIntParam);
                            Console.WriteLine("tcp客户端心跳周期：" + TcpClientHeartbeatPeriodInt + "秒 ;ret: " + retm7);

                            bool TcpClientHexEnabledBool = true;
                            IntPtr TcpClientHexEnabledBoolParam = IDGeneralParam_Create_Bool(TcpClientHexEnabledBool);
                            long retm8 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_TCPCLIENT_HEX_ENABLE, TcpClientHexEnabledBoolParam);
                            Console.WriteLine("tcp客户端16进制使能：" + TcpClientHexEnabledBool + " ;ret: " + retm8);

                            bool TcpClientEnabledBool = true;
                            IntPtr TcpClientEnabledBoolParam = IDGeneralParam_Create_Bool(TcpClientEnabledBool);
                            long retm9 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_TCPCLIENT_ENABLE, TcpClientEnabledBoolParam);
                            Console.WriteLine("tcp客户端输出使能：" + TcpClientEnabledBool + " ;ret: " + retm9);

                            //UDP通讯
                            bool UdpPortBool = true;
                            IntPtr UdpPortBoolParam = IDGeneralParam_Create_Bool(UdpPortBool);
                            long retm10 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_UDP_CONFIG_ENABLE, UdpPortBoolParam);
                            Console.WriteLine("UDP输出使能：" + UdpPortBool + " ;ret: " + retm10);

                            uint UdpPortInt = 2008;
                            IntPtr UdpPortIntParam = IDGeneralParam_Create_UnsignedInt(UdpPortInt);
                            long retm11 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_UDP_CONFIG_PORT, UdpPortIntParam);
                            Console.WriteLine("设置的UDP下标是：" + UdpPortInt + " ;ret: " + retm11);

                            //串口通讯
                            bool SerialPortBool = true;
                            IntPtr SerialPortBoolParam = IDGeneralParam_Create_Bool(SerialPortBool);
                            long retm12 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_SERIALPORT_ENABLE, SerialPortBoolParam);
                            Console.WriteLine("串口输出使能：" + SerialPortBool + " ;ret: " + retm12);

                            uint PorterRateInt = 2;
                            IntPtr PorterRateIntParam = IDGeneralParam_Create_UnsignedInt(PorterRateInt);
                            long retm13 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_SERIALPORT_BAUDRATE, PorterRateIntParam);
                            Console.WriteLine("串口设置的波特率下标是：" + PorterRateInt + " ;ret: " + retm13);

                            uint StopBitInt = 1;
                            IntPtr StopBitIntParam = IDGeneralParam_Create_UnsignedInt(StopBitInt);
                            long retm14 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_SERIALPORT_STOPBITS, StopBitIntParam);
                            Console.WriteLine("串口设置的停止位下标是：" + StopBitInt + " ;ret: " + retm14);

                            uint ParityBitInt = 1;
                            IntPtr ParityBitIntParam = IDGeneralParam_Create_UnsignedInt(ParityBitInt);
                            long retm15 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_SERIALPORT_PARITY, ParityBitIntParam);
                            Console.WriteLine("串口设置的奇偶校验位下标是：" + ParityBitInt + " ;ret: " + retm15);

                            uint DataBitInt = 2;
                            IntPtr DataBitIntParam = IDGeneralParam_Create_UnsignedInt(DataBitInt);
                            long retm16 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_SERIALPORT_DATABIT, DataBitIntParam);
                            Console.WriteLine("串口设置的数据位下标是：" + DataBitInt + " ;ret: " + retm16);

                            //EIP通讯
                            bool EipCommunicationBool = true;
                            IntPtr EipCommunicationBoolParam = IDGeneralParam_Create_Bool(EipCommunicationBool);
                            long retm17 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_EIP_ENABLE, EipCommunicationBoolParam);
                            Console.WriteLine("EIP通讯使能：" + EipCommunicationBool + " ;ret: " + retm17);

                            uint InputComponentInt = 201;
                            IntPtr InputComponentIntParam = IDGeneralParam_Create_UnsignedInt(InputComponentInt);
                            long retm18 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_EIP_INPUT_SIZE, InputComponentIntParam);
                            Console.WriteLine("EIP输入组件大小：" + InputComponentInt + " ;ret: " + retm18);

                            uint OutputComponentInt = 202;
                            IntPtr OutputComponentIntParam = IDGeneralParam_Create_UnsignedInt(OutputComponentInt);
                            long retm19 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_EIP_OUTPUT_SIZE, OutputComponentIntParam);
                            Console.WriteLine("EIP输出组件大小：" + OutputComponentInt + " ;ret: " + retm19);

                            bool ByteSwapBool = true;
                            IntPtr ByteSwapBoolParam = IDGeneralParam_Create_Bool(ByteSwapBool);
                            long retm20 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_EIP_RESULT_SWAP_ENABLE, ByteSwapBoolParam);
                            Console.WriteLine("EIP结果字节交换使能：" + ByteSwapBool + " ;ret: " + retm20);

                            uint EipResultTimeoutInt = 2002;
                            IntPtr EipResultTimeoutIntParam = IDGeneralParam_Create_UnsignedInt(EipResultTimeoutInt);
                            long retm21 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_EIP_RESULT_TIMEOUT, EipResultTimeoutIntParam);
                            Console.WriteLine("EIP结果超时(毫秒)：" + EipResultTimeoutInt + " ;ret: " + retm21);

                            //modbus通讯
                            bool ModbusCommunicationBool = true;
                            IntPtr ModbusCommunicationBoolParam = IDGeneralParam_Create_Bool(ModbusCommunicationBool);
                            long retm22 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_MODBUS_ENABLE, ModbusCommunicationBoolParam);
                            Console.WriteLine("Modbus通讯使能：" + ModbusCommunicationBool + " ;ret: " + retm22);

                            uint ModbusSetUpInt = 0;    //0主  1从
                            IntPtr ModbusSetUpIntParam = IDGeneralParam_Create_UnsignedInt(ModbusSetUpInt);
                            long retm23 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_MODBUS_ROLE, ModbusSetUpIntParam);
                            Console.WriteLine("Modbus选择主从：" + ModbusSetUpInt + " ;ret: " + retm23);

                            uint ModbusPlacementInt = 0;    //0 tcp ;  1 COM-RTU
                            IntPtr ModbusPlacementIntParam = IDGeneralParam_Create_UnsignedInt(ModbusPlacementInt);
                            long retm24 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_MODBUS_CONNECTIONTYPE, ModbusPlacementIntParam);
                            Console.WriteLine("Modbus连接方式：" + ModbusPlacementInt + " ;ret: " + retm24);

                            string ModbusTCPIpString = "192.168.3.103";
                            IntPtr ModbusTCPIpStringParam = IDGeneralParam_Create_Char(ModbusTCPIpString);
                            long retm25 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_MODBUS_TCPSEVER_IP, ModbusTCPIpStringParam);
                            Console.WriteLine("Modbus服务器IP：" + ModbusTCPIpString + " ;ret: " + retm25);

                            uint ModbusTCPPortInt = 516;
                            IntPtr ModbusTCPPortIntParam = IDGeneralParam_Create_UnsignedInt(ModbusTCPPortInt);
                            long retm26 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_MODBUS_TCPSEVER_PORT, ModbusTCPPortIntParam);
                            Console.WriteLine("Modbus服务器端口：" + ModbusTCPPortInt + " ;ret: " + retm26);

                            uint ModbusTimeoutInt = 4001;
                            IntPtr ModbusTimeoutIntParam = IDGeneralParam_Create_UnsignedInt(ModbusTimeoutInt);
                            long retm27 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_MODBUS_TIMEOUT, ModbusTimeoutIntParam);
                            Console.WriteLine("Modbus超时：" + ModbusTimeoutInt + " ;ret: " + retm27);

                            uint ModbusRetryInt = 301;
                            IntPtr ModbusRetryIntParam = IDGeneralParam_Create_UnsignedInt(ModbusRetryInt);
                            long retm28 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_MODBUS_RETRIES_NUM, ModbusRetryIntParam);
                            Console.WriteLine("Modbus重试次数：" + ModbusTimeoutInt + " ;ret: " + retm28);

                            uint ModbusFunctionInt = 0;
                            IntPtr ModbusFunctionIntParam = IDGeneralParam_Create_UnsignedInt(ModbusFunctionInt);
                            long retm29 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_MODBUS_FUNCATION, ModbusFunctionIntParam);
                            Console.WriteLine("Modbus表格：" + ModbusFunctionInt + " ;ret: " + retm29);

                            uint ModbusServerAddress = 2;
                            IntPtr ModbusServerAddressParam = IDGeneralParam_Create_UnsignedInt(ModbusServerAddress);
                            long retm30 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_MODBUS_SERVER_ADDRESS, ModbusServerAddressParam);
                            Console.WriteLine("Modbus服务器地址：" + ModbusServerAddress + " ;ret: " + retm30);

                            uint ModbusStartAddressInt = 66;
                            IntPtr ModbusStartAddressIntParam = IDGeneralParam_Create_UnsignedInt(ModbusStartAddressInt);
                            long retm31 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_MODBUS_STARTADDRESS, ModbusStartAddressIntParam);
                            Console.WriteLine("Modbus开始地址：" + ModbusStartAddressInt + " ;ret: " + retm31);

                            bool ModbusResultSwapEnableBool = true;
                            IntPtr ModbusResultSwapEnableBoolParam = IDGeneralParam_Create_Bool(ModbusResultSwapEnableBool);
                            long retm32 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_MODBUS_RESULT_SWAP_ENABLE, ModbusResultSwapEnableBoolParam);
                            Console.WriteLine("Modbus结果交换使能：" + ModbusResultSwapEnableBool + " ;ret: " + retm32);

                            uint ModbusResultTimeoutInt = 2000;
                            IntPtr ModbusResultTimeoutIntParam = IDGeneralParam_Create_UnsignedInt(ModbusResultTimeoutInt);
                            long retm33 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_MODBUS_RESULT_TIMEOUT, ModbusResultTimeoutIntParam);
                            Console.WriteLine("Modbus结果超时时间：" + ModbusResultTimeoutInt + " ;ret: " + retm33);

                            //profinet协议
                            bool ProfinetCommunicationBool = true;
                            IntPtr ProfinetCommunicationBoolParam = IDGeneralParam_Create_Bool(ProfinetCommunicationBool);
                            long retm34 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_PROFINET_ENABLE, ProfinetCommunicationBoolParam);
                            Console.WriteLine("Profinet通讯使能：" + ProfinetCommunicationBool + " ;ret: " + retm34);

                            string ProfinetNameString = "pn668";
                            IntPtr ProfinetNameStringParam = IDGeneralParam_Create_Char(ProfinetNameString);
                            long retm35 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_PROFINET_NAME, ProfinetNameStringParam);
                            Console.WriteLine("Profinet配置名：" + ProfinetNameString + " ;ret: " + retm35);

                            bool ProfinetDataExchangeBool = true;
                            IntPtr ProfinetDataExchangeBoolParam = IDGeneralParam_Create_Bool(ProfinetDataExchangeBool);
                            long retm36 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_PROFINET_RESULT_SWAP_ENABLE, ProfinetDataExchangeBoolParam);
                            Console.WriteLine("Profinet数据交换使能：" + ProfinetDataExchangeBool + " ;ret: " + retm36);

                            uint ProfinetResultTimedOutInt = 1016;
                            IntPtr ProfinetResultTimedOutIntParam = IDGeneralParam_Create_UnsignedInt(ProfinetResultTimedOutInt);
                            long retm37 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_PROFINET_RESULT_TIMEOUT, ProfinetResultTimedOutIntParam);
                            Console.WriteLine("Profinet结果超时：" + ProfinetResultTimedOutInt + " ;ret: " + retm37);

                            uint ProfinetDataSizeInt = 2;
                            IntPtr ProfinetDataSizeIntParam = IDGeneralParam_Create_UnsignedInt(ProfinetDataSizeInt);
                            long retm38 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_PROFINET_RESULT_MODEL_SIZE, ProfinetDataSizeIntParam);
                            Console.WriteLine("Profinet结果大小：" + ProfinetDataSizeInt + " ;ret: " + retm38);

                            //MC协议
                            bool McCommunicationBool = true;
                            IntPtr McCommunicationBoolParam = IDGeneralParam_Create_Bool(McCommunicationBool);
                            long retm39 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_MC_CONFIG_ENABLE, McCommunicationBoolParam);
                            Console.WriteLine("MC通讯使能：" + McCommunicationBool + " ;ret: " + retm39);

                            string McPlcModelString = "2";
                            IntPtr McPlcModelStringParam = IDGeneralParam_Create_Char(McPlcModelString);
                            long retm40 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_MC_CONFIG_BRAND_MODEL, McPlcModelStringParam);
                            Console.WriteLine("MC上位机型号：" + McPlcModelString + " ;ret: " + retm40);

                            string McdataFormatString = "1";
                            IntPtr McdataFormatStringParam = IDGeneralParam_Create_Char(McdataFormatString);
                            long retm41 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_MC_CONFIG_DATA_FORMAT, McdataFormatStringParam);
                            Console.WriteLine("MC数据格式：" + McdataFormatString + " ;ret: " + retm41);

                            string McTCPIpString = "192.168.3.163";
                            IntPtr McTCPIpStringParam = IDGeneralParam_Create_Char(McTCPIpString);
                            long retm42 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_MC_CONFIG_IP_ADDRESS, McTCPIpStringParam);
                            Console.WriteLine("MC服务器IP：" + McTCPIpString + " ;ret: " + retm42);

                            uint McTcpIpPortInt = 5011;
                            IntPtr McTcpIpPortIntParam = IDGeneralParam_Create_UnsignedInt(McTcpIpPortInt);
                            long retm43 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_MC_CONFIG_PORT, McTcpIpPortIntParam);
                            Console.WriteLine("MC服务器端口：" + McTcpIpPortInt + " ;ret: " + retm43);

                            uint McStartingAddressInt = 43;
                            IntPtr McStartingAddressIntParam = IDGeneralParam_Create_UnsignedInt(McStartingAddressInt);
                            long retm44 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_MC_CONFIG_START_ADDRESS, McStartingAddressIntParam);
                            Console.WriteLine("MC开始地址：" + McStartingAddressInt + " ;ret: " + retm44);

                            bool McDataExchangeBool = true;
                            IntPtr McDataExchangeBoolParam = IDGeneralParam_Create_Bool(McDataExchangeBool);
                            long retm45 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_MC_CONFIG_RESULT_SWAP, McDataExchangeBoolParam);
                            Console.WriteLine("MC数据交换使能：" + McDataExchangeBool + " ;ret: " + retm45);

                            uint McDataSizeInt = 205;
                            IntPtr McDataSizeIntParam = IDGeneralParam_Create_UnsignedInt(McDataSizeInt);
                            long retm46 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_MC_CONFIG_RESULT_SIZE, McDataSizeIntParam);
                            Console.WriteLine("MC结果大小：" + McDataSizeInt + " ;ret: " + retm46);

                            uint McResultTimedOutInt = 1009;
                            IntPtr McResultTimedOutIntParam = IDGeneralParam_Create_UnsignedInt(McResultTimedOutInt);
                            long retm47 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_MC_CONFIG_RESULT_TIMEOUT, McResultTimedOutIntParam);
                            Console.WriteLine("MC结果超时：" + McResultTimedOutInt + " ;ret: " + retm47);

                            //Fins协议
                            bool FinsCommunicationBool = true;
                            IntPtr FinsCommunicationBoolParam = IDGeneralParam_Create_Bool(FinsCommunicationBool);
                            long retm48 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_FINS_ENABLE, FinsCommunicationBoolParam);
                            Console.WriteLine("Fins通讯使能：" + FinsCommunicationBool + " ;ret: " + retm48);

                            bool FinsTcpCommunicationBool = true;
                            IntPtr FinsTcpCommunicationBoolParam = IDGeneralParam_Create_Bool(FinsTcpCommunicationBool);
                            long retm49 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_FINS_IS_TCP, FinsTcpCommunicationBoolParam);
                            Console.WriteLine("Fins通讯协议选择：" + FinsTcpCommunicationBool + " ;ret: " + retm49);

                            string FinsTCPIpString = "192.168.3.163";
                            IntPtr FinsTCPIpStringParam = IDGeneralParam_Create_Char(FinsTCPIpString);
                            long retm50 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_FINS_IP, FinsTCPIpStringParam);
                            Console.WriteLine("Fins服务器IP：" + FinsTCPIpString + " ;ret: " + retm50);

                            uint FinsTcpIpPortInt = 5011;
                            IntPtr FinsTcpIpPortIntParam = IDGeneralParam_Create_UnsignedInt(FinsTcpIpPortInt);
                            long retm51 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_FINS_PROT, FinsTcpIpPortIntParam);
                            Console.WriteLine("Fins服务器端口：" + FinsTcpIpPortInt + " ;ret: " + retm51);

                            uint FinsStartingAddressInt = 58;
                            IntPtr FinsStartingAddressIntParam = IDGeneralParam_Create_UnsignedInt(FinsStartingAddressInt);
                            long retm52 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_FINS_STARTADDRESS, FinsStartingAddressIntParam);
                            Console.WriteLine("Fins开始地址：" + FinsStartingAddressInt + " ;ret: " + retm52);

                            bool FinsDataExchangeBool = true;
                            IntPtr FinsDataExchangeBoolParam = IDGeneralParam_Create_Bool(FinsDataExchangeBool);
                            long retm53 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_FINS_RESULT_SWAP_ENABLE, FinsDataExchangeBoolParam);
                            Console.WriteLine("MC数据交换使能：" + FinsDataExchangeBool + " ;ret: " + retm53);

                            uint FinsDataSizeInt = 205;
                            IntPtr FinsDataSizeIntParam = IDGeneralParam_Create_UnsignedInt(FinsDataSizeInt);
                            long retm54 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_FINS_RESULT_SIZE, FinsDataSizeIntParam);
                            Console.WriteLine("MC结果大小：" + FinsDataSizeInt + " ;ret: " + retm54);

                            uint FinsResultTimedOutInt = 1009;
                            IntPtr FinsResultTimedOutIntParam = IDGeneralParam_Create_UnsignedInt(FinsResultTimedOutInt);
                            long retm55 = IDDevice_SetParamValue(device, IDGeneralParamsName.ID_PARAM_OUTPUT_FINS_RESULT_TIMEOUT, FinsResultTimedOutIntParam);
                            Console.WriteLine("MC结果超时：" + FinsResultTimedOutInt + " ;ret: " + retm55);

                            /******获取通讯参数******/
                            IDTcpServerCommunicationCreate iDTcpServerCommunicationCreate = new IDTcpServerCommunicationCreate();
                            IDTcpServerCommunication temIDTcpServerCommunication = iDTcpServerCommunicationCreate.createIDTcpServerCommunication();
                            IDTcpClientCommunication temIDTcpClientCommunication = new IDTcpClientCommunication();
                            IDSerialPortCommunication temIDSerialPortCommunication = new IDSerialPortCommunication();           //串口
                            IDKeyboardConfig temIDKeyboardConfig = new IDKeyboardConfig();
                            IDEipConfig temIDEipConfig = new IDEipConfig();
                            IDModbusConfig temIDModbusConfig = new IDModbusConfig();
                            IDProfinetConfig temIDProfinetConfig = new IDProfinetConfig();
                            IDFtpConfig temIDFtpConfig = new IDFtpConfig();
                            IDWebpageConfigCreate iDWebpageConfigCreate = new IDWebpageConfigCreate();
                            IDWebpageConfig temIDWebpageConfig = iDWebpageConfigCreate.createIDWebpageConfig();
                            IDFinsConfig temIDFinsConfig = new IDFinsConfig();
                            IDHttpConfig temIDHttpConfig = new IDHttpConfig();
                            IDNetworkingConfigCreate iDNetworkingConfigCreate = new IDNetworkingConfigCreate();
                            IDNetworkingConfig temIDNetworkingConfig = iDNetworkingConfigCreate.createIDNetworkingConfig();
                            IDMcConfig temIDMcConfig = new IDMcConfig();
                            IDUdpConfig temIDIDUdpConfig = new IDUdpConfig();    


                            long retm = IDDevice_GetCommunicationAllParams_V2(device,
                                ref temIDTcpServerCommunication,
                                ref temIDTcpClientCommunication,
                                ref temIDSerialPortCommunication,
                                ref temIDKeyboardConfig,
                                ref temIDEipConfig,
                                ref temIDModbusConfig,
                                ref temIDProfinetConfig,
                                ref temIDFtpConfig,
                                ref temIDWebpageConfig,
                                ref temIDFinsConfig,
                                ref temIDHttpConfig,
                                ref temIDNetworkingConfig,
                                ref temIDMcConfig,
                                ref temIDIDUdpConfig
                                );
                            Console.WriteLine("**********************************************************************");
                            Console.WriteLine("获取通信部分参数ret:" + retm);
                            Console.WriteLine("TCP服务器输出使能：" + temIDTcpServerCommunication.status + ",端口：" + temIDTcpServerCommunication.port);
                            Console.WriteLine("TCP客户端输出使能：" + temIDTcpClientCommunication.status + ",ip：" + temIDTcpClientCommunication.ipAdress + ",端口：" + temIDTcpClientCommunication.port
                                + ",心跳使能：" + temIDTcpClientCommunication.heartBeatEnable + ",心跳指令：" + temIDTcpClientCommunication.heartBeatCmd + ",心跳周期：" + temIDTcpClientCommunication.heartBeatPeriod);
                            Console.WriteLine("串口通讯输出使能：" + temIDSerialPortCommunication.status + ",波特率：" + temIDSerialPortCommunication.baudRate + ",校验位：" + temIDSerialPortCommunication.parity
                                + ",数据位：" + temIDSerialPortCommunication.databits + ",停止位：" + temIDSerialPortCommunication.stopbits);
                            Console.WriteLine("EIP使能：" + temIDEipConfig.enable + ",输入组件：" + temIDEipConfig.inputSize + ",输出组件：" + temIDEipConfig.outputSize
                                + ",结果超时：" + temIDEipConfig.resultTimeout);
                            Console.WriteLine("modbus使能：" + temIDModbusConfig.status + ",主从：" + temIDModbusConfig.role + ",连接类型：" + temIDModbusConfig.connectionType
                                + ",从站端口：" + temIDModbusConfig.tcpPort + ",超时：" + temIDModbusConfig.timeout + ",服务器地址：" + temIDModbusConfig.serverAddress + ",开始地址："
                                + temIDModbusConfig.startAddress + ",结果字节交换：" + temIDModbusConfig.resultSwap + ",结果超时：" + temIDModbusConfig.resultTimeout);
                            Console.WriteLine("profinet使能：" + temIDProfinetConfig.enable + ",配置名：" + temIDProfinetConfig.ipAddress + ",结果超时：" + temIDProfinetConfig.resultTimeout);
                            Console.WriteLine("网页端输出状态：" + temIDWebpageConfig.status + ",端口：" + temIDWebpageConfig.port + ",是否显示结果:" + temIDWebpageConfig.resultDispaly + ",是否显示图像：" + temIDWebpageConfig.imageDisplay);
                            Console.WriteLine("Fins使能：" + temIDFinsConfig.status + ",IP：" + temIDFinsConfig.serverIp + ",端口：" + temIDFinsConfig.port);
                            Console.WriteLine("MC使能：" + temIDMcConfig.isEnabled + ",IP：" + temIDMcConfig.ipAddress + ",端口：" + temIDMcConfig.port);
                            Console.WriteLine("UDP使能：" + temIDIDUdpConfig.isEnabled + ",IP：" + temIDIDUdpConfig.ipAddress + ",端口：" + temIDIDUdpConfig.port);

                            IDDevice_DownLoadCurrentSolution(device);   //保存方案
                            break;

                        case 14:
                            IDDeviceInfo info = new IDDeviceInfo();
                            long getInfoResult = IDDevice_GetDeviceInfo(device, ref info);

                            if (getInfoResult == 0)
                            {
                                PrintDetailedDeviceInfo(info);
                            }
                            else
                            {
                                Console.WriteLine($"获取设备信息失败，错误码: {getInfoResult}");
                            }
                            Console.WriteLine("\n按任意键继续...");
                            Console.ReadKey();
                            break;

                        case 15:
                            // 添加环境变量
                            string envName = "TEST_VAR";
                            string envValue = "12345";
                            IntPtr valuePtr = IDGeneralParam_Create_Char(envValue);

                            long rets1 = IDDevice_AddEnvironmentVariable(device, envName, valuePtr);
                            Console.WriteLine($"添加环境变量 {envName} 结果：{rets1}");

                            Marshal.FreeHGlobal(valuePtr);
                            break;

                        case 16:
                            // 删除环境变量
                            string deleteVarName = "TEST_VAR";
                            long rett1 = IDDevice_DeleteEnvironmentVariable(device, deleteVarName);
                            Console.WriteLine($"删除环境变量 {deleteVarName} 结果：{rett1}");
                            break;

                        case 17:
                            unsafe
                            {
                                StringList varNames = IDDevice_GetEnvironmentVariableNamesEX(device);

                                Console.WriteLine("环境变量列表：");
                                for (int i = 0; i < varNames.size; i++)
                                {
                                    // 通过 Marshal 类获取字符串
                                    IntPtr itemPtr = Marshal.ReadIntPtr((IntPtr)varNames.items, i * IntPtr.Size);
                                    string varName = Marshal.PtrToStringAnsi(itemPtr);

                                    Console.WriteLine($"  {i + 1}. {varName}");
                                }
                                IDDevice_FreeSolutionList(varNames);
                            }
                            break;

                        case 18:
                            // 获取指定环境变量值
                            string targetVarNameString = "PLC_IP";
                            IntPtr value1 = IDGeneralParam_Create();
                            long retv1 = IDDevice_GetEnvironmentVariable(device, ref targetVarNameString, value1);
                            IntPtr strPtr1 = IDGeneralParam_ToCharItr(value1);
                            string varValue = Marshal.PtrToStringAnsi(strPtr1);

                            Console.WriteLine("获取字符串类型环境变量" + targetVarNameString + "ret：" + retv1);
                            Console.WriteLine("变量值：" + varValue);
                            IDGeneralParam_FreeCharItr(value1);

                            string targetVarNameBool = "PLC_ENABLE";
                            IntPtr value2 = IDGeneralParam_Create();
                            long retv2 = IDDevice_GetEnvironmentVariable(device, ref targetVarNameBool, value2);
                            bool strPtr2 = IDGeneralParam_ToBool(value2);

                            Console.WriteLine("获取布尔类型环境变量" + targetVarNameBool + "ret：" + retv2);
                            Console.WriteLine("变量值：" + strPtr2);

                            string targetVarNameMumber = "PLC_PORT";
                            IntPtr value3 = IDGeneralParam_Create();
                            long retv3 = IDDevice_GetEnvironmentVariable(device, ref targetVarNameMumber, value3);
                            double strPtr3 = IDGeneralParam_ToNumber(value3);

                            Console.WriteLine("获取数据类型环境变量" + targetVarNameMumber + "ret：" + retv3);
                            Console.WriteLine("变量值：" + strPtr3);
                            break;

                        case 98:
                            string Way = "C:\\Users\\xieyumin\\Desktop\\untitled.xml";
                            string WayName = "untitled.xml";

                            Console.WriteLine("请选择操作：");
                            Console.WriteLine("1、另存方案");
                            Console.WriteLine("2、下载方案");
                            Console.WriteLine("请输入操作编号:");

                            string select = Console.ReadLine();

                            if (select == "1")
                            {
                                IDDevice_DownLoadCurrentSolution(device);  //保存方案

                                //获取当前方案名
                                byte[] solutionName = new byte[1024];
                                long retz90 = IDDevice_GetRunningSolution(device, solutionName);

                                string newStr = Encoding.UTF8.GetString(solutionName);
                                Console.WriteLine("retz:" + retz90 + ";方案名称:" + newStr);

                                string solutionData = "";
                                long retz91 = IDDevice_DownLoadSolution(device, ref solutionData, newStr);
                                Console.WriteLine("retz:" + retz91 + ";方案数据:" + solutionData);

                                if (!Way.EndsWith(".xml"))
                                {
                                    Way += ".xml";
                                }

                                try
                                {
                                    // 使用 File.WriteAllText 将数据写入文件
                                    File.WriteAllText(Way, solutionData);
                                    Console.WriteLine($"方案已保存为: {Way}");
                                }
                                catch (Exception ex)
                                {
                                    Console.WriteLine($"保存文件时发生错误: {ex.Message}");
                                }

                            }

                            else if (select == "2")
                            {
                                try
                                {
                                    // 读取整个文件内容
                                    byte[] fileBytes = File.ReadAllBytes(Way);
                                    // 将字节数组转换为字符串
                                    string solutionData = Encoding.Default.GetString(fileBytes);
                                    Console.WriteLine(solutionData);

                                    long retz92 = IDDevice_UploadSolution(device, solutionData, WayName);
                                    Console.WriteLine("retz:" + retz92);

                                    long retz93 = IDDevice_SetRunningSolution(device, WayName);


                                    //断开设备
                                    IDDevice_Close(device);
                                    Thread.Sleep(500);
                                    //重连设备
                                    IDDevice_Open(device);

                                }
                                catch (Exception ex)
                                {
                                    Console.WriteLine("打开文件失败: " + ex.Message);
                                }
                            }
                            break;

                        case 99:
                            long rez99 = IDDevice_DownLoadCurrentSolution(device);
                            Console.WriteLine(rez99);
                            break;
                        default:
                            break;
                    }
                    system("pause");
                }
            }
        }

        static IDViewerCallBack callbackDelegate;
        static IDDecodeInfo decodeInfo;

        public static void CallBack(IntPtr device, IntPtr image, IntPtr decodeInfoHandel)
        {
            IDDecodeInfo info = new IDDecodeInfo();

            IDCallback_GetIDDecodeInfo_A(decodeInfoHandel, ref info);       //ROI解码信息数组的长度 获取到ROI的解码数量

            /*int width1 = (int)IDImage_Width(image);
            if (width1 != 0)
            {
                //获取图像
                 int Width = (int)IDImage_Width(image);
                 int Height = (int)IDImage_Height(image);
                 int datasize = Width * Height;
                 Console.WriteLine("datasize : " + datasize);
                 IntPtr dataPtr = IDImage_ImageData(image);
                 byte[] data = new byte[datasize];
                 Marshal.Copy(dataPtr, data, 0, datasize);
                 string decimalString = string.Join(", ", data);
                 Console.WriteLine("Data (Decimal): " + decimalString);
            }*/

            if (info.decodeStatus)                                         
            {
                uint roi;                        //当前算法roi数
                uint dmSuccessNumber;            //当前ROI的解码总数
                for (roi = 0; roi < info.IDDecodeROIInfoLength; roi++)
                {
                    IDDecodeROIInfo IDpecodeROIInfo = IDCallback_GetIDDecodeROIInfo(decodeInfoHandel, 0);    
                    if (IDpecodeROIInfo.decodeReusltLength > 0)
                    {
                        IDDecodeResult IDpecodeResult = IDCallback_GetIDDecodeResult(decodeInfoHandel, roi, 0);

                        Console.WriteLine(IDpecodeResult.barcodeResultsLength);
                        if (IDpecodeResult.dmResultsLength != 0)
                        {
                            for (dmSuccessNumber = 0; dmSuccessNumber < IDpecodeResult.dmResultsLength; dmSuccessNumber++)
                            {
                                IDDMCodeResult DMBarCodeResultData = new IDDMCodeResult();
                                IDQualityDM15415 iDQualityDM15415 = new IDQualityDM15415();

                                uint decodeType = 1;                    //解码类型 比如1dm ，2 qr，3 pdf417,4 barcode一维码
                                uint pointIndex;                        //获取解码位置坐标点
                                IDPoint iDPoint = new IDPoint();        //返回的X,Y坐标

                                for (pointIndex = 0; pointIndex < 4; pointIndex++)
                                {
                                    IDCallback_GetIDResultPosition(decodeInfoHandel, decodeType, roi, dmSuccessNumber, pointIndex, ref iDPoint);
                                    Console.WriteLine("DM解码成功，码坐标:(" + (iDPoint.x) + "," + (iDPoint.y) + ");");
                                }

                                IDCallback_GetIDDMCodeResult(decodeInfoHandel, roi, dmSuccessNumber, ref DMBarCodeResultData);
                                IDCallback_GetIDDMCodeResult_QualityDM15415(decodeInfoHandel, roi, dmSuccessNumber, ref iDQualityDM15415);
                                Console.WriteLine("ROI：" + (roi + 1));
                                Console.WriteLine("SuccessNumber：" + (dmSuccessNumber + 1));
                                Console.WriteLine("subType：" + new string(DMBarCodeResultData.subType));
                                Console.WriteLine("codeString: " + new string(DMBarCodeResultData.codeString));
                                Console.WriteLine("总质量: " + iDQualityDM15415.overallQuality);
                                Console.WriteLine("可解码性: " + iDQualityDM15415.decode);
                                Console.WriteLine("字符对比度: " + iDQualityDM15415.symbolContrast);
                                Console.WriteLine("固定模块损坏: " + iDQualityDM15415.fixedPatternDamage);
                                Console.WriteLine("调制: " + iDQualityDM15415.modulation);
                                Console.WriteLine("反射裕度: " + iDQualityDM15415.reflectanceMargin);
                                Console.WriteLine("未使用纠错码: " + iDQualityDM15415.unusedErrCorrection);
                                Console.WriteLine("轴向不均匀性: " + iDQualityDM15415.axialNonuniformity);
                                Console.WriteLine("网格不均匀性: " + iDQualityDM15415.gridNonuniformity);

                            }
                        }
                        else if (IDpecodeResult.qrResultsLength != 0)
                        {
                            for (uint qrSuccessNumber = 0; qrSuccessNumber < IDpecodeResult.qrResultsLength; qrSuccessNumber++)
                            {
                                IDQRCodeResult QRBarCodeResultData = new IDQRCodeResult();
                                IDQualityQR15415 iDQualityQR15415 = new IDQualityQR15415();

                                uint qrcodeType = 2;                      //解码类型 比如1dm ，2 qr，3 pdf417,4 barcode一维码
                                uint qrpointIndex;                        //获取解码位置坐标点
                                IDPoint qriDPoint = new IDPoint();        //返回的X,Y坐标

                                for (qrpointIndex = 0; qrpointIndex < 4; qrpointIndex++)
                                {
                                    IDCallback_GetIDResultPosition(decodeInfoHandel, qrcodeType, roi, qrSuccessNumber, qrpointIndex, ref qriDPoint);
                                    Console.WriteLine("QR码解码成功，码坐标:(" + (qriDPoint.x) + "," + (qriDPoint.y) + ");");
                                }

                                IDCallback_GetID_QR_CODE_Result(decodeInfoHandel, roi, qrSuccessNumber, ref QRBarCodeResultData);
                                IDCallback_GetID_QR_CODE_Result_IDQualityQR15415(decodeInfoHandel, roi, qrSuccessNumber, ref iDQualityQR15415);
                                Console.WriteLine("ROI：" + (roi + 1));
                                Console.WriteLine("SuccessNumber：" + (qrSuccessNumber + 1));
                                Console.WriteLine("subType：" + new string(QRBarCodeResultData.subType));
                                Console.WriteLine("codeString: " + new string(QRBarCodeResultData.codeString));
                                Console.WriteLine("总质量: " + iDQualityQR15415.overallQuality);
                                Console.WriteLine("可解码性: " + iDQualityQR15415.decode);
                                Console.WriteLine("字符对比度: " + iDQualityQR15415.symbolContrast);
                                Console.WriteLine("固定模块损坏: " + iDQualityQR15415.fixedPatternDamage);
                                Console.WriteLine("调制: " + iDQualityQR15415.modulation);
                                Console.WriteLine("反射裕度: " + iDQualityQR15415.reflectanceMargin);
                                Console.WriteLine("未使用纠错码: " + iDQualityQR15415.unusedErrCorrection);
                                Console.WriteLine("轴向不均匀性: " + iDQualityQR15415.axialNonuniformity);
                                Console.WriteLine("网格不均匀性: " + iDQualityQR15415.gridNonuniformity);
                                Console.WriteLine("格式信息: " + iDQualityQR15415.formatInformation);
                                Console.WriteLine("版本信息: " + iDQualityQR15415.versionInformation);
                            }
                        }
                        else if (IDpecodeResult.pdf417ResultsLength != 0)
                        {
                            for (uint pdf417SuccessNumber = 0; pdf417SuccessNumber < IDpecodeResult.pdf417ResultsLength; pdf417SuccessNumber++)
                            {
                                IDPDF417CodeResult PDF417BarCodeResultData = new IDPDF417CodeResult();

                                uint pdf417codeType = 3;                  //解码类型 比如1dm ，2 qr，3 pdf417,4 barcode一维码
                                uint pdf417pointIndex;                    //获取解码位置坐标点
                                IDPoint pdf417iDPoint = new IDPoint();        //返回的X,Y坐标

                                for (pdf417pointIndex = 0; pdf417pointIndex < 4; pdf417pointIndex++)
                                {
                                    IDCallback_GetIDResultPosition(decodeInfoHandel, pdf417codeType, roi, pdf417SuccessNumber, pdf417pointIndex, ref pdf417iDPoint);
                                    Console.WriteLine("PDF417解码成功，码坐标:(" + (pdf417iDPoint.x) + "," + (pdf417iDPoint.y) + ");");
                                }

                                IDCallback_GetIDPDF417CodeResult(decodeInfoHandel, roi, pdf417SuccessNumber, ref PDF417BarCodeResultData);
                                Console.WriteLine("ROI：" + (roi + 1));
                                Console.WriteLine("SuccessNumber：" + (pdf417SuccessNumber + 1));
                                Console.WriteLine("subType：" + new string(PDF417BarCodeResultData.subType));
                                Console.WriteLine("codeString: " + new string(PDF417BarCodeResultData.codeString));
                            }
                        }
                        
                        else if (IDpecodeResult.barcodeResultsLength != 0)
                        {
                            for (uint barcodeSuccessNumber = 0; barcodeSuccessNumber < IDpecodeResult.barcodeResultsLength; barcodeSuccessNumber++)
                            {
                                IDBarCodeResult IDBarCodeResultData = new IDBarCodeResult();
                                IDQuality15416 iDQuality15416 = new IDQuality15416();

                                uint barcodecodeType = 4;                  //解码类型 比如1dm ，2 qr，3 pdf417,4 barcode一维码
                                uint barcodepointIndex;                    //获取解码位置坐标点
                                IDPoint barcodeiDPoint = new IDPoint();        //返回的X,Y坐标

                                for (barcodepointIndex = 0; barcodepointIndex < 4; barcodepointIndex++)
                                {
                                    IDCallback_GetIDResultPosition(decodeInfoHandel, barcodecodeType, roi, barcodeSuccessNumber, barcodepointIndex, ref barcodeiDPoint);
                                    Console.WriteLine("一维码解码成功，码坐标:(" + (barcodeiDPoint.x) + "," + (barcodeiDPoint.y) + ");");
                                }

                                IDCallback_GetIDBarCodeResult(decodeInfoHandel, roi, barcodeSuccessNumber, ref IDBarCodeResultData);
                                IDCallback_GetIDBarCodeResult_IDQuality15416(decodeInfoHandel, roi, barcodeSuccessNumber, ref iDQuality15416);
                                Console.WriteLine("ROI：" + (roi + 1));
                                Console.WriteLine("SuccessNumber：" + (barcodeSuccessNumber + 1));
                                Console.WriteLine("codeString: " + new string(IDBarCodeResultData.codeString));
                                Console.WriteLine("总质量: " + iDQuality15416.overallQuality);
                                Console.WriteLine("可解码性: " + iDQuality15416.decode);
                                Console.WriteLine("边缘确定: " + iDQuality15416.edgeDetermination);
                                Console.WriteLine("字符对比度: " + iDQuality15416.symbolContrast);
                                Console.WriteLine("最小反射率: " + iDQuality15416.minReflectance);
                                Console.WriteLine("最小边缘对比度: " + iDQuality15416.minEdgeContrast);
                                Console.WriteLine("调制: " + iDQuality15416.modulation);
                                Console.WriteLine("静止区: " + iDQuality15416.quietZone);
                                Console.WriteLine("解码容错度: " + iDQuality15416.decodability);
                                Console.WriteLine("缺陷: " + iDQuality15416.defects);
                            }
                        }
                    }
                }
            }
        }

        //获取路径
        public static string FilenameFromPath(string path)
        {
            int pos = path.LastIndexOfAny(new char[] { '/', '\\' });
            if (pos == -1)
            {
                return path;
            }
            return path.Substring(pos + 1);
        }

        // 过滤非法字符的方法
        static string RemoveInvalidPathChars(string input)
        {
            if (string.IsNullOrEmpty(input)) return "UnnamedFile";

            // 定义Windows路径中的非法字符
            char[] invalidChars = System.IO.Path.GetInvalidFileNameChars();

            // 使用LINQ过滤非法字符
            string cleanString = new string(
                input.Where(c => !invalidChars.Contains(c)).ToArray());

            // 确保字符串不为空
            if (string.IsNullOrWhiteSpace(cleanString))
                cleanString = "UnnamedFile";

            return cleanString;
        }

        static void Refresh_ImageParameter(IntPtr device)
        {
            /******获取增益******/
            int count = 0;
            long resultCount = IDDevice_GetGainCount(device, ref count);
            double getAtGain = 0.0;
            IDDevice_GetGain_1330(device, 0, ref getAtGain);

            double Gain = 0.0;
            for (int i = 0; i < count; i++)
            {
                IDDevice_SetGain(device, 0, i);
                long ii = IDDevice_GetGain_1330(device, 0, ref Gain);
                if (ii == 0)
                {
                    gainList.Add(Gain);
                }
            }

            double searchValue = getAtGain;
            // 在 List 中查找该增益值
            int index = gainList.IndexOf(searchValue);

            if (index >= 0)
            {
                IDDevice_SetGain(device, 0, index);
            }

            IDDeviceHarewareParams iDDeviceHarewareParams;
            iDDeviceHarewareParams = IDDevice_GetHardWareParams(device);
            IDNodeParam focusingLocation = iDDeviceHarewareParams.focusingLocation;
            IDNodeParam focusingLocation1 = iDDeviceHarewareParams.exposure;
            IDNodeParam focusingLocation2 = iDDeviceHarewareParams.gamma;

            float maxValue = focusingLocation.maxValue;
            float CurrentValue = focusingLocation.value;
            float getexposure = focusingLocation1.value;
            float getgamma = focusingLocation2.value;

            //添加DO到方案，只需执行一次。    
            for (int i = 0; i <= 2; i++)
            {
                iDDOParams.pin = (uint)i;
                iDDOParams.status = 0;
                iDDOParams.doModel = 0;
                iDDOParams.durationTime = 2000;
                iDDOParams.doSource = IDDoEventSource.EVENT_SOURCE_OFF_C;
                long g1 = addDOParam(device, ref iDDOParams);
                Console.WriteLine("当前添加第" + i + "组，ret：" + g1);
            }
            
            /******将获取的参数设置一次******/
            double getexposure1 = getexposure;
            //double getgamma1 = getgamma;
            //int CurrentValue1 = (int)CurrentValue;

            //long g2 = IDDevice_SetExposure(device, 0, getexposure1);
            //Console.WriteLine("当前获取曝光为：" + getexposure1 + "; ret：" + g2);
            //long g3 = IDDevice_SetGamma(device, 0, getgamma1);
            //long g4 = IDDevice_SetFocusLocation(device, 0, CurrentValue1);
        }

        static void Device_StartRunning(IntPtr device)
        {
            callbackDelegate = new IDViewerCallBack(CallBack);
            IntPtr functionPointer = Marshal.GetFunctionPointerForDelegate(callbackDelegate);
            IDCallback_ResultNotify_(device, functionPointer);
            IDDevice_StartRunning(device);
            GC.KeepAlive(callbackDelegate);
        }


        static void Device_StartDebugging(IntPtr device)
        {
            callbackDelegate = new IDViewerCallBack(CallBack);
            IntPtr functionPointer = Marshal.GetFunctionPointerForDelegate(callbackDelegate);
            IDCallback_ResultNotify_(device, functionPointer);
            long ret100 = IDDevice_StartDebugging(device);
            Console.WriteLine("启动调试ret：" + ret100);
            GC.KeepAlive(callbackDelegate);
        }


        // 设备接口类型描述
        private static string GetInterfaceDescription(bool hasInterface, string interfaceName)
        {
            return hasInterface ? $"{interfaceName}接口: 支持" : $"{interfaceName}接口: 不支持";
        }

        // 基础输出：仅打印网络和相机基本信息
        public static void PrintBasicDeviceInfo(IDDeviceInfo info)
        {
            Console.WriteLine("设备基本信息:");
            Console.WriteLine("-----------------------------------");
            Console.WriteLine($"网络IP: {info.networkIP}");
            Console.WriteLine($"网络掩码: {info.networkMask}");
            Console.WriteLine($"网络网关: {info.networkGateway}");
            Console.WriteLine($"网络适配器名称: {info.networkAdapterFriendName}");
            Console.WriteLine($"网络MAC地址: {info.networkMac}");
            Console.WriteLine($"相机IP: {info.cameraIP}");
            Console.WriteLine($"相机掩码: {info.cameraNetMask}");
            Console.WriteLine($"相机网关: {info.cameraGateWay}");
            Console.WriteLine($"相机MAC地址: {info.cameraMac}");
            Console.WriteLine($"相机序列号: {info.cameraSN}");
            Console.WriteLine($"相机型号: {info.cameraModel}");
            Console.WriteLine($"相机制造商: {info.cameraManufucturer}");
        }

        // 详细输出：打印所有设备信息
        public static void PrintDetailedDeviceInfo(IDDeviceInfo info)
        {
            Console.WriteLine("设备详细信息:");
            Console.WriteLine("======================================================================");
            Console.WriteLine($"网络IP: {info.networkIP}");
            Console.WriteLine($"网络掩码: {info.networkMask}");
            Console.WriteLine($"网络网关: {info.networkGateway}");
            Console.WriteLine($"网络适配器名称: {info.networkAdapterFriendName}");
            Console.WriteLine($"网络MAC地址: {info.networkMac}");

            Console.WriteLine($"相机IP: {info.cameraIP}");
            Console.WriteLine($"相机掩码: {info.cameraNetMask}");
            Console.WriteLine($"相机网关: {info.cameraGateWay}");
            Console.WriteLine($"相机MAC地址: {info.cameraMac}");
            Console.WriteLine($"相机序列号: {info.cameraSN}");
            Console.WriteLine($"相机型号: {info.cameraModel}");
            Console.WriteLine($"相机制造商: {info.cameraManufucturer}");
            Console.WriteLine($"相机软件版本: {info.cameraSoftwareVersion}");
            Console.WriteLine($"相机固件版本: {info.cameraFirmwareVersion}");
            Console.WriteLine($"相机别名: {info.cameraAlias}");
            Console.WriteLine($"相机类型: {info.cameraType}");
            Console.WriteLine($"设备完整型号: {info.deviceFullType}");
            Console.WriteLine($"相机芯片类型: {info.cameraChipType}");

            Console.WriteLine($"相机图像尺寸: {info.cameraImageWidth} x {info.cameraImageHeight}");
            Console.WriteLine($"是否为实时设备: {info.isRTDevice}");
            Console.WriteLine($"全局曝光: {info.globalExposure}");
            Console.WriteLine($"自动对焦: {info.autoFocus}");
            Console.WriteLine($"光源通道数: {info.lightChannelNum}");
            Console.WriteLine($"DI引脚数: {info.diNum}");
            Console.WriteLine($"DO引脚数: {info.doNum}");

            Console.WriteLine("接口支持情况:");
            Console.WriteLine("-----------------------------------");
            Console.WriteLine(GetInterfaceDescription(info.blueToothInterface, "蓝牙"));
            Console.WriteLine(GetInterfaceDescription(info.serialPortInterface, "串口"));
            Console.WriteLine(GetInterfaceDescription(info.usbInterface, "USB"));
            Console.WriteLine(GetInterfaceDescription(info.wirelessInterface, "无线(WIFI)"));
            Console.WriteLine(GetInterfaceDescription(info.ethernetInterface, "以太网"));

            Console.WriteLine($"设备忙碌状态: {info.busyState}");
            Console.WriteLine("======================================================================");
        }



        static bool GetInputOption(ref int option)
        {
            int op;
            try
            {
                op = int.Parse(Console.ReadLine());
            }
            catch
            {
                return false;
            }
            option = op;
            return true;
        }
        static void ClearScreen()
        {
            system("cls");
            Console.WriteLine("*******************************************");
            Console.WriteLine("*              IDViewer Demo              *");
            Console.WriteLine("*******************************************");
        }

        [DllImport("msvcrt.dll", SetLastError = false, CallingConvention = CallingConvention.Cdecl, CharSet = CharSet.Ansi)]
        private extern static void system(string command);
    }
}
