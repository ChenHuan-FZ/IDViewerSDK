#pragma once
#include "IDViewerSDK.h"

using namespace IDVIEWER;

class IDDataCallBack :
	public IDCallback
{
public:
	IDDataCallBack();
	~IDDataCallBack();

public:
	void resultNotify(IDDevice *device, IDImage *image, IDDecodeInfo &decodeInfo) override;

	void resultNotify(IDDevice *device, IDImage *image) override;
	//事件信息回调
	void eventNotify(IDDevice *device, long eventID) override;
};

