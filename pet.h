#pragma once
#include <QString>
#include <QPoint>
#include <QVector>

// Перечисление состояний питомца
enum class PetState {
    IDLE,       // Ожидание
    WALK_DOWN,  // Идет вниз
    WALK_RIGHT, // Идет вправо
    WALK_UP,    // Идет вверх
    WALK_LEFT,  // Идет влево
    SIT,        // Сидит
    LICK_PAW,   // Лижет лапу
    LIE_DOWN,   // Лежит
    SLEEP,      // Спит
    JUMP        // Прыгает
};

class Pet {
protected:
    int x;  // Координата X
    int y;  // Координата Y
    PetState currentState;
    int currentFrame;
    int animationSpeed; // Скорость анимации (чем меньше, тем быстрее)
    int frameCounter;

public:
    Pet(int startX = 0, int startY = 0) :
        x(startX), y(startY),
        currentState(PetState::IDLE),
        currentFrame(0),
        animationSpeed(10),
        frameCounter(0) {}

    virtual ~Pet() = default;

    virtual QString type() const = 0;

    // Геттеры и сеттеры
    int getX() const { return x; }
    int getY() const { return y; }
    PetState getState() const { return currentState; }
    int getCurrentFrame() const { return currentFrame; }

    void setPosition(int newX, int newY) { x = newX; y = newY; }
    void setState(PetState newState) {
        if (currentState != newState) {
            currentState = newState;
            currentFrame = 0; // Сбрасываем кадр при смене состояния
            frameCounter = 0;
        }
    }

    // Абстрактный метод движения
    virtual void move() = 0;

    // Метод для обновления анимации
    virtual void updateAnimation() {
        frameCounter++;
        if (frameCounter >= animationSpeed) {
            currentFrame = (currentFrame + 1) % getFrameCountForState(currentState);
            frameCounter = 0;
        }
    }

    // Виртуальные методы для получения информации о спрайте
    virtual int getFrameWidth() const = 0;
    virtual int getFrameHeight() const = 0;
    virtual int getFrameCountForState(PetState state) const = 0;
    virtual int getAnimationRowForState(PetState state) const = 0;
};
