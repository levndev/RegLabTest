#pragma once

#include <QWidget>

class QPushButton;
class QFrame;

class Page : public QWidget
{
    Q_OBJECT
    using This = Page;

public:
    explicit Page(QWidget* parent = nullptr);

    inline QFrame* frame();
    inline QPushButton* buttonBack();
    inline QPushButton* buttonForward();

public slots:
    virtual void onEnter();
    virtual void onLeave();

signals:
    void signalBack();
    void signalForward();

protected:
    QFrame* m_frame{ nullptr };
    QPushButton* m_buttonBack{ nullptr };
    QPushButton* m_buttonForward{ nullptr };
};

QFrame* Page::frame()
{
    return m_frame;
}

QPushButton* Page::buttonBack()
{
    return m_buttonBack;
}

QPushButton* Page::buttonForward()
{
    return m_buttonForward;
}
