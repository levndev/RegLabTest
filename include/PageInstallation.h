#pragma once

#include "Page.h"

class QTextEdit;
class QLineEdit;

class PageInstallation : public Page
{
    Q_OBJECT
    using This = PageInstallation;

public:
    explicit PageInstallation(QWidget* parent = nullptr);

public slots:
    void onEnter() override;

    void appendLogText(QString text);
    void onInstallationFinished();

signals:
    void signalInstallationInput(QString input);

protected:
    QTextEdit* m_installationLog{ nullptr };
    QLineEdit* m_inputLineEdit{ nullptr };
};
