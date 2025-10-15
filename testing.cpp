#define CATCH_CONFIG_MAIN
//https://github.com/catchorg/Catch2/blob/master/single_include/catch2/catch.hpp
#include "catch2/catch.hpp"
#include "reading.h"
#include "calculating.h"
#include <QPointF>
#include <QLineF>

using namespace Kronstadt::Core;
using namespace Kronstadt::Core::Calculating;

SCENARIO("получаем Config и Shape объекты")
{
    GIVEN("Shape содержит обычные валидные данные"
          "и пустой Config")
    {
        std::vector<QPointF> shapeVector{};
        shapeVector.push_back({0, 0});
        shapeVector.push_back({10, 0});
        shapeVector.push_back({10, 10});
        shapeVector.push_back({5, 15});
        shapeVector.push_back({0, 10});
        shapeVector.push_back({0, 0});
        //получится пятиугольник
        Shape shape{shapeVector};
        Config config{};

        /*
         * QLineF frontVisionLine(const Shape&, const Config&);
         * QLineF behindVisionLine(const Shape&, const Config&);
         * QLineF widthSize(const Shape&, double y);
         * QLineF heightSize(const Shape&, double x);
         * QRectF pictureRect(const Shape& shape
         *                    ,const Config& config = {});
         * QLineF frontSize(const Shape&, const Config&, double y);
         * QLineF behindSize(const Shape&, const Config&, double y);
         * QLineF waterLine(const Shape& shape
         *                  ,const Config& config);
         */
        WHEN("Config валидный") {
            config.dim = std::make_optional<>(7.5);
            config.frontEye = std::make_optional<QPointF>({5, 12.5});
            config.behindEye = std::make_optional<QPointF>({5, 12.5});
            config.frontEdge = std::make_optional<>(13);
            config.behindEdge = std::make_optional<>(13);
            //при таких данных получится симметричный рисунок
            //относительно ОУ
            THEN("Все точки и линии должны быть найдены") {
                QLineF frontVisionLineRequired{{5, 12.5}, {15, 7.5}};
                REQUIRE(frontVisionLine(shape, config).x1() ==
                        frontVisionLineRequired.x1());
                REQUIRE(frontVisionLine(shape, config).x2() ==
                        frontVisionLineRequired.x2());
                REQUIRE(frontVisionLine(shape, config).y1() ==
                        frontVisionLineRequired.y1());
                REQUIRE(frontVisionLine(shape, config).y2() ==
                        frontVisionLineRequired.y2());

                QLineF behindVisionLineRequired{{5, 12.5}, {-5.0, 7.5}};
                REQUIRE(behindVisionLine(shape, config).x1() ==
                        behindVisionLineRequired.x1());
                REQUIRE(behindVisionLine(shape, config).x2() ==
                        behindVisionLineRequired.x2());
                REQUIRE(behindVisionLine(shape, config).y1() ==
                        behindVisionLineRequired.y1());
                REQUIRE(behindVisionLine(shape, config).y2() ==
                        behindVisionLineRequired.y2());

                QLineF heightSizeRequired{{0, 0}, {0, 15}};
                REQUIRE(heightSize(shape, 0).y1() ==
                        heightSizeRequired.y1());
                REQUIRE(heightSize(shape, 0).y2() ==
                        heightSizeRequired.y2());

                QLineF widthSizeRequired{{0, 0}, {10, 0}};
                REQUIRE(widthSize(shape, 0).x1() ==
                        widthSizeRequired.x1());
                REQUIRE(widthSize(shape, 0).x2() ==
                        widthSizeRequired.x2());
            }
        }
        WHEN("Невалидный config.dim, значение > shape.top()") {
            config.dim = std::make_optional<>(20);

            THEN("Линии должны быть нулевые") {
                REQUIRE(frontVisionLine(shape, config).isNull());
                REQUIRE(behindVisionLine(shape, config).isNull());
                REQUIRE(frontSize(shape, config, 0).isNull());
                REQUIRE(behindSize(shape, config, 0).isNull());
            }
        }
        WHEN("Невалидный config.dim, значение < shape.top()") {
            config.dim = std::make_optional<>(14);

            THEN("Линии должны быть нулевые") {
                REQUIRE(frontVisionLine(shape, config).isNull());
                REQUIRE(behindVisionLine(shape, config).isNull());
                REQUIRE(frontSize(shape, config, 0).isNull());
                REQUIRE(behindSize(shape, config, 0).isNull());
            }
        }
        WHEN("Shape - семиугольник, "
             "валидный config.dim,"
             "но линии обзора паралельны ОХ")
        {
            shapeVector.clear();
            shapeVector.push_back({0, 0});
            shapeVector.push_back({10, 0});
            shapeVector.push_back({8, 20});
            shapeVector.push_back({5, 15});
            shapeVector.push_back({2, 20});
            shapeVector.push_back({0, 10});
            shapeVector.push_back({0, 0});

            config.dim = std::make_optional<>(16);
            config.behindEdge = std::make_optional<>(17);
            config.frontEdge = std::make_optional<>(17);

            THEN("Линии должны быть нулевые") {
                REQUIRE(frontVisionLine(shape, config).isNull());
                REQUIRE(behindVisionLine(shape, config).isNull());
                REQUIRE(frontSize(shape, config, 0).isNull());
                REQUIRE(behindSize(shape, config, 0).isNull());
            }
        }
        WHEN("валидный config.dim,"
             "валидные линии обзора но проходящие, через точку {5, 15}"
             "то есть неправильный обзор")
        {
            config.dim = std::make_optional<>(16);

            THEN("Линии должны быть нулевые") {
                REQUIRE(frontVisionLine(shape, config).isNull());
                REQUIRE(behindVisionLine(shape, config).isNull());
                REQUIRE(frontSize(shape, config, 0).isNull());
                REQUIRE(behindSize(shape, config, 0).isNull());
            }
        }



    }
}

