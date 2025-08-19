#pragma once

#include <QDialog>
#include "ui_IPConfigWidget.h"

#include "Utils.h"
#include "IDViewerSDK.h"

using namespace IDVIEWER;
using namespace std;

class IPConfigWidget : public QDialog
{
	Q_OBJECT

public:
	IPConfigWidget(QWidget *parent, IDDeviceInfo &deviceInfo);
	~IPConfigWidget();

private slots:
	void on_pushButton_ok();
	void on_pushButton_cancel();

private:
	void refreshUI();

private:
	IDDeviceInfo m_curDeviceInfo;

private:
	Ui::IPConfigWidget ui;
};
