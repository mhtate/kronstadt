#include "calculating.h"
#include <QLineF>
#include <QVector>
#include <QDebug>
#include <QRectF>
#include <exception>


using namespace Kronstadt::Core;

namespace {

namespace GrahamScan {

//http://e-maxx.ru/algo/convex_hull_graham

bool cmp (const QPointF& a, const QPointF& b) {
    return (a.x() < b.x()) ||
           (qFuzzyCompare(a.x(), b.x()) && (a.y() < b.y()));
}

bool cw (const QPointF& a, const QPointF& b, const QPointF& c) {
    return a.x() * (b.y() - c.y()) +
            b.x() * (c.y() - a.y()) +
            c.x() * (a.y() - b.y()) < 0;
}

bool ccw (const QPointF& a, const QPointF& b, const QPointF& c) {
    return a.x() *
            (b.y() - c.y()) +
            b.x() * (c.y() - a.y()) +
            c.x() * (a.y() - b.y()) > 0;
}

void convex_hull(std::vector<QPointF>& a) {
    if (a.size() == 1)  return;
    std::sort(a.begin(), a.end(), &cmp);
    QPointF p1 = a[0],  p2 = a.back();
    std::vector<QPointF> up, down;
    up.push_back(p1);
    down.push_back(p1);
    for (size_t i = 1; i < a.size(); ++i) {
        if (i == a.size() - 1 || cw(p1, a[i], p2)) {
            while (up.size() >= 2 && !cw (up[up.size() - 2]
                                         ,up[up.size() - 1]
                                         ,a[i]))
                up.pop_back();
            up.push_back(a[i]);
        }
        if (i == a.size() - 1 || ccw(p1, a[i], p2)) {
            while (down.size() >= 2 && !ccw(down[down.size() - 2]
                                           ,down[down.size() - 1]
                                           ,a[i]))
                down.pop_back();
            down.push_back(a[i]);
        }
    }
    a.clear();
    for (size_t i=0; i<up.size(); ++i)
        a.push_back(up[i]);
    for (size_t i = down.size() - 2; i > 0; --i)
        a.push_back (down[i]);
}

}

std::vector<QPointF> _removePointsMoreY(const std::vector<QPointF>& vector
                                      ,double y) noexcept
{
    std::vector<QPointF> clearVector{};
    clearVector.reserve(vector.size());

    for(const auto& point : vector) {
        if(point.y() <= y) {
            clearVector.push_back(point);
        }
    }

    return clearVector;
}

std::pair<std::vector<QPointF>::iterator, std::vector<QPointF>>
    _closedForm(const QPointF& eye
               ,double edge
               ,const std::vector<QPointF>& vector)
{
    auto vectorCleared{_removePointsMoreY(vector, edge)};
    vectorCleared.push_back(eye);

    GrahamScan::convex_hull(vectorCleared);

//    assert(vectorCleared.size() >= 2);
    if(vectorCleared.size() < 2) {
        throw Calculating::GrahamScanException{};
    }

    auto eyeIterator = std::find_if(
                 vectorCleared.begin()
                ,vectorCleared.end()
                ,[&](const QPointF& a) -> bool
                 {
                     return (qFuzzyCompare(a.x(), eye.x()))
                         && (qFuzzyCompare(a.y(), eye.y()));
                 }
    );
    return {std::move(eyeIterator), std::move(vectorCleared)};
}


const double conditionalWaterLineLeftX{-1.0};
const double conditionalWaterLineRightX{1.0};

QLineF frontVisionSection(const Shape& shape
                         ,const Config& config)
{
    if(!config.frontEye
    || !config.frontEdge
    || !config.dim)
    {
        return {};
    }

    auto pair{
        _closedForm(config.frontEye.value()
       ,config.frontEdge.value()
       ,shape.vector())};

    if(pair.first != pair.second.cend()) {
        return {*pair.first, *(pair.first + 1)};
    }
    return {*pair.first, *(pair.second.cbegin())};
}

QLineF behindVisionSection(const Shape& shape
                          ,const Config& config)
{
    if(!config.behindEye
    || !config.behindEdge
    || !config.dim)
    {
        return {};
    }

    auto pair{
         _closedForm(config.behindEye.value()
        ,config.behindEdge.value()
        ,shape.vector())};

    if(pair.first != pair.second.cbegin()) {
        return {*pair.first, *(pair.first - 1)};
    }
    return {*pair.first, *(pair.second.cend())};
}

}

QLineF Calculating::frontVisionLine(const Shape& shape
                                   ,const Config& config)
{
    QLineF waterLine{conditionalWaterLineLeftX
                    ,config.dim.value()
                    ,conditionalWaterLineRightX
                    ,config.dim.value()};
    auto visualLine{frontVisionSection(shape, config)};
    if(visualLine.isNull()) {
        return {};
    }
    QPointF crossPoint{};
    visualLine.intersect(waterLine, &crossPoint);
    if(crossPoint.isNull()) {
        return {};
    }
    return {visualLine.p1(), crossPoint};
}

QLineF Calculating::behindVisionLine(const Shape& shape
                                    ,const Config& config)
{
    QLineF waterLine{conditionalWaterLineLeftX
                    ,config.dim.value()
                    ,conditionalWaterLineRightX
                    ,config.dim.value()};
    auto visualLine{behindVisionSection(shape, config)};
    if(visualLine.isNull()) {
        return {};
    }
    QPointF crossPoint{};
    visualLine.intersect(waterLine, &crossPoint);
    if(crossPoint.isNull()) {
        return {};
    }
    return {visualLine.p1(), crossPoint};
}

QLineF Calculating::waterLine(const Shape& shape
                             ,const Config& config) {
    auto rect{pictureRect(shape, config)};
    if(!config.dim) {
        return {};
    }
    return {QPointF{rect.left(), config.dim.value()}
           ,QPointF{rect.right(), config.dim.value()}};
}

QLineF Calculating::widthSize(const Shape& shape, double y) {
    return {shape.left().x(), y, shape.right().x(), y};
}

QLineF Calculating::heightSize(const Shape& shape, double x) {
    return {x, shape.bottom().y(), x, shape.top().y()};
}

QLineF Calculating::frontSize(const Shape& shape
                             ,const Config& config
                             ,double y)
{
    QLineF waterLine{conditionalWaterLineLeftX
                    ,config.dim.value()
                    ,conditionalWaterLineRightX
                    ,config.dim.value()};
    auto visualLine{frontVisionSection(shape, config)};
    if(visualLine.isNull()) {
        return {};
    }
    QPointF crossPoint{};
    visualLine.intersect(waterLine, &crossPoint);
    if(crossPoint.isNull()) {
        return {};
    }
    return QLineF{{crossPoint.x(), y},
                  {visualLine.p2().x(), y}};
}

QLineF Calculating::behindSize(const Shape& shape
                              ,const Config& config
                              ,double y)
{
    QLineF waterLine{conditionalWaterLineLeftX
                    ,config.dim.value()
                    ,conditionalWaterLineRightX
                    ,config.dim.value()};
    auto visualLine{behindVisionSection(shape, config)};
    if(visualLine.isNull()) {
        return {};
    }
    QPointF crossPoint{};
    visualLine.intersect(waterLine, &crossPoint);
    if(crossPoint.isNull()) {
        return {};
    }
    return QLineF{{crossPoint.x(), y},
                  {visualLine.p2().x(), y}};
}

QRectF Calculating::pictureRect(const Shape& shape
                               ,const Config& config)
{
    QLineF diagonal{{shape.left().x(), shape.bottom().y()}
                   ,{shape.right().x(), shape.top().y()}};

    if(!config.dim) {
        return {diagonal.p1(), diagonal.p2()};
    }

    QLineF waterLine{conditionalWaterLineLeftX
                    ,config.dim.value()
                    ,conditionalWaterLineRightX
                    ,config.dim.value()};

    if(config.behindEye &&
       config.behindEdge)
    {
        auto visualLine{behindVisionSection(shape, config)};
        if(visualLine.isNull()) {
            return {};
        }
        QPointF crossPoint{};
        visualLine.intersect(waterLine, &crossPoint);
        if(!crossPoint.isNull()) {
            if(crossPoint.x() < diagonal.p1().x()) {
                diagonal.p1().setX(crossPoint.x());
            }
            if(crossPoint.y() < diagonal.p1().y()) {
                diagonal.p1().setY(crossPoint.y());
            }
        }
    }

    if(config.frontEye &&
       config.frontEdge)
    {
        auto visualLine{frontVisionSection(shape, config)};
        if(visualLine.isNull()) {
            return {diagonal.p1(), diagonal.p2()};
        }
        QPointF crossPoint{};
        visualLine.intersect(waterLine, &crossPoint);
        if(!crossPoint.isNull()) {
            if(crossPoint.x() > diagonal.p2().x()) {
                diagonal.p2().setX(crossPoint.x());
            }
            if(crossPoint.y() > diagonal.p2().y()) {
                diagonal.p2().setY(crossPoint.y());
            }
        }
    }
    return {diagonal.p1(), diagonal.p2()};
}

