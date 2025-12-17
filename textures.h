#ifndef TEXTURES_H
#define TEXTURES_H

#include <QPixmap>

// Все текстуры в одном месте
struct GameTextures {
    // Фон
    QPixmap wallBackground;
    QPixmap floorBackground;
    QPixmap bars_background;


    // Мебель
    QPixmap lampOff;
    QPixmap lampOn;
    QPixmap foodBowl;
    QPixmap catBed;
    QPixmap table;
    QPixmap chair;
    QPixmap shelf;
    QPixmap carpet;
    QPixmap door;
    QPixmap hanger;

    // UI элементы
    QPixmap hungerBar;
    QPixmap happinessBar;
    QPixmap sleepBar;
    QPixmap hpBar;
    QPixmap sleep_icon;
    QPixmap food_icon;
    QPixmap gamepad_icon;

    // Другие текстуры...

    // Метод загрузки ВСЕХ текстур
    void loadAllTextures();

    // Метод масштабирования одной текстуры
    static QPixmap scaleTexture(const QPixmap& original, int scale,
                                Qt::TransformationMode mode = Qt::FastTransformation);

    // Метод масштабирования до размера
    static QPixmap scaleToSize(const QPixmap& original, int width, int height,
                               Qt::TransformationMode mode = Qt::SmoothTransformation);
};

#endif // TEXTURES_H
