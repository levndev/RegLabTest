#include "MainWindow.h"

#include <QApplication>
#include <QComboBox>
#include <QFileInfo>
#include <QGridLayout>
#include <QLabel>
#include <QProcess>
#include <QPushButton>
#include <QStackedWidget>
#include <QTextEdit>

#include "Page.h"
#include "PageInstallation.h"

MainWindow::MainWindow(QWidget* parent) : QWidget(parent)
{
    {
        auto layout = new QGridLayout();
        layout->setContentsMargins(0, 0, 0, 0);
        setLayout(layout);

        m_stackedWidget = new QStackedWidget(this);
        layout->addWidget(m_stackedWidget);
    }

    auto addPage = [this](Page* page, QString backText, QString forwardText) -> QGridLayout* {
        auto frame = page->frame();
        QGridLayout* layout = qobject_cast<QGridLayout*>(frame->layout());
        if (layout == nullptr)
        {
            layout = new QGridLayout;
            frame->setLayout(layout);
        }

        if (backText.isNull())
            page->buttonBack()->setVisible(false);
        else
            page->buttonBack()->setText(backText);

        if (forwardText.isNull())
            page->buttonForward()->setVisible(false);
        else
            page->buttonForward()->setText(forwardText);

        connect(page, &Page::signalBack, this, &This::previousPage);
        connect(page, &Page::signalForward, this, &This::nextPage);

        m_stackedWidget->addWidget(page);
        m_pages.append(page);

        return layout;
    };

    auto page0Layout = addPage(new Page(), QString(), "Далее");
    page0Layout->addWidget(new QLabel("Назаров"), 0, 0, Qt::AlignCenter);

    auto pageSelection = new Page();
    auto pageSelectionLayout = addPage(pageSelection, "Назад", "Установить");
    m_packageComboBox = new QComboBox();
    pageSelectionLayout->addWidget(m_packageComboBox, 0, 0, Qt::AlignCenter);

    connect(pageSelection, &Page::signalForward, this, &This::onPackageSelected);

    m_pageInstallation = new PageInstallation();
    addPage(m_pageInstallation, QString("Назад"), QString("Завершить"));

    connect(m_pageInstallation, &Page::signalForward, qApp, &QApplication::quit);
    connect(m_pageInstallation, &PageInstallation::signalInstallationInput, this,
            &This::signalInstallationInput);

    m_stackedWidget->setCurrentIndex(0);
}

MainWindow::~MainWindow()
{
}

void MainWindow::addDistrFiles(QStringList distrFilesPaths)
{
    for (const auto& path : distrFilesPaths)
    {
        QFileInfo info(path);
        m_packages.append({ info.completeBaseName(), path });
    }

    updateComboBox();
}

void MainWindow::appendInstallationLogText(QString text)
{
    m_pageInstallation->appendLogText(text);
}

void MainWindow::onInstallationFinished()
{
    m_pageInstallation->onInstallationFinished();
}

void MainWindow::updateComboBox()
{
    m_packageComboBox->clear();
    for (int i = 0; i < m_packages.count(); ++i)
    {
        m_packageComboBox->addItem(m_packages[i].displayName, i);
    }
}

void MainWindow::previousPage()
{
    int current = m_stackedWidget->currentIndex();
    int previous = current - 1;
    if (previous >= 0)
    {
        m_pages[current]->onLeave();
        m_stackedWidget->setCurrentIndex(previous);
        m_pages[previous]->onEnter();
    }
}

void MainWindow::nextPage()
{
    int current = m_stackedWidget->currentIndex();
    int next = current + 1;
    if (next < m_stackedWidget->count())
    {
        m_pages[current]->onLeave();
        m_stackedWidget->setCurrentIndex(next);
        m_pages[next]->onEnter();
    }
}

void MainWindow::onPackageSelected()
{
    QVariant data = m_packageComboBox->currentData();
    if (!data.isNull())
    {
        emit signalInstallPackage(m_packages[data.toInt()].filePath);
    }
}
