#include "ApplicationData.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    ApplicationData data;
    data.init();
    return app.exec();
}
