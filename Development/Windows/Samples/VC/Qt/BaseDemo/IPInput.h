#pragma once

#include <QLineEdit>
#include <QLineEdit>
#include <QValidator>
#include <QRegExp>
#include <QRegExpValidator>
#include <QMouseEvent>
#include <QPainter>
#include <QWidget>

class IPInput : public QLineEdit
{
	Q_OBJECT

public:
	IPInput(QWidget *parent = Q_NULLPTR);
	~IPInput();

public:
	void setText(const QString& strIP);
	void setText(const QStringList& strIPList);
	QString text() const;

protected:
	void changeEvent(QEvent* ev) override;
	void paintEvent(QPaintEvent* ev) override;
	bool eventFilter(QObject* obj, QEvent* ev) override;

protected:
	int getIndex(QLineEdit* pEdit);
	bool isTextValid(const QString& strIP);

private:
	QLineEdit* m_lineEdit[4];
};