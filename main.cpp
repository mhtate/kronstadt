
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include "reading.h"
#include "calculating.h"
#include <QFile>
#include <QDebug>
#include <QLineF>
#include "widget.h"
#include "app.h"
#include <QRegularExpression>
#include <QFile>

int main(int argc, char *argv[])
{
    QGuiApplication app_{argc, argv};

    Kronstadt::Visual::Widget::declareType();

    Kronstadt::Visual::Application app{};

    return app_.exec();
}

