#pragma once

#include <QPointF>
#include <QObject>
#include <QException>
#include <vector>
#include <optional>

class QPainterPath;
class QFile;

namespace Kronstadt::Core {

class Shape {
public:
    explicit Shape(std::vector<QPointF>&);
    explicit Shape() = delete;
    ~Shape() = default;
    Shape(const Shape&) = delete;
    Shape& operator=(const Shape&) = delete;
    Shape(Shape&&) = default;
    Shape& operator=(Shape&&) = default;
    double width() const noexcept;
    double height() const noexcept;
    QPointF right() const noexcept;
    QPointF left() const noexcept;
    QPointF top() const noexcept;
    QPointF bottom() const noexcept;
    QPainterPath toQPainterPath() const noexcept;
    static void declareType() noexcept;
    const std::vector<QPointF>& vector() const noexcept;
private:
    std::vector<QPointF> _points;
};


struct Config {
    Config() = default;
    ~Config() = default;
    Config(const Config&) = delete;
    Config& operator=(const Config&) = delete;
    Config(Config&&) = default;
    Config& operator=(Config&&) = default;
    std::optional<double> dim{std::nullopt};
    std::optional<QPointF> frontEye{std::nullopt};
    std::optional<QPointF> behindEye{std::nullopt};
    std::optional<double> frontEdge{std::nullopt};
    std::optional<double> behindEdge{std::nullopt};
};


Config readConfig(QFile&) ;
Shape readShape(QFile&) ;

class ReaderException: public QException{};
class CanNotOpenFile: public ReaderException{};
class NotEnoughPoints: public ReaderException{};

}

