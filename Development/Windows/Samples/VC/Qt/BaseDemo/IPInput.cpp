#include "IPInput.h"
#include <QHBoxLayout>
#include <QString>
#include <QStringList>

IPInput::IPInput(QWidget *parent)
	: QLineEdit(parent)
{
	QRegExp rx("(2[0-5]{2}|2[0-4][0-9]|1?[0-9]{1,2})");
	QHBoxLayout *pHBox = new QHBoxLayout(this);
	pHBox->setSpacing(10);
	pHBox->setContentsMargins(4, 4, 4, 4);
	for (int i = 0; i < 4; i++)
	{
		m_lineEdit[i] = new QLineEdit(this);
		//m_lineEdit[i]->setStyleSheet("margin: 1px");
		m_lineEdit[i]->setStyleSheet("QLineEdit::disabled{background-color: #F3F3F4;color: rgba(15,22,39,30%);}");
		m_lineEdit[i]->setFrame(false);
		m_lineEdit[i]->setMaxLength(3);
		m_lineEdit[i]->setAlignment(Qt::AlignCenter);
		m_lineEdit[i]->installEventFilter(this);
		m_lineEdit[i]->setValidator(new QRegExpValidator(rx, this));
		m_lineEdit[i]->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);

		connect(m_lineEdit[i], SIGNAL(textChanged(QString)), this, SIGNAL(textChanged(QString)));

		pHBox->addWidget(m_lineEdit[i]);
	}
	this->setReadOnly(true);
}

IPInput::~IPInput()
{

}

void IPInput::setText(const QString& strIP)
{
	if (!isTextValid(strIP))
	{
		//QMessageBox::warning(this, QObject::tr("Warning"), QObject::tr("Your IP Address is Invalid!"), QMessageBox::StandardButton::Ok);
		return;
	}
	else
	{
		QStringList ipList = strIP.split(".");
		for (int i = 0; i < ipList.size(); i++)
		{
			m_lineEdit[i]->setText(ipList[i]);
		}
	}
}

void IPInput::setText(const QStringList& strIPList)
{
	for (int i = 0; i < 4; i++)
	{
		m_lineEdit[i]->setText(strIPList[i]);
	}
}

QString IPInput::text() const
{
	QString strIP;
	for (int i = 0; i < 4; i++)
	{
		strIP.append(m_lineEdit[i]->text());
		if (i != 3)
		{
			strIP.append(".");
		}

	}
	return strIP;
}

void IPInput::changeEvent(QEvent* ev)
{
	//if (ev->type() == QEvent::LanguageChange)
	//{
	//	//ui.retranslateUi(this);
	//}
	//else
	//{
	//	QWidget::changeEvent(ev);
	//}

	QWidget::changeEvent(ev);
}

void IPInput::paintEvent(QPaintEvent* ev)
{
	QWidget::paintEvent(ev);
	QPainter painter(this);
	QBrush brush;
	brush.setStyle(Qt::BrushStyle::SolidPattern);
	brush.setColor(Qt::black);
	painter.setBrush(brush);

	int width = 0;
	for (int i = 0; i < 3; i++)
	{
		width += m_lineEdit[i]->width() + (i == 0 ? 3 : 10);//布局的间隔
		//painter.drawEllipse(width, height() / 2 - 2, 1, 1);
		painter.drawEllipse(width, height() - 5, 1, 1);
	}
}

bool IPInput::eventFilter(QObject* obj, QEvent* ev)
{
	if (children().contains(obj) && QEvent::KeyPress == ev->type())
	{
		QKeyEvent *keyEvent = dynamic_cast<QKeyEvent *>(ev);
		QLineEdit *pEdit = qobject_cast<QLineEdit *>(obj);
		switch (keyEvent->key())
		{
		case Qt::Key_0:
		case Qt::Key_1:
		case Qt::Key_2:
		case Qt::Key_3:
		case Qt::Key_4:
		case Qt::Key_5:
		case Qt::Key_6:
		case Qt::Key_7:
		case Qt::Key_8:
		case Qt::Key_9:
		{
			QString strText = pEdit->text();
			if (pEdit->selectedText().length())
			{
				pEdit->text().replace(pEdit->selectedText(), QChar(keyEvent->key()));
			}
			else if (strText.length() == 3 || strText.length() < 3 && strText.toInt() * 10 > 255)
			{
				int index = getIndex(pEdit);
				if (index != -1 && index != 3)
				{
					m_lineEdit[index + 1]->setFocus();
					m_lineEdit[index + 1]->selectAll();
				}
			}
			else if (strText.length() == 2 && strText.toInt() * 10 < 255)
			{
				if (Qt::Key_0 == keyEvent->key() && strText.toInt())
				{
					pEdit->setText(strText.insert(pEdit->cursorPosition(), QChar(Qt::Key_0)));
				}

				int index = getIndex(pEdit);
				if (index != -1 && index != 3)
				{
					m_lineEdit[index + 1]->setFocus();
					m_lineEdit[index + 1]->selectAll();
				}

			}
		}
		break;
		case Qt::Key_Backspace:
		{
			QString strText = pEdit->text();
			if (!strText.length() || strText.length() && !pEdit->cursorPosition())
			{
				int index = getIndex(pEdit);
				if (index != -1 && index != 0)
				{
					m_lineEdit[index - 1]->setFocus();
					int length = m_lineEdit[index - 1]->text().length();
					m_lineEdit[index - 1]->setCursorPosition(length ? length : 0);
				}
			}
		}
		break;
		case Qt::Key_Left:
		{
			if (!pEdit->cursorPosition())
			{
				int index = getIndex(pEdit);
				if (index != -1 && index != 0)
				{
					m_lineEdit[index - 1]->setFocus();
					int length = m_lineEdit[index - 1]->text().length();
					m_lineEdit[index - 1]->setCursorPosition(length ? length : 0);
				}
			}
		}
		break;
		case Qt::Key_Right:
		{
			if (pEdit->cursorPosition() == pEdit->text().length())
			{
				int index = getIndex(pEdit);
				if (index != -1 && index != 3)
				{
					m_lineEdit[index + 1]->setFocus();
					m_lineEdit[index + 1]->setCursorPosition(0);
				}
			}
		}
		break;
		default:
			break;
		}
	}
	//return false;
	return QWidget::eventFilter(obj, ev);
}

int IPInput::getIndex(QLineEdit* pEdit)
{
	int index = -1;
	for (int i = 0; i < 4; i++)
	{
		if (pEdit == m_lineEdit[i])
			index = i;
	}
	return index;
}

bool IPInput::isTextValid(const QString& strIP)
{
	QRegExp rx2("\\b(?:(?:25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?)\\.){3}(?:25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?)\\b");
	if (!rx2.exactMatch(strIP))
		return false;
	return true;
}