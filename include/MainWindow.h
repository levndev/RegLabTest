#pragma once

#include <QMainWindow>

class QComboBox;
class QPushButton;
class QStackedWidget;
class Page;
class PageInstallation;

class MainWindow : public QWidget
{
    Q_OBJECT
    using This = MainWindow;

    struct SPackageData
    {
        QString displayName;
        QString filePath;
    };

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

public slots:
    void addDistrFiles(QStringList distrFilesPaths);
    void appendInstallationLogText(QString text);
    void onInstallationFinished();

private:
    void updateComboBox();

private slots:
    void previousPage();
    void nextPage();
    void onPackageSelected();

signals:
    void signalInstallPackage(QString filePath);
    void signalInstallationInput(QString input);

private:
    QVector<SPackageData> m_packages;

    QStackedWidget* m_stackedWidget{ nullptr };
    QVector<Page*> m_pages;

    QComboBox* m_packageComboBox{ nullptr };

    PageInstallation* m_pageInstallation{ nullptr };
};
