#include "IDDataCallBack.h"
#include <iostream>

using namespace std;

#define IMG_SAVE_PATH	"./"

IDDataCallBack::IDDataCallBack()
{
}


IDDataCallBack::~IDDataCallBack()
{
}

void IDDataCallBack::resultNotify(IDVIEWER::IDDevice *device, IDImage *image, IDDecodeInfo &decodeInfo)
{
	std::cout << "[IDDataCallBack]resultNotify,status:" << decodeInfo.decodeStatus << ",successCount:" << decodeInfo.successCount
		<< ",failedCount:" << decodeInfo.failedCount << ",decodeCount:" << decodeInfo.decodeCount << endl;

	vector<IDDecodeROIInfo> decodeROIVec = decodeInfo.decodeROI;

	for (IDDecodeROIInfo curDecodeROI : decodeROIVec)
	{
		cout << "[IDDataCallBack]Current decode ROI:" << curDecodeROI.roiIndex << endl;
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
	resultNotify(device, image);
}

int index_num = 0;
void IDDataCallBack::resultNotify(IDVIEWER::IDDevice *device, IDImage *image)
{
	string saveImagePath = string(IMG_SAVE_PATH).append("img_").append(to_string(index_num)).append(".bmp");
	cout << "[IDDataCallBack]save image:" << saveImagePath << endl;;
	bool saveRet = image->SaveImage(saveImagePath.c_str());
	cout << "[IDDataCallBack]save image ret:" << saveRet << endl;
	index_num++;
}

void IDDataCallBack::eventNotify(IDVIEWER::IDDevice *device, long eventID)
{
	std::cout << "[IDDataCallBack]eventNotify eventID:" << eventID << endl;
}
