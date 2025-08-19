#include "IPConfigWidget.h"

IPConfigWidget::IPConfigWidget( QWidget *parent, IDDeviceInfo &deviceInfo)
	: QDialog(parent),
	m_curDeviceInfo(deviceInfo)
{
	ui.setupUi(this);

	connect(ui.pushButton_ok, SIGNAL(clicked()), this, SLOT(on_pushButton_ok()));
	connect(ui.pushButton_cancel, SIGNAL(clicked()), this, SLOT(on_pushButton_cancel()));

	refreshUI();
}


IPConfigWidget::~IPConfigWidget()
{
}

void IPConfigWidget::on_pushButton_ok()
{
	string ip = QString(ui.lineEdit_ip->text()).toStdString();
	string mask = QString(ui.lineEdit_mask->text()).toStdString();
	string gateway = QString(ui.lineEdit_gateway->text()).toStdString();

	// ch:设置设备IP地址 | en:Set device IP address
	long nRet = IDVIEWER::IDVIEWER_SetIP(m_curDeviceInfo, ip, mask, gateway, true);
	if (ID_OK != nRet)
	{
		Utils::showMsg(this, QString("Modify Camera IP failed"), nRet);
	}
	else
	{
		printf("set IP success!\n");
		this->accept();
	}
}

void IPConfigWidget::on_pushButton_cancel()
{
	this->close();
}

void IPConfigWidget::refreshUI()
{
	QString ip = m_curDeviceInfo.cameraIP.c_str();
	QString mask = m_curDeviceInfo.cameraNetMask.c_str();
	QString gateway = m_curDeviceInfo.cameraGateWay.c_str();

	ui.lineEdit_ip->setText(ip);
	ui.lineEdit_mask->setText(mask);
	ui.lineEdit_gateway->setText(gateway);
}