#include "reading.h"

#include <QPainterPath>
#include <QFile>
#include <algorithm>
#include <QDebug>
#include <QtQuick>
#include <QRegularExpression>
#include <optional>

using namespace Kronstadt::Core;

namespace {

QString _readFile(QFile& file) {
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        throw CanNotOpenFile{};
    }
    return QString{file.readAll()};
}

std::optional<double> _findConfigValue(const QString& text
                                ,const QString& valueName)
{
    const QString groupValueName{"value"};
    const QString commonConfigPattern{
        QString{"%2\\s*=\\s*(?<%1>.*)\\n{0,}"}.arg(groupValueName)};
    QRegularExpression re{commonConfigPattern.arg(valueName)};
    auto match = re.match(text);
    if(match.hasMatch()) {
        bool ok;
        auto value = match.captured(groupValueName).toDouble(&ok);
        if(ok) {
            return std::make_optional<>(value);
        }
    }
    return {std::nullopt};
}

std::vector<QPointF> _findPoints(const QString& text) {
    static const QString groupXName{"x"};
    static const QString groupYName{"y"};
    static const QString digitsPattern{
        QString{"(?<%1>[\\d\\.\\-]+)\\s*(?<%2>[\\d\\.\\-]+)\\n{0,}"}.arg(
                    groupXName).arg(groupYName)};
    QRegularExpression re{digitsPattern};
    QRegularExpressionMatchIterator i = re.globalMatch(text);
    std::vector<QPointF> points{};
    while (i.hasNext()) {
        auto match{i.next()};
        bool okX, okY;
        auto x = match.captured(groupXName).toDouble(&okX);
        auto y = match.captured(groupYName).toDouble(&okY);
        if(okX && okY) {
            points.push_back({x, y});
        }
    }
    return points;
}

}

Config Kronstadt::Core::readConfig(QFile &file) {
    auto dataString{_readFile(file)};

    auto optional_x_f{_findConfigValue(dataString, "x_f")};
    auto optional_y_f{_findConfigValue(dataString, "y_f")};
    auto optional_x_a{_findConfigValue(dataString, "x_a")};
    auto optional_y_a{_findConfigValue(dataString, "y_a")};
    auto optional_T{_findConfigValue(dataString, "T")};
    auto optional_max_edge_f{_findConfigValue(dataString, "max_edge_f")};
    auto optional_max_edge_a{_findConfigValue(dataString, "max_edge_a")};

    Config config{};

    if(optional_T) {
        config.dim = std::move(optional_T);
    }

    if(optional_max_edge_f) {
        config.frontEdge = std::move(optional_max_edge_f);
    }

    if(optional_max_edge_a) {
        config.behindEdge = std::move(optional_max_edge_a);
    }

    if(optional_x_f && optional_y_f) {
        config.frontEye = std::make_optional<>(
                    QPointF{optional_x_f.value()
                           ,optional_y_f.value()});
    }

    if(optional_x_a && optional_y_a) {
        config.behindEye = std::make_optional<>(
                    QPointF{optional_x_a.value()
                           ,optional_y_a.value()});
    }

    return config;
}

Shape Kronstadt::Core::readShape(QFile &file) {
    auto dataString{_readFile(file)};

    auto vector{_findPoints(dataString)};
    return Shape{vector};
}

Shape::Shape(std::vector<QPointF>& vector)
    : _points{vector}
{
    const int MinPointVectorSize{2};
    //если в векторе меньше 2 точек, то лучше просто не создавать Shape
    if(vector.size() < MinPointVectorSize) {
        throw NotEnoughPoints{};
    }
}

double Shape::width() const noexcept {
    auto pair = std::minmax_element(
                _points.begin()
                ,_points.end()
                ,[](const QPointF& a
                   ,const QPointF& b) -> bool
                 {
                     return a.x() < b.x();
                 }
    );
    return std::abs((*pair.first).x() - (*pair.second).x());
}

double Shape::height() const noexcept {
    auto pair = std::minmax_element(
                _points.begin()
                ,_points.end()
                ,[](const QPointF& a
                   ,const QPointF& b) -> bool
                 {
                     return a.y() < b.y();
                 }
    );
    return std::abs((*pair.first).y() - (*pair.second).y());
}

QPointF Shape::right() const noexcept {
    auto right = std::max_element(
                _points.begin()
                ,_points.end()
                ,[](const QPointF& a
                   ,const QPointF& b) -> bool
                 {
                     return a.x() < b.x();
                 }
    );
    return {*right};
}

QPointF Shape::left() const noexcept {
    auto left = std::max_element(
                _points.begin()
                ,_points.end()
                ,[](const QPointF& a
                   ,const QPointF& b) -> bool
                 {
                     return a.x() > b.x();
                 }
    );
    return {*left};
}

QPointF Shape::top() const noexcept {
    auto top = std::max_element(
                _points.begin()
                ,_points.end()
                ,[](const QPointF& a
                   ,const QPointF& b) -> bool
                 {
                     return a.y() < b.y();
                 }
    );
    return {*top};
}

QPointF Shape::bottom() const noexcept {
    auto bottom = std::max_element(
                _points.begin()
                ,_points.end()
                ,[](const QPointF& a
                   ,const QPointF& b) -> bool
                 {
                     return a.y() > b.y();
                 }
    );
    return {*bottom};
}

QPainterPath Shape::toQPainterPath() const noexcept {
    QPainterPath path{};
    for(const auto& point: _points) {
        path.lineTo(point);
    }
    return path;
}

const std::vector<QPointF>& Shape::vector() const noexcept {
    return _points;
}
