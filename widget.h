#pragma once

#include <QQuickPaintedItem>
#include <QPainterPath>
#include <QTransform>

namespace Kronstadt::Core {
    class Config;
    class Shape;
}

namespace Kronstadt::Visual {

class Widget : public QQuickPaintedItem {
    Q_OBJECT

    Q_PROPERTY(bool visibleShip MEMBER _visibleShip)
    Q_PROPERTY(bool visibleSize MEMBER _visibleSize)
    Q_PROPERTY(bool visibleSpectators MEMBER _visibleSpectators)
    Q_PROPERTY(bool visibleWaterLine MEMBER _visibleWaterLine)
    Q_PROPERTY(WidgetScale visibleScale WRITE setScale)
    Q_PROPERTY(WidgetColor mainColor WRITE setColor)

public:

    enum class WidgetScale {
         Half = 0
        ,Normal = 1
        ,Double = 2
        ,Forth = 3
        ,Eighth = 4
    };
    Q_ENUMS(WidgetScale)

    enum class WidgetColor {
         White = 0
        ,Black = 1
    };
    Q_ENUMS(WidgetColor)

public:

    explicit Widget(QQuickPaintedItem* parent = nullptr) noexcept;

    static void declareType() noexcept;

    void paint(QPainter*) override;
    void mousePressEvent(QMouseEvent*) override;
    void mouseReleaseEvent(QMouseEvent*) override;
    void mouseMoveEvent(QMouseEvent*) override;

    QPainterPath path{};
    QLineF waterLine{};
    QLineF frontVisualLine{};
    QLineF behindVisualLine{};
    QLineF heightSize{};
    QLineF widthSize{};
    QLineF frontSize{};
    QLineF behindSize{};
    QRectF pictureRect{};


    void setScale(WidgetScale);
    void setColor(WidgetColor);

public slots:
private:
    bool _visibleShip{true};
    bool _visibleSize{true};
    bool _visibleSpectators{true};
    bool _visibleWaterLine{true};
    WidgetScale _visibleScale{WidgetScale::Normal};
    QPointF _translationPoint{0, 0};
    QPointF _translationPointLast{0, 0};
    QPointF _mousePressPoint{0, 0};
    QTransform _moveTransform{};
    QColor _mainColor{Qt::white};
};

}
