#pragma once

#include <QObject>
#include <QProcess>

#include "MainWindow.h"

class ApplicationData : public QObject
{
    Q_OBJECT
    using This = ApplicationData;

public:
    void init();

public slots:
    void installPackage(QString filePath);
    void onInstallationInput(QString input);

private slots:
    void onProcessFinished(int code, QProcess::ExitStatus status);

private:
    QScopedPointer<MainWindow> m_mainWindow{ nullptr };

    QProcess* m_currentProcess{ nullptr };
    QString m_tmpFile;
};
