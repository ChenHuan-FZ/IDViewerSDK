#pragma once

#include <QString>
#include <cstdint>
#include <QMessageBox>
#include <QWidget>
#include <QRegularExpression>
#include <QRegularExpressionMatch>

#include <QImage>
#include <QColor>

#include "IDViewerSDK.h"

#if defined(_WIN32) || defined(_WIN64)
#include <WS2tcpip.h>
#include <iphlpapi.h>
#pragma comment(lib, "Ws2_32.lib")
#pragma comment(lib, "wsock32.lib")
#pragma comment(lib, "IPHlpApi.Lib")
#else
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <unistd.h>
#include <netdb.h>
#include <ifaddrs.h>
#endif

class Utils
{
public:
	static QString i4tos(uint32_t ip);
	static unsigned int ip_stoi(const QString ip);
	static void showMsg(QWidget *parent, const QString m, unsigned int nErrorNum);
	static void showMsg(QWidget *parent, const QString msg);
};

