#include "widget.h"
#include "calculating.h"

#include <QFile>
#include <QPen>
#include <QBrush>
#include <QPainter>

using namespace Kronstadt::Visual;

namespace {

QPointF centerPoint(const QLineF& line) {
    return {(line.p1().x() + line.p2().x()) / 2
           ,(line.p1().y() + line.p2().y()) / 2};
}

QString sizeToString(const QLineF& line) {
    return QString::number(qRound(line.length())).append("m");
}

void modifyPainterToWaterLine(QPainter* painter) noexcept {
    auto pen{painter->pen()};
    pen.setStyle(Qt::DashLine);
    pen.setColor(Qt::GlobalColor::blue);
    painter->setPen(pen);
}

void modifyPainterToSpectatorLine(QPainter* painter) noexcept {
    auto pen{painter->pen()};
    pen.setStyle(Qt::DashDotDotLine);
    pen.setColor(Qt::GlobalColor::green);
    painter->setPen(pen);
}

void modifyPainterToShipSizeLine(QPainter* painter) noexcept {
    auto pen{painter->pen()};
    pen.setStyle(Qt::DashDotDotLine);
    pen.setColor(Qt::GlobalColor::red);
    painter->setPen(pen);
}

void modifyPainterToCrossPoints(QPainter* painter) noexcept {
    auto pen{painter->pen()};
    pen.setStyle(Qt::SolidLine);
    pen.setColor(Qt::GlobalColor::yellow);
    painter->setPen(pen);
}

double scaleFromWidgetScale(Widget::WidgetScale widgetScale) {
    if(Widget::WidgetScale::Half == widgetScale) {
        return 0.5;
    }
    if(Widget::WidgetScale::Double == widgetScale) {
        return 2.0;
    }
    if(Widget::WidgetScale::Forth == widgetScale) {
        return 4.0;
    }
    if(Widget::WidgetScale::Eighth == widgetScale) {
        return 8.0;
    }
    return 1.0;
}

}

Widget::Widget(QQuickPaintedItem *parent) noexcept
    :QQuickPaintedItem{parent}
{
    setAntialiasing(true);
    setAcceptedMouseButtons(Qt::AllButtons);
}

void Widget::declareType() noexcept {
    qmlRegisterUncreatableMetaObject(
      Kronstadt::Visual::Widget::staticMetaObject
     ,"kronstadt", 1, 0
     ,"WidgetScale"
     ,"Error: only enums"
    );
    qmlRegisterUncreatableMetaObject(
      Kronstadt::Visual::Widget::staticMetaObject
     ,"kronstadt", 1, 0
     ,"WidgetColor"
     ,"Error: only enums"
    );
    qmlRegisterType<Widget>("kronstadt", 1, 0, "Widget");
}

void Widget::paint(QPainter *painter) {
    if(!pictureRect.isValid()) {
        return;
    }
    painter->save();
    auto rect{pictureRect.toRect()};

    //!!!Магия!!!
    //! так и не понял как отразить систему координат относительно ОУ
    //! придумал задавать окно с отрицательной высотой, не могу этого в
    //! computing так как не отрабатывал pictureRect.isValid(), так что если
    //! будут проблемы с отображением сразу сюда!
    static const int WidthMod(2);
    double WindowSide = rect.width();
    double WindowSideHalf = WindowSide / 2;
    double SideRatio = width() / height();
    double XTranslation = _translationPoint.x() / WindowSide;
    double YTranslation = _translationPoint.y() / WindowSide * SideRatio;

    painter->setWindow(static_cast<int>(-WindowSideHalf + (XTranslation))
                      ,static_cast<int>(WindowSideHalf - (YTranslation))
                      ,static_cast<int>(WindowSide)
                      ,static_cast<int>(-WindowSide));

    QPen pen{painter->pen()};
    pen.setColor(_mainColor);
    pen.setWidthF(WidthMod * rect.width() / width());
    painter->setPen(pen);

    QFont font{painter->font()};
    font.setPointSizeF(WidthMod * rect.width() / width());
    painter->setFont(font);

    painter->scale(scaleFromWidgetScale(_visibleScale)
                  ,scaleFromWidgetScale(_visibleScale));

    if(_visibleShip) {
        painter->drawPath(path);
    }
    if(_visibleSpectators) {
        modifyPainterToSpectatorLine(painter);
        painter->drawLine(frontVisualLine);
        painter->drawLine(behindVisualLine);
    }
    if(_visibleSize) {
        modifyPainterToShipSizeLine(painter);
        painter->drawLine(heightSize);
        painter->drawLine(widthSize);
        painter->drawLine(frontSize);
        painter->drawLine(behindSize);
    }
    if(_visibleWaterLine && !waterLine.isNull()) {
        modifyPainterToWaterLine(painter);
        //так как пришлось покостылить с setWindow, о и нарисовать водную
        //линию через весь экран не получиться painter->drawLine(waterLine)
        painter->drawLine(QLineF{static_cast<double>(-rect.width())
                                ,waterLine.y1()
                                ,static_cast<double>(rect.width())
                                ,waterLine.y1()});
    }

    auto transform = painter->deviceTransform();
    painter->restore();

    if(_visibleSize) {

        //коректировка для отображения размеров
        static const QPointF correctionXSize{0, -2};
        static const QPointF correctionYSize{2, 0};

        if(!heightSize.isNull()) {
            painter->drawText(
                        transform.map(
                            centerPoint(heightSize)) + correctionYSize
                        , sizeToString(heightSize));
        }
        if(!widthSize.isNull()) {
            painter->drawText(
                        transform.map(
                            centerPoint(widthSize)) + correctionXSize
                        , sizeToString(widthSize));
        }
        if(!frontSize.isNull()) {
            painter->drawText(
                        transform.map(
                            centerPoint(frontSize)) + correctionXSize
                        , sizeToString(frontSize));
        }
        if(!behindSize.isNull()) {
            painter->drawText(
                        transform.map(
                            centerPoint(behindSize)) + correctionXSize
                        , sizeToString(behindSize));
        }
    }
}

void Widget::mouseMoveEvent(QMouseEvent *event) {
    _translationPoint = _translationPointLast +
            _mousePressPoint - event->localPos();
    update();
}

void Widget::mousePressEvent(QMouseEvent *event) {
    _mousePressPoint = event->localPos();
}

void Widget::mouseReleaseEvent(QMouseEvent*) {
    _translationPointLast = _translationPoint;
}

void Widget::setScale(Widget::WidgetScale widgetScale) {
    _visibleScale = widgetScale;
    update();
}

void Widget::setColor(WidgetColor color) {
    if(WidgetColor::White == color) {
        _mainColor = Qt::white;
    }
    if(WidgetColor::Black == color) {
        _mainColor = Qt::black;
    }
    update();
}
