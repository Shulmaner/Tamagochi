#include "textures.h"
#include <QDebug>

// Просто загружаем все текстуры одним методом
void GameTextures::loadAllTextures()
{
    qDebug() << "Загружаем текстуры...";

    // Фон
    wallBackground.load(":/textures/room_background_wall.png");
    floorBackground.load(":/textures/room_background.png");
    bars_background.load(":/textures/bars_background.png");


    // Мебель
    lampOff.load(":/textures/lamp_off.png");
    lampOn.load(":/textures/lamp_on.png");
    foodBowl.load(":/textures/food_bowl.png");
    catBed.load(":/textures/cat_bed.png");
    table.load(":/textures/table.png");
    chair.load(":/textures/chair_right_face.png");
    shelf.load(":/textures/shelf.png");
    door.load(":/textures/door.png");
    hanger.load(":/textures/hanger.png");
    carpet.load(":/textures/carpet.png");


    // UI
    hungerBar.load(":/ui/progress_bar.png");
    //happinessBar.load(":/ui/progress_bar.png");
    //sleepBar.load(":/ui/progress.png");
    hpBar.load(":/ui/health_icon.png");
    food_icon.load(":/textures/food_icon.png");
    sleep_icon.load(":/textures/sleep_icon.png");
    gamepad_icon.load(":/textures/gamepad_icon.png");



    qDebug() << "Текстуры загружены";
}

// Просто масштабируем
QPixmap GameTextures::scaleTexture(const QPixmap& original, int scale,
                                   Qt::TransformationMode mode)
{
    return original.scaled(
        original.width() * scale,
        original.height() * scale,
        Qt::IgnoreAspectRatio,
        mode
        );
}

QPixmap GameTextures::scaleToSize(const QPixmap& original, int width, int height,
                                  Qt::TransformationMode mode)
{
    return original.scaled(width, height, Qt::IgnoreAspectRatio, mode);
}
