#include "ApplicationData.h"

#include <QDebug>
#include <QDirIterator>
#include <QProcess>

#ifndef DISTR_DIR
#define DISTR_DIR distr
#endif

#define _STRINGIFY(s) #s
#define STRINGIFY(s) _STRINGIFY(s)

namespace
{
constexpr const char* distrDir = STRINGIFY(DISTR_DIR);

} // namespace

#undef _STRINGIFY
#undef STRINGIFY

void ApplicationData::init()
{
    QStringList files;
    QDirIterator it(QString(":/%0").arg(distrDir));
    qInfo() << "Доступные пакеты:";
    while (it.hasNext())
    {
        QString path = it.next();
        files.append(path);
        qInfo() << path;
    }

    m_mainWindow.reset(new MainWindow());
    m_mainWindow->addDistrFiles(files);
    m_mainWindow->show();

    connect(m_mainWindow.data(), &MainWindow::signalInstallPackage, this, &This::installPackage);
    connect(m_mainWindow.data(), &MainWindow::signalInstallationInput, this,
            &This::onInstallationInput);
}

void ApplicationData::installPackage(QString filePath)
{
    if (m_currentProcess != nullptr)
        return;

    QFileInfo info(filePath);
    m_tmpFile = QString("/tmp/%0").arg(info.fileName());
    QFile::copy(filePath, m_tmpFile);

    m_currentProcess = new QProcess(this);
    m_currentProcess->setProcessChannelMode(QProcess::MergedChannels);

    connect(m_currentProcess, &QProcess::readyReadStandardOutput, [this]() {
        m_mainWindow->appendInstallationLogText(
            QString::fromLocal8Bit(m_currentProcess->readAllStandardOutput()));
    });

    connect(m_currentProcess, qOverload<int, QProcess::ExitStatus>(&QProcess::finished), this,
            &This::onProcessFinished);

    m_currentProcess->start("/usr/bin/pkexec", QStringList{ "apt", "install", m_tmpFile, "-y" });
}

void ApplicationData::onInstallationInput(QString input)
{
    if (m_currentProcess == nullptr)
        return;

    input += "\r\n";
    m_mainWindow->appendInstallationLogText(input);

    m_currentProcess->write(input.toLocal8Bit());
}

void ApplicationData::onProcessFinished(int code, QProcess::ExitStatus status)
{
    if (!m_tmpFile.isNull())
    {
        QFile::remove(m_tmpFile);
        m_tmpFile = QString();
    }

    if (m_currentProcess == nullptr)
        return;

    m_currentProcess->deleteLater();
    m_currentProcess = nullptr;

    if (code != 0 || status != QProcess::NormalExit)
        m_mainWindow->appendInstallationLogText("Ошибка установки.\n");
    else
        m_mainWindow->appendInstallationLogText("Установка завершена.\n");
    m_mainWindow->onInstallationFinished();
}
