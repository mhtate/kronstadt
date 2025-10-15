#pragma once

#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include "widget.h"
#include <memory>
#include <optional>
#include "reading.h"

namespace Kronstadt::Visual {

class Application : public QObject {
    Q_OBJECT
public:
    explicit Application();

public slots:
    void load(QUrl) noexcept;
    void warn(QString) const noexcept;

private:
    QQmlApplicationEngine _engine;
    QQmlComponent _mainComponent;
    QObject* _rootObjectPtr;
    Widget* _widgetPtr;
    std::optional<Core::Shape> _shapeOpt;
    std::optional<Core::Config> _configOpt;

    void updateWidgetData() const;
};

}
