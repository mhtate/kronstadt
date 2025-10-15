#pragma once

#include <QException>
#include "reading.h"

class QLineF;

namespace Kronstadt::Core::Calculating {

class CalculatingException: public QException{};
class GrahamScanException: public CalculatingException{};

QLineF frontVisionLine(const Shape&, const Config&);
QLineF behindVisionLine(const Shape&, const Config&);
QLineF widthSize(const Shape&, double y);
QLineF heightSize(const Shape&, double x);
QRectF pictureRect(const Shape& shape
                   ,const Config& config = {});
QLineF frontSize(const Shape&, const Config&, double y);
QLineF behindSize(const Shape&, const Config&, double y);
QLineF waterLine(const Shape& shape
                 ,const Config& config);

}
