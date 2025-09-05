#include "PageInstallation.h"

#include <QGridLayout>
#include <QLineEdit>
#include <QPushButton>
#include <QTextEdit>

PageInstallation::PageInstallation(QWidget* parent) : Page(parent)
{
    m_installationLog = new QTextEdit();
    m_installationLog->setReadOnly(true);
    m_installationLog->setFixedSize(800, 600);

    auto layout = new QGridLayout();
    layout->setContentsMargins(0, 16, 0, 16);
    m_frame->setLayout(layout);

    layout->addWidget(m_installationLog, 0, 0, Qt::AlignCenter);

    m_inputLineEdit = new QLineEdit();
    m_inputLineEdit->setFixedWidth(400);
    m_inputLineEdit->setPlaceholderText("Ответ на запрос установщика");
    layout->addWidget(m_inputLineEdit, 1, 0, Qt::AlignHCenter | Qt::AlignTop);

    connect(m_inputLineEdit, &QLineEdit::returnPressed, [this]() {
        emit signalInstallationInput(m_inputLineEdit->text());
        m_inputLineEdit->clear();
    });

    m_buttonBack->setEnabled(false);
    m_buttonForward->setEnabled(false);
}

void PageInstallation::onEnter()
{
    m_installationLog->clear();
    m_inputLineEdit->clear();
    m_buttonBack->setEnabled(false);
    m_buttonForward->setEnabled(false);
}

void PageInstallation::appendLogText(QString text)
{
    m_installationLog->append(text);
}

void PageInstallation::onInstallationFinished()
{
    m_buttonBack->setEnabled(true);
    m_buttonForward->setEnabled(true);
}
