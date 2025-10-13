from IDViewerDefines import *
from IDViewerDefines import IDImageHandle, IDDeviceHandle, init_idviewer, discover_devices, get_devices_length, \
     uninit_idviewer
import ctypes
import time
import os
import platform

image_index = 0

def callback_function(device_handle, image, decode_info_handle):
    # 获取解码信息
    c_decode_info = IDDecodeInfo()
    c_decode_info = idviewer_lib.IDCallback_GetIDDecodeInfo(decode_info_handle)
    print(
        f"failedCount:{c_decode_info.failedCount} successCount:{c_decode_info.successCount} "
        f"decodeCount:{c_decode_info.decodeCount} IDDecodeROIInfoLength:{c_decode_info.IDDecodeROIInfoLength} "
        f"解码状态:{c_decode_info.decodeStatus}"
    )

    # 输出结果
    for roi in range(c_decode_info.IDDecodeROIInfoLength):
        roi_info = idviewer_lib.IDCallback_GetIDDecodeROIInfo(decode_info_handle, roi)
        if roi_info.decodeReusltLength <= 0:
            continue

        # 获取该 ROI 的结果
        try:
            roi_decode_result = idviewer_lib.IDCallback_GetIDDecodeResult(decode_info_handle, roi)
        except TypeError:
            roi_decode_result = idviewer_lib.IDCallback_GetIDDecodeResult(decode_info_handle, roi, 0)

        print(f"barcodeResultsLength: {roi_decode_result.barcodeResultsLength}")

        # DM 结果
        if roi_decode_result.dmResultsLength != 0:
            for dm_idx in range(roi_decode_result.dmResultsLength):
                dm_result = IDDMCodeResult()
                dm_q_15415 = IDQualityDM15415()

                # 输出四个角点坐标
                for point_index in range(4):
                    pt = IDPoint()
                    idviewer_lib.IDCallback_GetIDResultPosition(
                        decode_info_handle, 1, roi, dm_idx, point_index, ctypes.byref(pt)
                    )
                    print(f"坐标X: {pt.x}")
                    print(f"坐标Y: {pt.y}")

                idviewer_lib.IDCallback_GetIDDMCodeResult(
                    decode_info_handle, roi, dm_idx, ctypes.byref(dm_result)
                )
                idviewer_lib.IDCallback_GetIDDMCodeResult_QualityDM15415(
                    decode_info_handle, roi, dm_idx, ctypes.byref(dm_q_15415)
                )

                print(f"ROI：{roi + 1}")
                print(f"SuccessNumber：{dm_idx + 1}")
                print(f"subType：{dm_result.subType.decode(errors='ignore').strip()}")
                print(f"codeString: {dm_result.codeString.decode(errors='ignore').strip()}")
                print(f"总质量: {dm_q_15415.overallQuality}")
                print(f"可解码性: {dm_q_15415.decode}")
                print(f"字符对比度: {dm_q_15415.symbolContrast}")
                print(f"固定模块损坏: {dm_q_15415.fixedPatternDamage}")
                print(f"调制: {dm_q_15415.modulation}")
                print(f"反射裕度: {dm_q_15415.reflectanceMargin}")
                print(f"未使用纠错码: {dm_q_15415.unusedErrCorrection}")
                print(f"轴向不均匀性: {dm_q_15415.axialNonuniformity}")
                print(f"网格不均匀性: {dm_q_15415.gridNonuniformity}")

        # QR 结果
        elif roi_decode_result.qrResultsLength != 0:
            for qr_idx in range(roi_decode_result.qrResultsLength):
                qr_result = IDQRCodeResult()
                qr_q_15415 = IDQualityQR15415()

                idviewer_lib.IDCallback_GetID_QR_CODE_Result(
                    decode_info_handle, roi, qr_idx, ctypes.byref(qr_result)
                )
                idviewer_lib.IDCallback_GetID_QR_CODE_Result_IDQualityQR15415(
                    decode_info_handle, roi, qr_idx, ctypes.byref(qr_q_15415)
                )

                print(f"ROI：{roi + 1}")
                print(f"SuccessNumber：{qr_idx + 1}")
                print(f"subType：{qr_result.subType.decode(errors='ignore').strip()}")
                print(f"codeString: {qr_result.codeString.decode(errors='ignore').strip()}")
                print(f"总质量: {qr_q_15415.overallQuality}")
                print(f"可解码性: {qr_q_15415.decode}")
                print(f"字符对比度: {qr_q_15415.symbolContrast}")
                print(f"固定模块损坏: {qr_q_15415.fixedPatternDamage}")
                print(f"调制: {qr_q_15415.modulation}")
                print(f"反射裕度: {qr_q_15415.reflectanceMargin}")
                print(f"未使用纠错码: {qr_q_15415.unusedErrCorrection}")
                print(f"轴向不均匀性: {qr_q_15415.axialNonuniformity}")
                print(f"网格不均匀性: {qr_q_15415.gridNonuniformity}")
                print(f"格式信息: {qr_q_15415.formatInformation}")
                print(f"版本信息: {qr_q_15415.versionInformation}")

        # PDF417 结果
        elif roi_decode_result.pdf417ResultsLength != 0:
            for p_idx in range(roi_decode_result.pdf417ResultsLength):
                pdf417_result = IDPDF417CodeResult()
                idviewer_lib.IDCallback_GetIDPDF417CodeResult(
                    decode_info_handle, roi, p_idx, ctypes.byref(pdf417_result)
                )
                print(f"ROI：{roi + 1}")
                print(f"SuccessNumber：{p_idx + 1}")
                print(f"subType：{pdf417_result.subType.decode(errors='ignore').strip()}")
                print(f"codeString: {pdf417_result.codeString.decode(errors='ignore').strip()}")

        # 一维码结果
        elif roi_decode_result.barcodeResultsLength != 0:
            for b_idx in range(roi_decode_result.barcodeResultsLength):
                bar_result = IDBARCodeResult()
                q_15416 = IDQuality15416()

                try:
                    idviewer_lib.IDCallback_GetIDBarCodeResult(
                        decode_info_handle, roi, b_idx, ctypes.byref(bar_result)
                    )
                except AttributeError:
                    pass

                idviewer_lib.IDCallback_GetIDBarCodeResult_IDQuality15416(
                    decode_info_handle, roi, b_idx, ctypes.byref(q_15416)
                )

                print(f"ROI：{roi + 1}")
                print(f"SuccessNumber：{b_idx + 1}")
                try:
                    print(f"codeString: {bar_result.codeString.decode(errors='ignore').strip()}")
                except Exception:
                    pass
                print(f"总质量: {q_15416.overallQuality}")
                print(f"可解码性: {q_15416.decode}")
                print(f"边缘确定: {q_15416.edgeDetermination}")
                print(f"字符对比度: {q_15416.symbolContrast}")
                print(f"最小反射率: {q_15416.minReflectance}")
                print(f"最小边缘对比度: {q_15416.minEdgeContrast}")
                print(f"调制: {q_15416.modulation}")
                print(f"静止区: {q_15416.quietZone}")
                print(f"解码容错度: {q_15416.decodability}")
                print(f"缺陷: {q_15416.defects}")

def main():
    # 初始化 IDViewer
    result = init_idviewer()
    if result != ID_OK:
        print("初始化 IDViewer 失败")
        return

    # 发现设备
    devices_list = discover_devices(200)
    devices_count = get_devices_length(devices_list)
    print(f"发现 {devices_count} 个设备")
    for i in range(devices_count):
        print(f"设备:{i}")
        result,device_info = select_device_info(devices_list,i)
        print(f"{result}")
        print(f"{device_info.cameraIP.decode().strip()}")
        print(f"{device_info.cameraSN.decode().strip()}")
        print(f"{device_info.cameraType.decode().strip()}")
        print(f"{device_info.networkMask.decode().strip()}")
        print(f"{device_info.cameraGateWay.decode().strip()}")

    if devices_count > 0:
        while True:
            print("请选择使用SN或者IP操作设备")
            print("请选择操作:")
            print("\ta: 使用SN")
            print("\tb: 使用IP")
            print("\tq: 退出")

            choice = input().lower()

            if choice == 'q':
                break

            if choice in ['a', 'b']:
                result = ID_OK
                if choice == 'a':
                    print("请输入设备的SN码")
                    device_id = input()
                    device_handle = IDDeviceHandle()
                    result = idviewer_lib.IDVIEWER_CreateDeviceBySN_(device_id.encode(), ctypes.byref(device_handle))
                else:
                    print("请输入设备的IP")
                    device_id = input()
                    device_handle = IDDeviceHandle()
                    result = idviewer_lib.IDVIEWER_CreateDeviceByIP_(device_id.encode(), ctypes.byref(device_handle))

                if result != ID_OK:
                    print(f"创建设备失败,ret:{result}")
                    continue;
                    
                open_ret = idviewer_lib.IDDevice_Open(device_handle)
                if open_ret != ID_OK:
                    print(f"打开设备失败,ret:{open_ret}")
                    continue;     

                # 获取设备信息
                device_info = IDDeviceInfo()
                idviewer_lib.IDDevice_GetDeviceInfo(device_handle, ctypes.byref(device_info))
                print(f"设备的cameraType: {device_info.cameraType.decode().strip()}")
     
                # 注册回调
                callback = IDCallback_resultNotify(callback_function)
                idviewer_lib.IDCallback_ResultNotify_(device_handle, callback)
                
                while True:
                    print("请选择操作:")
                    print("\t1: 运行")
                    print("\t2: 停止")
                    print("\t3: 获取当前方案")
                    print("\t5: 退出")
                    print("\t6: 自动对焦")
                    print("\t7: 获取设备信息")
                    print("\t8: 下载方案")
                    print("\t9: 设置焦距（手动）")
                    print("\ta: 自动对焦")
                    print("\tb: 获取方案")
                    print("\tj: 添加码制")
                    print("\tk: 删除码制")
                    print("\to: 调试")
                    print("\tn: 设置码制算法参数")
                    print("\tp: 设置曝光、光源调节、伽马")
                    print("\tu: 设置FTP存图")
                    print("\tv: 设置增益")
                    print("\tZ: 下载方案")

                    sub_choice = input()

                    if sub_choice == '1':
                        idviewer_lib.IDDevice_StartRunning(device_handle, 1)
                        print("设备正在运行")
                                                   
                    elif sub_choice == '2':
                        idviewer_lib.IDDevice_Stop(device_handle)
                        print("设备已停止")

                    elif sub_choice == '3':
                        solution = ctypes.create_string_buffer(256)
                        idviewer_lib.IDDevice_GetRunningSolution(device_handle, solution, 2000)
                        print(f"当前方案: {solution.value.decode()}")

                    elif sub_choice == '5':
                        idviewer_lib.IDDevice_Stop(device_handle)
                        idviewer_lib.IDDevice_Close(device_handle)
                        idviewer_lib.IDDevice_Release(device_handle)
                        print("设备已关闭")
                        break
                    
                        
                    elif sub_choice == '6':
                        focus_location = ctypes.c_int()
                        param_index = 0
                        auto_focus_ret = idviewer_lib.IDDevice_AutoFocus(device_handle, param_index, ctypes.byref(focus_location))
                        print(f"自动对焦焦距: {focus_location.value}, ret: {auto_focus_ret}")
                    
                    elif sub_choice == '7':
                        deviceInfo = IDDeviceInfo()
                        GetDeviceInfoRes  = idviewer_lib.IDDevice_GetDeviceInfo(device_handle, ctypes.byref(deviceInfo));

                        print(f"deviceInfo :{deviceInfo.cameraIP}&deviceInfo.cameraMac :{deviceInfo.cameraMac} networkAdapterFriendName:{deviceInfo.networkAdapterFriendName} cameraAlias:{deviceInfo.cameraAlias}cameraType :{deviceInfo.cameraType}")
                        print(f"GetDeviceInfoRes :{GetDeviceInfoRes} cameraManufucturer:{deviceInfo.cameraManufucturer}")

                    elif sub_choice == 'Z':
                        # 下载方案
                        download_solution_ret = idviewer_lib.IDDevice_DownLoadCurrentSolution(device_handle)
                        print(f"下载方案结果: {download_solution_ret}")
                    
                    elif sub_choice == '9':
                        setfocusLocation = int(input())
                        setret = idviewer_lib.IDDevice_SetFocusLocation(device_handle, 0, setfocusLocation);
                        print(f"设置设备焦距：{setfocusLocation},ret:{setret}")
                    
                        focusLocation = ctypes.c_int()
                        focusRet = idviewer_lib.IDDevice_GetFocusLocation(device_handle, ctypes.byref(focusLocation));
                        print(f"当前设备焦距：{focusLocation.value},ret:{focusRet}")

                    elif sub_choice == 'a':
                        focusLocation = ctypes.c_int()
                        autoFocusRet = idviewer_lib.IDDevice_AutoFocus(device_handle, 0, ctypes.byref(focusLocation));
                        print(f"自动对焦焦距：{focusLocation.value},ret:{autoFocusRet}")

                    elif sub_choice == 'b':
                        solutionImage = IDSolutionImage()
                        retf1 = idviewer_lib.IDDevice_GetSolutionImage(device_handle, ctypes.byref(solutionImage))

                        if retf1 == 0:
                            for i in range(solutionImage.IDSolutionImageParamsLength):
                                curImageParas = IDSolutionImageParams()
                                retf2 = idviewer_lib.IDDevice_GetSolutionImageParams(device_handle, i, ctypes.byref(curImageParas))

                                exposure = curImageParas.exposure
                                gamma = curImageParas.gamma
                                focusLocation = curImageParas.focusLocation
                                gain = curImageParas.gain

                                print(f"曝光：{exposure};增益：{gain};伽马：{gamma};聚焦位置：{focusLocation}")                                               
                        else:
                            print(f"ret:{retf1}")
                        
                    elif sub_choice == 'j':		
                        print("请输入要添加的码制类型 (1:QRCODE, 2:DATAMATRIX, 3:CODE128, 4:CODE39):")
                        codeTypeNum = int(input())
                        codeType = IDCodeType(codeTypeNum)
                        if codeTypeNum == 1:
                            codeType = IDCodeType.ID_CODETYPE_QRCODE
                        elif codeTypeNum == 2:
                            codeType = IDCodeType.ID_CODETYPE_DATAMATRIX
                        elif codeTypeNum == 3:
                            codeType = IDCodeType.ID_CODETYPE_CODE128
                        elif codeTypeNum == 4:
                            codeType = IDCodeType.ID_CODETYPE_CODE39
                        else:
                            print("无效的码制类型")
                            break;
                        ret = idviewer_lib.IDDevice_AddCodeType(device_handle, codeType);
                        print(f"添加码制返回值：{ret}")
		
                    elif sub_choice == 'k':
                        print("请输入要删除的码制类型(1:QRCODE, 2:DATAMATRIX, 3:CODE128, 4:CODE39):：")
                        codeTypeNum = int(input())
                        codeType = IDCodeType(codeTypeNum)
                        if codeTypeNum == 1:
                            codeType = IDCodeType.ID_CODETYPE_QRCODE
                        elif codeTypeNum == 2:
                            codeType = IDCodeType.ID_CODETYPE_DATAMATRIX
                        elif codeTypeNum == 3:
                            codeType = IDCodeType.ID_CODETYPE_CODE128
                        elif codeTypeNum == 4:
                            codeType = IDCodeType.ID_CODETYPE_CODE39
                        else:
                            print("无效的码制类型")
                            break;  
                    
                        ret = idviewer_lib.IDDevice_DeleteCodeType(device_handle, codeType);
                        print(f"删除码制返回值：{ret}")
                    
                    elif sub_choice == 'n': # 设置码制算法参数                        
                        print(f"请选择要设置的码制类型 (1: 一维码, 2: 二维码 (QRCode), 3: 二维码 (MicroQR), 4: 二维码 (DataMatrix), 5: 堆叠码):")
                        codeTypeNum = int(input("请输入要设置的码制类型："))

                        codeType = IDCodeCategory();
                
                        if codeTypeNum == 1:
                            codeType = IDCodeCategory.ID_CATEGORY_LINEAR_BARCODE;
                            barCodeParam = IDBarCodeParam();
                            barCodeParam.Type = codeType;
                            barCodeParam.polarity = 1;
                            barCodeParam.decodeDirection = 2;
                            barCodeParam.codeNum = 2;
                            barCodeParam.decodeThreshod = 9;
                            
                            barptr = idviewer_lib.IDCodeParam_CreateFromBarCodeParam(barCodeParam);
                            ret = idviewer_lib.IDDevice_SetCodeCategoryParam(device_handle, codeType, barptr);
      
                            print(f"设置码制算法参数返回值：{ret}")

                        elif codeTypeNum == 2:
                            codeType = IDCodeCategory.ID_CATEGORY_QR_CODE;
                            qrCodeParam = IDQRCodeParam();
                            qrCodeParam.polarity = 9; 
                            qrCodeParam.sampleRate = 2; 
                            qrCodeParam.enable15415 = True;
                            qrCodeParam.enable29158 = True;
                            qrCodeParam.codeNum = 2;
                            qrptr = idviewer_lib.IDCodeParam_CreateFromQRCodeParam(qrCodeParam);
                            ret = idviewer_lib.IDDevice_SetCodeCategoryParam(device_handle, codeType, qrptr);
                            print(f"设置码制算法参数返回值：{ret}")
                        elif codeTypeNum == 3:
                            codeType = IDCodeCategory.ID_CATEGORY_MICROQR_CODE;
                            mqrCodeParam = IDMicroQRParam();
                            mqrCodeParam.polarity = 9; 
                            mqrCodeParam.enable15415 = True;
                            mqrCodeParam.enable29158 = True;
                            mqrCodeParam.codeNum = 2;
                            mqrptr = idviewer_lib.IDCodeParam_CreateFromMicroQRParam(mqrCodeParam);
                            ret = idviewer_lib.IDDevice_SetCodeCategoryParam(device_handle, codeType, mqrptr);
                            print(f"设置码制算法参数返回值：{ret}")
                        elif codeTypeNum == 4:
                            codeType = IDCodeCategory.ID_CATEGORY_DATAMATRIX_CODE;
                            dmCodeParam = IDDMCodeParam();
                            dmCodeParam.polarity = 1;
                            dmCodeParam.style = -1;
                            dmCodeParam.codeNum = 2;
                            dmCodeParam.enableSEMIT10 = True;
                            dmCodeParam.enable16022 = True;
                            dmptr = idviewer_lib.IDCodeParam_CreateFromDMCodeParam(dmCodeParam);
                            ret = idviewer_lib.IDDevice_SetCodeCategoryParam(device_handle, codeType, dmptr);
                            print(f"设置码制算法参数返回值：{ret}")
                        elif codeTypeNum == 5:
                            codeType = IDCodeCategory.ID_CATEGORY_STACKED_BARCODE;
                            pdf417Param = IDPDF417CodeParam();
                            pdf417Param.pdfRows = 4;
                            pdf417Param.pdfCols = 10;
                            pdf417Param.codeNum = 2;
                            pdf417ptr = idviewer_lib.IDCodeParam_CreateFromPDF417CodeParam(pdf417Param);
                            ret = idviewer_lib.IDDevice_SetCodeCategoryParam(device_handle, codeType, pdf417ptr);
                            print(f"设置码制算法参数返回值：{ret}")
                        else:
                            print(f"无效的码制类别")
                            break

                    elif sub_choice == 'o':
                        ret100 = idviewer_lib.IDDevice_StartDebugging(device_handle);
                        print(f"启动调试ret：{ret100}")

                    
                    elif sub_choice == 'p':
                        nilluminate = 255;
                        ret = idviewer_lib.IDDevice_SetIlluminate(device_handle, 0, 0, nilluminate);
                        print(f"设置光源ret:{ret} setilluminate:{nilluminate}")
                        time.sleep(1)
                        
                        nilluminate = 250;
                        ret = idviewer_lib.IDDevice_SetIlluminate(device_handle, 0, 1, nilluminate);
                        print(f"设置光源ret:{ret} setilluminate:{nilluminate}")
                        time.sleep(1)

                        nilluminate = 0;
                        ret = idviewer_lib.IDDevice_SetIlluminate(device_handle, 0, 2, nilluminate);
                        print(f"设置光源ret:{ret} setilluminate:{nilluminate}")
                        time.sleep(1)

                        nilluminate = 260;
                        ret = idviewer_lib.IDDevice_SetIlluminate(device_handle, 0, 1, nilluminate);
                        print(f"设置光源ret:{ret} setilluminate:{nilluminate}")
                        time.sleep(1)

                        nilluminate = -1;
                        ret = idviewer_lib.IDDevice_SetIlluminate(device_handle, 0, 1, nilluminate);
                        print(f"设置光源ret:{ret} setilluminate:{nilluminate}")
                        time.sleep(1)

                        nIlluminateEnable = True;
                        ret = idviewer_lib.IDDevice_SetIlluminateEnable(device_handle, 0, 1, nIlluminateEnable);
                        print(f"设置光源使能ret:{ret} nIlluminateEnable:{nIlluminateEnable}")
                        time.sleep(1)

                        ret = idviewer_lib.IDDevice_SetIlluminateEnable(device_handle, 0, 2, nIlluminateEnable);
                        print(f"设置光源使能ret:{ret} nIlluminateEnable:{nIlluminateEnable}")
                        time.sleep(1)

                        nIlluminateEnable = False;
                        ret = idviewer_lib.IDDevice_SetIlluminateEnable(device_handle, 0, 0, nIlluminateEnable);
                        print(f"设置光源使能ret:{ret} nIlluminateEnable:{nIlluminateEnable}")
                        time.sleep(1)

                        ret = idviewer_lib.IDDevice_SetIlluminateEnable(device_handle, 0, 3, nIlluminateEnable);
                        print(f"设置光源使能ret:{ret} nIlluminateEnable:{nIlluminateEnable}")
                        time.sleep(1)

                        setExport = 35.0;
                        ret = idviewer_lib.IDDevice_SetExposure(device_handle, 0, setExport);
                        print(f"设置曝光ret:{ret} exposure:{setExport}")
                        time.sleep(1)

                        exposure = ctypes.c_double()
                        ret = idviewer_lib.IDDevice_GetExposure(device_handle,  ctypes.byref(exposure));     
                        print(f"获取曝光ret:{ret} exposure:{exposure}")

                        gamma = ctypes.c_double()
                        ret = idviewer_lib.IDDevice_GetGamma(device_handle, ctypes.byref(gamma));
                        print(f"获取Gammaret:{ret} gamma:{gamma}")

                        setGamma = 2
                        ret = idviewer_lib.IDDevice_SetGamma(device_handle, 0, setGamma);
                        print(f"设置gammaret:{ret} gamma:{setGamma}")
                        time.sleep(1)

                        gamma = ctypes.c_double()
                        ret = idviewer_lib.IDDevice_GetGamma(device_handle, ctypes.byref(gamma));
                        print(f"获取gammaret:{ret} gamma:{gamma}")

                    elif sub_choice == 'u':
                        #FTP存图 设置和能
                        #FTP使能
                        enableFtp = True
                        enableFtpParam = idviewer_lib.IDGeneralParam_Create_Bool(ctypes.c_bool(enableFtp))
                        ret = idviewer_lib.IDDevice_SetParamValue(device_handle, IDGeneralParamsName.ID_PARAM_OUTPUT_FTP_ENABLE, enableFtpParam);
                        print(f"设置FTP使能内容为：{enableFtp},ret:{ret}")

                        getenableFtpParam = idviewer_lib.IDGeneralParam_Create()
                        ret2 = idviewer_lib.IDDevice_GetParamValue(device_handle, IDGeneralParamsName.ID_PARAM_OUTPUT_FTP_ENABLE, getenableFtpParam);
                        value = idviewer_lib.IDVariable_ToBool(getenableFtpParam)
                        print(f"获取FTP使能,ret:{ret2},value:{value}")
                        
                        #FTP本地存图使能
                        enableFtpLocal = False
                        enableFtpLocalParam = idviewer_lib.IDGeneralParam_Create_Bool(ctypes.c_bool(enableFtpLocal))
                        ret = idviewer_lib.IDDevice_SetParamValue(device_handle, IDGeneralParamsName.ID_PARAM_OUTPUT_FTP_LOCAL_ENABLE, enableFtpLocalParam);
                        print(f"设置FTP本地存图使能内容为：{enableFtpLocal},ret:{ret}")
                        
                        getenableFtpLocalParam = idviewer_lib.IDGeneralParam_Create()
                        ret2 = idviewer_lib.IDDevice_GetParamValue(device_handle, IDGeneralParamsName.ID_PARAM_OUTPUT_FTP_LOCAL_ENABLE, getenableFtpLocalParam);
                        value = idviewer_lib.IDVariable_ToBool(getenableFtpLocalParam)
                        print(f"获取FTP本地存图使能,ret:{ret2},value:{value}")
                        
                        #FTP IP地址
                        ngString = '192.168.10.133'
                        ngStringParam = idviewer_lib.IDGeneralParam_Create_Char(ctypes.c_char_p(ngString.encode('utf-8')))
                        ret = idviewer_lib.IDDevice_SetParamValue(device_handle, IDGeneralParamsName.ID_PARAM_OUTPUT_FTP_IP, ngStringParam);
                        print(f"设置FTP IP地址内容为：{ngString},ret:{ret}")

                        getngStringParam = idviewer_lib.IDGeneralParam_Create()
                        ret2 = idviewer_lib.IDDevice_GetParamValue(device_handle, IDGeneralParamsName.ID_PARAM_OUTPUT_FTP_IP, getngStringParam);
                        value = idviewer_lib.IDGeneralParam_ToCharItr(getngStringParam)
                        print(f"获取FTP IP地址,ret:{ret2},value:{value}")   

                        #FTP 端口
                        port = 2121
                        portParam = idviewer_lib.IDGeneralParam_Create_UnsignedInt(port)
                        ret = idviewer_lib.IDDevice_SetParamValue(device_handle, IDGeneralParamsName.ID_PARAM_OUTPUT_FTP_PORT, portParam);
                        print(f"设置FTP 端口内容为：{port},ret:{ret}")
                        
                        getportParam = idviewer_lib.IDGeneralParam_Create()
                        ret2 = idviewer_lib.IDDevice_GetParamValue(device_handle, IDGeneralParamsName.ID_PARAM_OUTPUT_FTP_PORT, getportParam);
                        value = idviewer_lib.IDGeneralParam_ToUInt(getportParam)
                        print(f"获取FTP 端口,ret:{ret2},value:{value}")
                        
                        #FTP 账号
                        username = 'ftp'
                        usernameParam = idviewer_lib.IDGeneralParam_Create_Char(ctypes.c_char_p(username.encode('utf-8')))
                        ret = idviewer_lib.IDDevice_SetParamValue(device_handle, IDGeneralParamsName.ID_PARAM_OUTPUT_FTP_USERNAME, usernameParam);
                        print(f"设置FTP 账号内容为：{username},ret:{ret}")
                        
                        getusernameParam = idviewer_lib.IDGeneralParam_Create()
                        ret3 = idviewer_lib.IDDevice_GetParamValue(device_handle, IDGeneralParamsName.ID_PARAM_OUTPUT_FTP_USERNAME, getusernameParam);
                        value2 = idviewer_lib.IDGeneralParam_ToCharItr(getusernameParam)
                        print(f"获取FTP 账号,ret:{ret3},value:{value2}")
                        
                        #FTP 密码
                        password = '123456'
                        passwordParam = idviewer_lib.IDGeneralParam_Create_Char(ctypes.c_char_p(password.encode('utf-8')))
                        ret = idviewer_lib.IDDevice_SetParamValue(device_handle, IDGeneralParamsName.ID_PARAM_OUTPUT_FTP_PWD, passwordParam);
                        print(f"设置FTP 密码内容为：{password},ret:{ret}")
                        
                        getpasswordParam = idviewer_lib.IDGeneralParam_Create()
                        ret2 = idviewer_lib.IDDevice_GetParamValue(device_handle, IDGeneralParamsName.ID_PARAM_OUTPUT_FTP_PWD, getpasswordParam);
                        value = idviewer_lib.IDGeneralParam_ToCharItr(getpasswordParam)
                        print(f"获取FTP 密码,ret:{ret2},value:{value}")
                        
                        
                        #FTP 存图格式
    
                        imageFormat = IDImageFormat.ID_IMAGE_FORMAT_JPG
                        imageFormatParam = idviewer_lib.IDGeneralParam_Create_UnsignedInt(imageFormat)
                        ngStringParam = idviewer_lib.IDGeneralParam_Create_Char(ctypes.c_char_p(ngString.encode('utf-8')))
                        ret = idviewer_lib.IDDevice_SetParamValue(device_handle, IDGeneralParamsName.ID_PARAM_OUTPUT_FTP_IMAGE_FORMAT, ngStringParam);
                        print(f"设置FTP 存图格式内容为：{ngString},ret:{ret}")
                        
                        getimageFormatParam = idviewer_lib.IDGeneralParam_Create()
                        ret2 = idviewer_lib.IDDevice_GetParamValue(device_handle, IDGeneralParamsName.ID_PARAM_OUTPUT_FTP_IMAGE_FORMAT, getngStringParam);
                        value = idviewer_lib.IDGeneralParam_ToCharItr(getngStringParam)
                        print(f"获取FTP 存图格式,ret:{ret2},value:{value}")
                        
                        #FTP 存图压缩率
                        compressionRate = 10
                        compressionRateParam = idviewer_lib.IDGeneralParam_Create_UnsignedInt(compressionRate)
                        ret = idviewer_lib.IDDevice_SetParamValue(device_handle, IDGeneralParamsName.ID_PARAM_OUTPUT_FTP_COMPRESSRATE, compressionRateParam);
                        print(f"设置FTP 存图压缩率内容为：{compressionRate},ret:{ret}")
                        
                        getcompressionRateParam = idviewer_lib.IDGeneralParam_Create()
                        ret2 = idviewer_lib.IDDevice_GetParamValue(device_handle, IDGeneralParamsName.ID_PARAM_OUTPUT_FTP_COMPRESSRATE, getcompressionRateParam);
                        value = idviewer_lib.IDGeneralParam_ToUInt(getcompressionRateParam)
                        print(f"获取FTP 存图压缩率,ret:{ret2},value:{value}")
                        
                        #FTP 存图路径
                        filePath = '/'
                        filePathParam = idviewer_lib.IDGeneralParam_Create_Char(ctypes.c_char_p(filePath.encode('utf-8')))
                        ret = idviewer_lib.IDDevice_SetParamValue(device_handle, IDGeneralParamsName.ID_PARAM_OUTPUT_FTP_FILEPATH, filePathParam);
                        print(f"设置FTP 存图路径内容为：{filePath},ret:{ret}")
                        
                        getfilePathParam = idviewer_lib.IDGeneralParam_Create()
                        ret2 = idviewer_lib.IDDevice_GetParamValue(device_handle, IDGeneralParamsName.ID_PARAM_OUTPUT_FTP_FILEPATH, getfilePathParam);
                        value = idviewer_lib.IDGeneralParam_ToCharItr(getfilePathParam)
                        print(f"获取FTP 存图路径,ret:{ret2},value:{value}")
                        
                        #FTP 默认文件名
                        defaultFileName = 'test'
                        defaultFileNameParam = idviewer_lib.IDGeneralParam_Create_Char(ctypes.c_char_p(defaultFileName.encode('utf-8')))
                        ret = idviewer_lib.IDDevice_SetParamValue(device_handle, IDGeneralParamsName.ID_PARAM_OUTPUT_FTP_DEFAULT_FILENAME, defaultFileNameParam);  
                        print(f"设置FTP默认文件名内容为：{defaultFileName},ret:{ret}")
                        
                        getdefaultFileNameParam = idviewer_lib.IDGeneralParam_Create()
                        ret2 = idviewer_lib.IDDevice_GetParamValue(device_handle, IDGeneralParamsName.ID_PARAM_OUTPUT_FTP_DEFAULT_FILENAME, getdefaultFileNameParam);
                        value = idviewer_lib.IDGeneralParam_ToCharItr(getdefaultFileNameParam)
                        print(f"获取FTP默认文件名,ret:{ret2},value:{value}")

                        #FTP本地保存路径
                        localSavePath = '/'
                        localSavePathParam = idviewer_lib.IDGeneralParam_Create_Char(ctypes.c_char_p(localSavePath.encode('utf-8')))    
                        ret = idviewer_lib.IDDevice_SetParamValue(device_handle, IDGeneralParamsName.ID_PARAM_OUTPUT_FTP_LOCAL_PATH, localSavePathParam);
                        print(f"设置FTP本地保存路径内容为：{localSavePath},ret:{ret}")
                        
                        getlocalSavePathParam = idviewer_lib.IDGeneralParam_Create()
                        ret2 = idviewer_lib.IDDevice_GetParamValue(device_handle, IDGeneralParamsName.ID_PARAM_OUTPUT_FTP_LOCAL_PATH, getlocalSavePathParam);
                        value = idviewer_lib.IDGeneralParam_ToCharItr(getlocalSavePathParam)
                        print(f"获取FTP本地保存路径,ret:{ret2},value:{value}")
                        
                        #FTP本地保存最大数量
                        localMaxCount = 10
                        localMaxCountParam = idviewer_lib.IDGeneralParam_Create_UnsignedInt(localMaxCount)
                        ret = idviewer_lib.IDDevice_SetParamValue(device_handle, IDGeneralParamsName.ID_PARAM_OUTPUT_FTP_LOCAL_MAX_COUNT, localMaxCountParam);
                        print(f"设置FTP本地保存最大数量内容为：{localMaxCount},ret:{ret}")
                        
                        getlocalMaxCountParam = idviewer_lib.IDGeneralParam_Create()
                        ret2 = idviewer_lib.IDDevice_GetParamValue(device_handle, IDGeneralParamsName.ID_PARAM_OUTPUT_FTP_LOCAL_MAX_COUNT, getlocalMaxCountParam);
                        value = idviewer_lib.IDGeneralParam_ToUInt(getlocalMaxCountParam)
                        print(f"获取FTP本地保存最大数量,ret:{ret2},value:{value}")
                        
                        #FTP命名包含时间缀
                        containsDate = True
                        containsDateParam = idviewer_lib.IDGeneralParam_Create_Bool(containsDate)
                        ret = idviewer_lib.IDDevice_SetParamValue(device_handle, IDGeneralParamsName.ID_PARAM_OUTPUT_FTP_CONTAINS_DATE, containsDateParam);
                        print(f"设置FTP命名包含时间缀内容为：{containsDate},ret:{ret}")
                        
                        getcontainsDateParam = idviewer_lib.IDGeneralParam_Create()
                        ret2 = idviewer_lib.IDDevice_GetParamValue(device_handle, IDGeneralParamsName.ID_PARAM_OUTPUT_FTP_CONTAINS_DATE, getcontainsDateParam);
                        value = idviewer_lib.IDVariable_ToBool(getcontainsDateParam)
                        print(f"获取FTP命名包含时间缀,ret:{ret2},value:{value}")
                        
                        #FTP命名包含序号
                        containsIndex = True
                        containsIndexParam = idviewer_lib.IDGeneralParam_Create_Bool(containsIndex)
                        ret = idviewer_lib.IDDevice_SetParamValue(device_handle, IDGeneralParamsName.ID_PARAM_OUTPUT_FTP_CONTAINS_INDEX, containsIndexParam);
                        print(f"设置FTP命名包含序号内容为：{containsIndex},ret:{ret}")
                        
                        getcontainsIndexParam = idviewer_lib.IDGeneralParam_Create()
                        ret2 = idviewer_lib.IDDevice_GetParamValue(device_handle, IDGeneralParamsName.ID_PARAM_OUTPUT_FTP_CONTAINS_INDEX, getcontainsIndexParam);
                        value = idviewer_lib.IDVariable_ToBool(getcontainsIndexParam)
                        print(f"获取FTP命名包含序号,ret:{ret2},value:{value}")
                        
                        #FTP命名包含结果
                        containsResult = True
                        containsResultParam = idviewer_lib.IDGeneralParam_Create_Bool(containsResult)
                        ret = idviewer_lib.IDDevice_SetParamValue(device_handle, IDGeneralParamsName.ID_PARAM_OUTPUT_FTP_CONTAINS_RESULT, containsResultParam);   
                        print(f"设置FTP命名包含结果内容为：{containsResult},ret:{ret}")
                        
                        getcontainsResultParam = idviewer_lib.IDGeneralParam_Create()
                        ret2 = idviewer_lib.IDDevice_GetParamValue(device_handle, IDGeneralParamsName.ID_PARAM_OUTPUT_FTP_CONTAINS_RESULT, getcontainsResultParam);
                        value = idviewer_lib.IDVariable_ToBool(getcontainsResultParam)
                        print(f"获取FTP命名包含结果,ret:{ret2},value:{value}")

                        #FTP命名包含帧号
                        containsFrameNumber = True
                        containsFrameNumberParam = idviewer_lib.IDGeneralParam_Create_Bool(containsFrameNumber)
                        ret = idviewer_lib.IDDevice_SetParamValue(device_handle, IDGeneralParamsName.ID_PARAM_OUTPUT_FTP_CONTAINS_FRAME_NUMBER, containsFrameNumberParam);
                        print(f"设置FTP命名包含帧号内容为：{containsFrameNumber},ret:{ret}")
                        
                        getcontainsFrameNumberParam = idviewer_lib.IDGeneralParam_Create()
                        ret2 = idviewer_lib.IDDevice_GetParamValue(device_handle, IDGeneralParamsName.ID_PARAM_OUTPUT_FTP_CONTAINS_FRAME_NUMBER, getcontainsFrameNumberParam);
                        value = idviewer_lib.IDVariable_ToBool(getcontainsFrameNumberParam)
                        print(f"获取FTP命名包含帧号,ret:{ret2},value:{value}")
                        
                        #FTP生成读码器ID文件夹
                        containsBarcodeID = True
                        containsBarcodeIDParam = idviewer_lib.IDGeneralParam_Create_Bool(containsBarcodeID)
                        ret = idviewer_lib.IDDevice_SetParamValue(device_handle, IDGeneralParamsName.ID_PARAM_OUTPUT_FTP_CONTAINS_BARCODE_ID_ENABLE, containsBarcodeIDParam);
                        print(f"设置FTP生成读码器ID文件夹内容为：{containsBarcodeID},ret:{ret}")
                        
                        getcontainsBarcodeIDParam = idviewer_lib.IDGeneralParam_Create()
                        ret2 = idviewer_lib.IDDevice_GetParamValue(device_handle, IDGeneralParamsName.ID_PARAM_OUTPUT_FTP_CONTAINS_BARCODE_ID_ENABLE, getcontainsBarcodeIDParam);
                        value = idviewer_lib.IDVariable_ToBool(getcontainsBarcodeIDParam)
                        print(f"获取FTP生成读码器ID文件夹,ret:{ret2},value:{value}")
                        
                        #FTP生成触发号文件夹
                        containsTriggerSequence = True
                        containsTriggerSequenceParam = idviewer_lib.IDGeneralParam_Create_Bool(containsTriggerSequence)
                        ret = idviewer_lib.IDDevice_SetParamValue(device_handle, IDGeneralParamsName.ID_PARAM_OUTPUT_FTP_CONTAINS_TRIGGER_SEQUENCE_ENABLE, containsTriggerSequenceParam);
                        print(f"设置FTP生成触发号文件夹内容为：{containsTriggerSequence},ret:{ret}")
                        
                        getcontainsTriggerSequenceParam = idviewer_lib.IDGeneralParam_Create()
                        ret2 = idviewer_lib.IDDevice_GetParamValue(device_handle, IDGeneralParamsName.ID_PARAM_OUTPUT_FTP_CONTAINS_TRIGGER_SEQUENCE_ENABLE, getcontainsTriggerSequenceParam);
                        value = idviewer_lib.IDVariable_ToBool(getcontainsTriggerSequenceParam)
                        print(f"获取FTP生成触发号文件夹,ret:{ret2},value:{value}")
                        
                        #FTP结果渲染使能
                        resultRenderingEnable = True
                        resultRenderingEnableParam = idviewer_lib.IDGeneralParam_Create_Bool(resultRenderingEnable)
                        ret = idviewer_lib.IDDevice_SetParamValue(device_handle, IDGeneralParamsName.ID_PARAM_OUTPUT_FTP_RESULT_RENDERING, resultRenderingEnableParam);
                        print(f"设置FTP结果渲染使能内容为：{resultRenderingEnable},ret:{ret}")
                        
                        getresultRenderingEnableParam = idviewer_lib.IDGeneralParam_Create()
                        ret2 = idviewer_lib.IDDevice_GetParamValue(device_handle, IDGeneralParamsName.ID_PARAM_OUTPUT_FTP_RESULT_RENDERING, getresultRenderingEnableParam);
                        value = idviewer_lib.IDVariable_ToBool(getresultRenderingEnableParam)
                        print(f"获取FTP结果渲染使能,ret:{ret2},value:{value}")
                        
                        #FTP定位框渲染使能
                        boundingBoxRenderingEnable = True
                        boundingBoxRenderingEnableParam = idviewer_lib.IDGeneralParam_Create_Bool(boundingBoxRenderingEnable)
                        ret = idviewer_lib.IDDevice_SetParamValue(device_handle, IDGeneralParamsName.ID_PARAM_OUTPUT_FTP_BOUNDINGBOX_RENDERING, boundingBoxRenderingEnableParam);
                       
                        
                        getboundingBoxRenderingEnableParam = idviewer_lib.IDGeneralParam_Create()
                        ret2 = idviewer_lib.IDDevice_GetParamValue(device_handle, IDGeneralParamsName.ID_PARAM_OUTPUT_FTP_BOUNDINGBOX_RENDERING, getboundingBoxRenderingEnableParam);
                        value = idviewer_lib.IDVariable_ToBool(getboundingBoxRenderingEnableParam)
                        print(f"获取FTP定位框渲染使能,ret:{ret2},value:{value}")
                        
                        #FTP存图策略
                        saveStrategy = IDFtpSaveStrategy.ID_FTP_SAVE_STRATEGY_ALL
                        saveStrategyParam = idviewer_lib.IDGeneralParam_Create_UnsignedInt(saveStrategy)
                        ret = idviewer_lib.IDDevice_SetParamValue(device_handle, IDGeneralParamsName.ID_PARAM_OUTPUT_FTP_SAVE_SRATEGY, saveStrategyParam);
                        print(f"设置FTP存图策略内容为：{saveStrategy},ret:{ret}")
                        
                        getsaveStrategyParam = idviewer_lib.IDGeneralParam_Create()
                        ret2 = idviewer_lib.IDDevice_GetParamValue(device_handle, IDGeneralParamsName.ID_PARAM_OUTPUT_FTP_SAVE_SRATEGY, getsaveStrategyParam);
                        value = idviewer_lib.IDGeneralParam_ToUInt(getsaveStrategyParam)
                        print(f"获取FTP存图策略,ret:{ret2},value:{value}")
                        
                        #FTP按指定帧号存图
                        frameIndex = 1
                        frameIndexParam = idviewer_lib.IDGeneralParam_Create_UnsignedInt(frameIndex)
                        ret = idviewer_lib.IDDevice_SetParamValue(device_handle, IDGeneralParamsName.ID_PARAM_OUTPUT_FTP_SAVE_POLICY_FRAME_INDEX, frameIndexParam);
                        print(f"设置FTP按指定帧号存图内容为：{frameIndex},ret:{ret}")
                        
                        getframeIndexParam = idviewer_lib.IDGeneralParam_Create()
                        ret2 = idviewer_lib.IDDevice_GetParamValue(device_handle, IDGeneralParamsName.ID_PARAM_OUTPUT_FTP_SAVE_POLICY_FRAME_INDEX, getframeIndexParam);
                        value = idviewer_lib.IDGeneralParam_ToUInt(getframeIndexParam)
                        print(f"获取FTP按指定帧号存图,ret:{ret2},value:{value}")
                        
                        #FTP按范围存图起始帧号
                        rangeStartFrame = 1
                        rangeStartFrameParam = idviewer_lib.IDGeneralParam_Create_UnsignedInt(rangeStartFrame)
                        ret = idviewer_lib.IDDevice_SetParamValue(device_handle, IDGeneralParamsName.ID_PARAM_OUTPUT_FTP_FTP_SAVE_POLICY_RANGE_START_FRAME, rangeStartFrameParam);
                        print(f"设置FTP按范围存图起始帧号内容为：{rangeStartFrame},ret:{ret}")
                        
                        getrangeStartFrameParam = idviewer_lib.IDGeneralParam_Create()
                        ret2 = idviewer_lib.IDDevice_GetParamValue(device_handle, IDGeneralParamsName.ID_PARAM_OUTPUT_FTP_FTP_SAVE_POLICY_RANGE_START_FRAME, getrangeStartFrameParam);
                        value = idviewer_lib.IDGeneralParam_ToUInt(getrangeStartFrameParam)
                        print(f"获取FTP按范围存图起始帧号,ret:{ret2},value:{value}")
                        
                        #FTP按范围存图结束帧号
                        rangeEndFrame = 1
                        rangeEndFrameParam = idviewer_lib.IDGeneralParam_Create_UnsignedInt(rangeEndFrame)
                        ret = idviewer_lib.IDDevice_SetParamValue(device_handle, IDGeneralParamsName.ID_PARAM_OUTPUT_FTP_FTP_SAVE_POLICY_RANGE_END_FRAME, rangeEndFrameParam);
                        print(f"设置FTP按范围存图结束帧号内容为：{rangeEndFrame},ret:{ret}")
                        
                        getrangeEndFrameParam = idviewer_lib.IDGeneralParam_Create()
                        ret2 = idviewer_lib.IDDevice_GetParamValue(device_handle, IDGeneralParamsName.ID_PARAM_OUTPUT_FTP_FTP_SAVE_POLICY_RANGE_END_FRAME, getrangeEndFrameParam);
                        value = idviewer_lib.IDGeneralParam_ToUInt(getrangeEndFrameParam)
                        print(f"获取FTP按范围存图结束帧号,ret:{ret2},value:{value}")
                        
                        #FTP保存条件
                        saveCondition = 'All'
                        saveConditionParam = idviewer_lib.IDGeneralParam_Create_Char(ctypes.c_char_p(saveCondition.encode('utf-8')))
                        ret = idviewer_lib.IDDevice_SetParamValue(device_handle, IDGeneralParamsName.ID_PARAM_OUTPUT_FTP_CONDITION, saveConditionParam);
                        print(f"设置FTP保存条件内容为：{saveCondition},ret:{ret}")
                        
                        getsaveConditionParam = idviewer_lib.IDGeneralParam_Create()
                        ret2 = idviewer_lib.IDDevice_GetParamValue(device_handle, IDGeneralParamsName.ID_PARAM_OUTPUT_FTP_CONDITION, getsaveConditionParam);
                        value = idviewer_lib.IDGeneralParam_ToCharItr(getsaveConditionParam)
                        print(f"获取FTP保存条件,ret:{ret2},value:{value}")  


                    elif sub_choice == 'v':
                        setGain = 1
                        ret = idviewer_lib.IDDevice_SetGain(device_handle, 0, setGain); 
                        print(f"设置增益ret:{ret} gain:{setGain}")
                        time.sleep(1)
                        
                        getGain = ctypes.c_int()
                        ret = idviewer_lib.IDDevice_GetGain(device_handle, ctypes.byref(getGain)); 
                        print(f"获取增益ret:{ret} gain:{getGain}")

                    else:
                        print("无效的选择，请重新输入")
                else:
                    print("创建设备失败")
            else:
                print("无效的选择，请重新输入")

    # 清理资源
    uninit_idviewer(devices_list)

if __name__ == "__main__":
    main()
