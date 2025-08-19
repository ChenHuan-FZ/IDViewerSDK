#include "BaseDemo.h"
#include <QtWidgets/QApplication>

int main(int argc, char *argv[])
{
	IDVIEWER::IDVIEWER_Init();

	QApplication a(argc, argv);
	BaseDemo w;
	w.show();

	QObject::connect(&a, &QCoreApplication::aboutToQuit, []() {
		IDVIEWER::IDVIEWER_UnInit();
	});

	return a.exec();
}
