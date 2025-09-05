#include "Page.h"

#include <QFrame>
#include <QGridLayout>
#include <QPushButton>
Page::Page(QWidget* parent) : QWidget(parent)
{
    auto layout = new QGridLayout();
    setLayout(layout);

    m_frame = new QFrame();
    m_frame->setFrameStyle(QFrame::Raised);
    m_frame->setFrameShape(QFrame::StyledPanel);
    layout->addWidget(m_frame, 0, 0, 1, 3);

    m_buttonBack = new QPushButton("Назад");
    m_buttonForward = new QPushButton("Далее");

    layout->addWidget(m_buttonBack, 1, 0);
    layout->addWidget(new QWidget(), 1, 1);
    layout->addWidget(m_buttonForward, 1, 2);

    layout->setColumnStretch(0, 0);
    layout->setColumnStretch(1, 1);
    layout->setColumnStretch(2, 0);

    layout->setRowStretch(0, 1);
    layout->setRowStretch(1, 0);

    connect(m_buttonBack, &QPushButton::clicked, this, &This::signalBack);
    connect(m_buttonForward, &QPushButton::clicked, this, &This::signalForward);
}

void Page::onEnter()
{

}

void Page::onLeave()
{

}
