#include "app.h"

#include <QException>
#include <QQmlContext>
#include "widget.h"
#include <QDebug>
#include <QList>
#include <QObject>
#include <QFileInfo>
#include <calculating.h>
#include <exception>

using namespace Kronstadt::Visual;

namespace {

const QString datSuffix{"dat"};
const QString iniSuffix{"ini"};

}

Application::Application()
    :_engine{}
    ,_mainComponent{&_engine, "qrc:/main.qml"}
    ,_rootObjectPtr{_mainComponent.create()}
    ,_widgetPtr{nullptr}
    ,_shapeOpt{std::nullopt}
    ,_configOpt{std::nullopt}
{
    if(!_rootObjectPtr) {
        throw QException{};
    }

    static const QString WidgetNameQML{"Kronstadt.Qml.Widget"};
    _widgetPtr = _rootObjectPtr->findChild<Widget*>(WidgetNameQML);

    if(!_widgetPtr) {
        throw QException{};
    }

    QObject::connect(_rootObjectPtr
                    ,SIGNAL(load(QUrl))
                    ,this
                    ,SLOT(load(QUrl)));

}

void Application::load(QUrl url) noexcept {
    QFileInfo fileInfo{url.path()};
    static const QString fileNotExistsWarning{
        "Файл не существует!"};
    static const QString hasNotPermissionsWarning{
        "Недостаточно прав на чтение!"};
    static const QString unknownFileSuffixWarning{
        "Неизвестный суффикс файла!"};
    static const QString notEnoughPointsInFileWarning{
        "Недостаточно точек в файле!"};
    static const QString canNotOpenFileWarning{
        "Невозможно открыть файл!"};
    static const QString fileLoadedWarning{
        "%1 файл загружен!"};
    static const QString updateWarning{
        "При обновлении данных произошла ошибка!"};

    if(!fileInfo.exists()) {
        warn(fileNotExistsWarning);
        return;
    }
    if(!fileInfo.permission(QFileDevice::ReadUser)) {
        warn(hasNotPermissionsWarning);
        return;
    }

    if((datSuffix != fileInfo.suffix()) &&
       (iniSuffix != fileInfo.suffix()))
    {
        warn(unknownFileSuffixWarning);
        return;
    }

    if(datSuffix == fileInfo.suffix()) {
        QFile file{fileInfo.absoluteFilePath()};
        std::optional<Core::Shape> shapeOpt{std::nullopt};
        try {
            shapeOpt = std::make_optional(Core::readShape(file));
        } catch(Core::NotEnoughPoints) {
            warn(notEnoughPointsInFileWarning);
            return;
        } catch(Core::CanNotOpenFile) {
            warn(canNotOpenFileWarning);
            return;
        }
        _shapeOpt = std::move(shapeOpt);
        warn(fileLoadedWarning.arg(fileInfo.suffix()));
    }
    if(iniSuffix == fileInfo.suffix()) {
        QFile file{fileInfo.absoluteFilePath()};
        std::optional<Core::Config> configOpt{std::nullopt};
        try {
            configOpt = std::make_optional(Core::readConfig(file));
        } catch(Core::CanNotOpenFile) {
            warn(canNotOpenFileWarning);
            return;
        }
        _configOpt = std::move(configOpt);
        warn(fileLoadedWarning.arg(fileInfo.suffix()));
    }
    try {
        updateWidgetData();
    } catch(::Kronstadt::Core::Calculating::GrahamScanException) {
        warn(updateWarning);
        return;
    }
}

void Application::warn(QString warning)  const noexcept {
    QMetaObject::invokeMethod(_rootObjectPtr
                             ,"warn"
                             ,Q_ARG(QVariant, warning));
}

void Application::updateWidgetData() const {
    using namespace ::Kronstadt::Core::Calculating;
    if(_shapeOpt) {
        _widgetPtr->path = _shapeOpt.value().toQPainterPath();

        _widgetPtr->pictureRect = pictureRect(
                    _shapeOpt.value());

        if(_configOpt) {

            auto frontVisionLineValue{
                frontVisionLine(_shapeOpt.value(), _configOpt.value())};
            _widgetPtr->frontVisualLine = frontVisionLineValue;

            auto behindVisionLineValue{
                behindVisionLine(_shapeOpt.value(), _configOpt.value())};
            _widgetPtr->behindVisualLine = behindVisionLineValue;

            _widgetPtr->waterLine = waterLine(
                        _shapeOpt.value(), _configOpt.value());

            //поправки для того, что бы размеры
            //не накладывались на другие объекты
            constexpr int heightSizeCorrection{5};
            constexpr int widthSizeCorrection{-5};
            constexpr int spectatorsSizeCorrection{-3};

            _widgetPtr->heightSize = heightSize(
                        _shapeOpt.value()
                       ,_shapeOpt.value().right().x() + heightSizeCorrection);

            _widgetPtr->frontSize = frontSize(
                        _shapeOpt.value()
                       ,_configOpt.value()
                       ,spectatorsSizeCorrection);

            _widgetPtr->behindSize = behindSize(
                        _shapeOpt.value()
                       ,_configOpt.value()
                       ,spectatorsSizeCorrection);

            _widgetPtr->widthSize = widthSize(_shapeOpt.value()
                                             ,widthSizeCorrection);

            _widgetPtr->pictureRect = pictureRect(
                        _shapeOpt.value(), _configOpt.value());
        }
        _widgetPtr->update();
    }
}
