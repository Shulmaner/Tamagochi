#include "cat.h"
#include <QRandomGenerator>
#include <QDebug>
#include <QTimer>

Cat::Cat(int startX, int startY)
    : Pet(startX, startY)
    , directionX(0)
    , directionY(0)
    , moveSpeed(4)  // Увеличили для 60 FPS (было 8 для 20 FPS)
    , isMoving(false)
    , random(QRandomGenerator::global())
{
    currentState = PetState::IDLE;
    animationSpeed = 6; // Быстрее анимация для 60 FPS
    decideNextAction();
}

Cat::~Cat() {
    // random не удаляем - это глобальный объект
}

QString Cat::type() const {
    return "Cat";
}

int Cat::getFrameCountForState(PetState state) const {
    switch (state) {
    case PetState::WALK_DOWN:
    case PetState::WALK_RIGHT:
    case PetState::WALK_UP:
    case PetState::WALK_LEFT:
        return 4;
    case PetState::LICK_PAW:
        return 2;
    case PetState::SLEEP:
        return 2;
    case PetState::JUMP:
        return 2;
    case PetState::SIT:
    case PetState::LIE_DOWN:
    case PetState::IDLE:
    default:
        return 1;
    }
}

int Cat::getAnimationRowForState(PetState state) const {
    switch (state) {
    case PetState::WALK_DOWN:  return 0;
    case PetState::WALK_RIGHT: return 1;
    case PetState::WALK_UP:    return 2;
    case PetState::WALK_LEFT:  return 3;
    case PetState::SIT:        return 4;
    case PetState::LICK_PAW:   return 5;
    case PetState::LIE_DOWN:   return 6;
    case PetState::SLEEP:      return 7;
    case PetState::JUMP:       return 7;
    case PetState::IDLE:
    default:
        return 0;
    }
}

int Cat::getFrameWidth() const {
    return 32*4;
}

int Cat::getFrameHeight() const {
    return 32*4;
}

void Cat::move() {
    updateAnimation();

    if (isMoving) {
        x += directionX * moveSpeed;
        y += directionY * moveSpeed;
        updateStateBasedOnMovement();
    }

    // Меньше шанс сменить действие (чтобы не дергался)
    if (random->bounded(300) < 2) { // Было 200
        decideNextAction();
    }
}

void Cat::changeDirection() {
    // Случайно меняем направление, но избегаем диагоналей
    // 0-вверх, 1-вниз, 2-влево, 3-вправо
    int direction = random->bounded(5); // 0-4

    switch (direction) {
    case 0: // Вверх
        directionX = 0;
        directionY = -1;
        break;
    case 1: // Вниз
        directionX = 0;
        directionY = 1;
        break;
    case 2: // Влево
        directionX = -1;
        directionY = 0;
        break;
    case 3: // Вправо
        directionX = 1;
        directionY = 0;
        break;
    case 4: // Остановиться
        directionX = 0;
        directionY = 0;
        break;
    }

    isMoving = !(directionX == 0 && directionY == 0);
    updateStateBasedOnMovement();
}

void Cat::updateStateBasedOnMovement() {
    if (!isMoving) {
        if (currentState != PetState::IDLE &&
            currentState != PetState::SIT &&
            currentState != PetState::SLEEP) {
            setState(PetState::IDLE);
        }
    } else {
        // Определяем ПРЕОБЛАДАЮЩЕЕ направление
        if (abs(directionY) > abs(directionX)) {
            // Вертикальное движение сильнее
            if (directionY > 0) {
                setState(PetState::WALK_DOWN);
            } else {
                setState(PetState::WALK_UP);
            }
        } else if (abs(directionX) > abs(directionY)) {
            // Горизонтальное движение сильнее
            if (directionX > 0) {
                setState(PetState::WALK_RIGHT);
            } else {
                setState(PetState::WALK_LEFT);
            }
        } else {
            // Если направления равны, выбираем приоритетное
            if (directionY != 0) {
                if (directionY > 0) setState(PetState::WALK_DOWN);
                else setState(PetState::WALK_UP);
            } else if (directionX != 0) {
                if (directionX > 0) setState(PetState::WALK_RIGHT);
                else setState(PetState::WALK_LEFT);
            }
        }
    }
}

void Cat::decideNextAction() {
    int action = random->bounded(100);

    if (action < 40) {
        changeDirection();
        isMoving = true;
        animationSpeed = 8;
    }
    else if (action < 60) {
        setState(PetState::SIT);
        isMoving = false;
        directionX = directionY = 0;
        animationSpeed = 20;
    }
    else if (action < 70) {
        setState(PetState::LIE_DOWN);
        isMoving = false;
        animationSpeed = 30;
    }
    else if (action < 80) {
        setState(PetState::LICK_PAW);
        isMoving = false;
        animationSpeed = 15;
    }
    else if (action < 90) {
        setState(PetState::SLEEP);
        isMoving = false;
        animationSpeed = 25;
    }
    else {
        setState(PetState::JUMP);
        isMoving = false;
        animationSpeed = 5;

        QTimer::singleShot(1000, [this]() {
            setState(PetState::IDLE);
        });
    }
}
