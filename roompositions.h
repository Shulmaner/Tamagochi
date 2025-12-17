#ifndef ROOMPOSITIONS_H
#define ROOMPOSITIONS_H

#include <QRectF>
#include <QPointF>

// Все координаты в одном месте
namespace RoomPos {
// Размеры окна
const int WINDOW_WIDTH = 1200;
const int WINDOW_HEIGHT = 720;
const int WALL_HEIGHT = 208;
const int scaler_factor = 4;

const QPointF LAMP_POS = QPointF(96*scaler_factor, 28*scaler_factor);
const QPointF FOOD_BOWL_POS = QPointF(6*scaler_factor, 59*scaler_factor);
const QPointF CAT_BED_POS = QPointF(18*scaler_factor, 149*scaler_factor);
const QPointF TABLE_POS = QPointF(157*scaler_factor, 100*scaler_factor);
const QPointF CHAIR_POS = QPointF(139*scaler_factor, 103*scaler_factor);
const QPointF SHELF_POS = QPointF(58*scaler_factor, 20*scaler_factor);
const QPointF CARPET_POS = QPointF(175*scaler_factor, 54*scaler_factor);
const QPointF DOOR_POS = QPointF(181*scaler_factor, 15.5*scaler_factor);
const QPointF HANGER_POS = QPointF(152*scaler_factor, 25*scaler_factor);

// Размеры объектов
const QSize LAMP_SIZE = QSize(16*scaler_factor, 36*scaler_factor);
const QSize FOOD_BOWL_SIZE = QSize(12*scaler_factor, 12*scaler_factor);
const QSize CAT_BED_SIZE = QSize(16*scaler_factor, 15*scaler_factor);
const QSize TABLE_SIZE = QSize(81*scaler_factor, 46*scaler_factor);
const QSize CHAIR_SIZE = QSize(16*scaler_factor, 32*scaler_factor);
const QSize SHELF_SIZE = QSize(33*scaler_factor, 48*scaler_factor);
const QSize CARPET_SIZE = QSize(40*scaler_factor, 29*scaler_factor);
const QSize DOOR_SIZE = QSize(27*scaler_factor, 36*scaler_factor);
const QSize HANGER_SIZE = QSize(17*scaler_factor, 44*scaler_factor);

const QSize HAPPINESS_BAR_SIZE = QSize(15*scaler_factor, 12*scaler_factor);
const QSize HUNGER_BAR_SIZE = QSize(12*scaler_factor, 50*scaler_factor);
const QSize SLEEP_BAR_SIZE = QSize(257*scaler_factor, 36*scaler_factor);
const QSize HP_BAR_SIZE = QSize(249*scaler_factor, 21*scaler_factor);

// Запрещенные зоны (черные области)
const QRectF FORBIDDEN_ZONE1 = QRectF(139*scaler_factor, 100*scaler_factor, 117*scaler_factor, 46*scaler_factor);
const QRectF FORBIDDEN_ZONE2 = QRectF(0, 0, 169*scaler_factor, 73*scaler_factor);
const QRectF FORBIDDEN_ZONE3 = QRectF(169*scaler_factor, 0, 131*scaler_factor, 53*scaler_factor);

// UI позиции
const QPointF HAPPINESS_BAR_POS = QPointF(257*scaler_factor, 64*scaler_factor);
const QPointF HUNGER_BAR_POS = QPointF(257*scaler_factor, 50*scaler_factor);
const QPointF SLEEP_BAR_POS = QPointF(257*scaler_factor, 36*scaler_factor);
const QPointF HP_BAR_POS = QPointF(249*scaler_factor, 21*scaler_factor);

}

#endif // ROOMPOSITIONS_H
