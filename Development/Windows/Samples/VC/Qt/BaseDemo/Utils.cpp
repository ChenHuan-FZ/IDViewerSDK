#include "Utils.h"

QString Utils::i4tos(uint32_t ip)
{
#if defined(_WIN32) || defined(_WIN64)
	struct in_addr addr;
	addr.s_addr = ip;
	char buf[INET_ADDRSTRLEN]; // INET_ADDRSTRLEN is defined to be 16

	if (inet_ntop(AF_INET, &addr, buf, INET_ADDRSTRLEN) == nullptr) {
		// Handle error case if inet_ntop fails
		return QString();
	}

	return QString("%1").arg(buf);
#else
	struct in_addr addr = { 0 };
	addr.s_addr = ip;
	char buf[INET_ADDRSTRLEN] = { 0 };

	if (inet_ntop(AF_INET, &addr, buf, INET_ADDRSTRLEN) == nullptr)
	{
		return QString();
	}

	return QString::fromLocal8Bit(reinterpret_cast<char*>(buf));
#endif
}

unsigned int Utils::ip_stoi(const QString ip)
{
	unsigned int val = 0;
	if (!ip.isEmpty()) {
		QRegularExpression r("^([0-9]{1,3})\\.([0-9]{1,3})\\.([0-9]{1,3})\\.([0-9]{1,3})$");
		QRegularExpressionMatch m = r.match(ip);
		if (m.hasMatch()) {
			for (int i = 4; i >= 1; i--) {
				val <<= 8;
				val |= m.captured(i).toUInt();
			}
		}
	}
	return val;
}

void Utils::showMsg(QWidget *parent, const QString m, unsigned int nErrorNum)
{
	QString errorMsg = m;
	if (nErrorNum != 0)
	{
		errorMsg.append(", Error code = ").append(QString::number(nErrorNum));
	}

	errorMsg.append(" ");

	switch (nErrorNum)
	{
	case ID_ERROR_ALREADY_INIT: errorMsg += "Already initialized."; break;
	case ID_ERROR_NOT_INIT: errorMsg += "Not initialized."; break;
	case ID_ERROR_CREATE_DEVICE_INFO_NOT_EXSIST: errorMsg += "Device info does not exist."; break;
	case ID_ERROR_SET_IP_DEVICE_ALREADY_CREATED: errorMsg += "Device with IP already created."; break;
	case ID_ERROR_DEVICE_HAVE_OPENED: errorMsg += "Device already opened."; break;
	case ID_ERROR_OPEN_DEVICE_CONNECT_PARAMS_ERROR: errorMsg += "Device connection parameter error."; break;
	case ID_ERROR_OPEN_DEVICE_CONNECT_IS_CREATE: errorMsg += "Device connection already created."; break;
	case ID_ERROR_OPEN_DEVICE_CONNECT_SOCKET_FAILED: errorMsg += "Device socket creation failed."; break;
	case ID_ERROR_OPEN_DEVICE_CONNECT_FAILED: errorMsg += "Device connection failed."; break;
	case ID_ERROR_DEVICE_NOT_OPEN: errorMsg += "Device not open."; break;
	case ID_ERROR_DEVICE_IS_RUNNING: errorMsg += "Device is in running mode."; break;
	case ID_ERROR_DEVICE_IS_DEBUGGING: errorMsg += "Device is in debugging mode."; break;
	case ID_ERROR_DEVICE_QUERY_HARDWARE_INFO_FAILED: errorMsg += "Query hardware info failed."; break;
	case ID_ERROR_OPEN_DEVICE_CREATE_DATA_RECEIVED_FAILED: errorMsg += "Failed to create data receiving service."; break;
	case ID_ERROR_OPEN_DEVICE_SOLUTION_MANAGER_CONNECTION_FAILED: errorMsg += "Failed to connect to solution manager."; break;
	case ID_ERROR_SOLUTION_MANAGER_TIMEOUT: errorMsg += "Solution manager timeout."; break;
	case ID_ERROR_SOLUTION_MANAGER_CAN_NOT_DELETE_CURRENT_SOLUTION: errorMsg += "Cannot delete current solution."; break;
	case ID_ERROR_SOLUTION_MANAGER_CURRENT_SOLUTION_NOT_EXISTED: errorMsg += "Current solution does not exist."; break;
	case ID_ERROR_SET_IP_ADDRESS_INVALID: errorMsg += "Invalid IP address."; break;
	case ID_ERROR_SET_IP_MASK_INVALID: errorMsg += "Invalid subnet mask."; break;
	case ID_ERROR_SET_IP_GATEWAY_INVALID: errorMsg += "Invalid gateway address."; break;
	case ID_ERROR_SET_IP_ADDRESS_GATEWAY_NOT_IN_SAME_SUBNET: errorMsg += "IP and gateway not in same subnet."; break;
	case ID_ERROR_SET_IP_ADDRESS_ALREADY_EXISTED: errorMsg += "IP address already exists."; break;
	case ID_ERROR_SOLUTION_MANAGER_SOLUTION_NAME_INVALID: errorMsg += "Invalid solution name (contains special characters)."; break;
	case ID_ERROR_SET_PARAMS_CAN_NOT_WHEN_RUNNING: errorMsg += "Cannot set this parameter while running."; break;
	case ID_ERROR_SET_PARAMS_ROI_NOT_EXISTED: errorMsg += "ROI to delete does not exist."; break;
	case ID_ERROR_DEBUG_RESPONSE_TYPE_ERROR: errorMsg += "Debug response type mismatch."; break;
	case ID_ERROR_DEVICE_TYPE_NO_SUCH_FUNCTION: errorMsg += "Function not supported by this device type."; break;
	case ID_ERROR_DEBUG_GET_FOCUS_FAILED: errorMsg += "Get focus failed."; break;
	case ID_ERROR_DEBUG_AUTO_FOCUS_FAILED: errorMsg += "Auto focus failed."; break;
	case ID_ERROR_SOLUTION_LOAD_CONTENT_ERROR: errorMsg += "Solution content parsing failed."; break;
	case ID_ERROR_SOLUTION_PARAMS_INDEX_ERROR: errorMsg += "Solution parameter group error."; break;
	case ID_ERROR_SOLUTION_ILLUMINAN_INDEX_ERROR: errorMsg += "Light channel index error."; break;
	case ID_ERROR_SOLUTION_ILLUMINAN_BRIGHTNESS_VALUE_ERROR: errorMsg += "Light brightness value error."; break;
	case ID_ERROR_SOLUTION_DOWNLOAD_ERROR: errorMsg += "Solution download failed."; break;
	case ID_ERROR_IMAGE_CAPTURE_TIMEOUT: errorMsg += "Image capture timeout."; break;
	case ID_ERROR_ROI_ADD_LIMIT_REACHED: errorMsg += "ROI addition limit reached."; break;
	case ID_ERROR_SET_PARAMS_CODETYPE_NOT_EXISTED: errorMsg += "Code type to delete does not exist."; break;
	case ID_ERROR_DEVICE_NOT_IN_FREE_ACQUISITION_MODE: errorMsg += "Camera not in free acquisition mode."; break;
	case ID_ERROR_SET_PARAMS_OCR_NOT_EXISTED: errorMsg += "OCR to delete does not exist."; break;
	case ID_ERROR_CONFIG_LOAD_CONTENT_ERROR: errorMsg += "Configuration content parsing failed."; break;
	case ID_ERROR_CONFIG_ITEM_NOT_EXISTED: errorMsg += "Configuration item does not exist."; break;
	case ID_ERROR_CONFIG_ITEM_SET_FAILED: errorMsg += "Failed to set configuration item."; break;
	case ID_ERROR_CONFIG_ITEM_GET_FAILED: errorMsg += "Failed to get configuration item."; break;
	case ID_ERROR_DO_ADD_LIMIT_RECHED: errorMsg += "DO channel addition limit reached."; break;
	case ID_ERROR_TRIGGER_SOURCE_NO_EXISTED: errorMsg += "Trigger source does not exist."; break;
	case ID_ERROR_PARAM_NO_FOUND: errorMsg += "Parameter not found."; break;
	case ID_ERROR_PARAM_POSITION_INVALID: errorMsg += "Parameter coordinate invalid."; break;
	case ID_ERROR_SET_PARAMS_CAN_NOT_WHEN_DEBUGING: errorMsg += "Cannot set this parameter during debugging."; break;
	case ID_ERROR_DI_ADD_LIMIT_RECHED: errorMsg += "DI channel addition limit reached."; break;
	case ID_ERROR_CANNOT_DISABLE_LAST_ENABLED_PARAMS_GROUP: errorMsg += "Cannot disable the last enabled parameter group."; break;
	case ID_ERROR_DEVICE_NOT_DEBUGGING: errorMsg += "Device is not in debugging mode."; break;
	case ID_ERROR_ENVIRONMENT_VARIABLE_EXISTS: errorMsg += "Environment variable already exists."; break;
	case ID_ERROR_ENVIRONMENT_VARIABLE_NOT_FOUND: errorMsg += "Environment variable not found."; break;
	case ID_ERROR_INVALID_PARAM: errorMsg += "Invalid parameter value."; break;
	default: errorMsg += "Unknown error."; break;
	}

	QMessageBox::warning(parent, QString("BaseDemo"), errorMsg, QMessageBox::Ok);
}

void Utils::showMsg(QWidget *parent, const QString msg)
{
	QMessageBox::warning(parent, QString("BaseDemo"), msg, QMessageBox::Ok);
}