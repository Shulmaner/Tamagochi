#ifndef CAT_H
#define CAT_H

#include "pet.h"
#include <QRandomGenerator>

class Cat : public Pet {
private:
    int directionX;
    int directionY;
    int moveSpeed;
    bool isMoving;
    QRandomGenerator* random;

public:
    Cat(int startX = 0, int startY = 0);
    ~Cat();

    // Переопределяем виртуальные методы
    QString type() const override;
    void move() override;

    // Методы для анимации
    int getFrameWidth() const override;
    int getFrameHeight() const override;
    int getFrameCountForState(PetState state) const override;
    int getAnimationRowForState(PetState state) const override;

    // Дополнительные методы
    void changeDirection();
    void updateStateBasedOnMovement();


private:
    void decideNextAction();
};

#endif // CAT_H
