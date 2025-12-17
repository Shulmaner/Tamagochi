#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "cat.h"  // Должен быть после mainwindow.h
#include "textures.h"
#include "roompositions.h"
#include <QGraphicsPixmapItem>
#include <QTimer>
#include <QPainter>
#include <QDebug>

const int CAT_SCALE_FACTOR = 4;
const int CAT_FRAME_WIDTH = 32 * CAT_SCALE_FACTOR;   // 128
const int CAT_FRAME_HEIGHT = 32 * CAT_SCALE_FACTOR;

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , cat(nullptr)
    , catItem(nullptr)
    , gameTimer(nullptr)
{
    ui->setupUi(this);

    textures.loadAllTextures();
    loadAndScaleCatSprite();
    // 2. Устанавливаем размер окна
    this->setFixedSize(RoomPos::WINDOW_WIDTH, RoomPos::WINDOW_HEIGHT);

    // 3. Создаем сцену
    gameScene = new QGraphicsScene(this);
    gameScene->setSceneRect(0, 0, RoomPos::WINDOW_WIDTH, RoomPos::WINDOW_HEIGHT);

    // 4. Настраиваем View
    ui->graphicsView->setScene(gameScene);
    ui->graphicsView->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->graphicsView->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->graphicsView->setFixedSize(RoomPos::WINDOW_WIDTH, RoomPos::WINDOW_HEIGHT);

    catSpriteSheet.load(":/textures/cat_spritesheet.png");

    // 3. Загружаем текстуру для тайлов
    QPixmap background(":/textures/room_background.png");

    int scale = 4; // Во сколько раз увеличиваем
    QPixmap scaledBackground = background.scaled(
        background.width() * scale,
        background.height() * scale,
        Qt::IgnoreAspectRatio,
        Qt::FastTransformation  // Без сглаживания для пиксель-арта
        );

    // 5. Создаем кисть с повторяющимся паттерном из масштабированной текстуры
    QBrush tileBrush(scaledBackground);
    tileBrush.setStyle(Qt::TexturePattern);

    // 6. Создаем прямоугольник с тайловым фоном
    QGraphicsRectItem *backgroundRect = gameScene->addRect(
        0, 208,        // позиция X, Y
        1200, 720,       // ширина, высота
        QPen(Qt::NoPen), // без рамки
        tileBrush        // кисть с тайлами из масштабированной текстуры
        );

    backgroundRect->setZValue(0);

    QPixmap background_wall(":/textures/room_background_wall.png");


    int wall_scale = 5; // Во сколько раз увеличиваем
    QPixmap scaledBackground_wall = background_wall.scaled(
        background_wall.width() * wall_scale,
        background_wall.height() * wall_scale,
        Qt::IgnoreAspectRatio,
        Qt::FastTransformation  // Без сглаживания для пиксель-арта
        );

    // 5. Создаем кисть с повторяющимся паттерном из масштабированной текстуры
    QBrush tileBrush_wall(scaledBackground_wall);
    tileBrush_wall.setStyle(Qt::TexturePattern);

    // 6. Создаем прямоугольник с тайловым фоном
    QGraphicsRectItem *backgroundRect_wall = gameScene->addRect(
        0, 0,        // позиция X, Y
        1200, 208,       // ширина, высота
        QPen(Qt::NoPen), // без рамки
        tileBrush_wall        // кисть с тайлами из масштабированной текстуры
        );

    // 7. Устанавливаем слой
    backgroundRect_wall->setZValue(0);

    // 5. РАССТАВЛЯЕМ ТЕКСТУРЫ - ВСЁ В ОДНОМ МЕСТЕ!
    //setupRoomBackground();
    setupFurniture();
    setupUI();
    setupCat();  // Добавил вызов настройки кота

    // 6. Настраиваем таймеры
    setupTimers();
}

void MainWindow::setupRoomBackground()
{
    QPixmap scaledWall = GameTextures::scaleToSize(
        textures.wallBackground,
        RoomPos::WINDOW_WIDTH,
        RoomPos::WALL_HEIGHT,
        Qt::SmoothTransformation
        );

    QGraphicsPixmapItem* wall = gameScene->addPixmap(scaledWall);
    wall->setPos(0, 0);
    wall->setZValue(0);

    // Пол
    QPixmap scaledFloor = GameTextures::scaleToSize(
        textures.floorBackground,
        RoomPos::WINDOW_WIDTH,
        RoomPos::WINDOW_HEIGHT - RoomPos::WALL_HEIGHT,
        Qt::SmoothTransformation
        );

    QGraphicsPixmapItem* floor = gameScene->addPixmap(scaledFloor);
    floor->setPos(0, RoomPos::WALL_HEIGHT);
    floor->setZValue(0);
}

void MainWindow::setupFurniture()
{
    float objectScale = 4; // Масштаб для текстур объектов
    int posScale = 4;    // Масштаб для позиций (scaler_factor)

    // Лампа
    QPixmap scaledLamp = GameTextures::scaleTexture(textures.lampOff, objectScale);
    lampItem = gameScene->addPixmap(scaledLamp);
    lampItem->setPos(RoomPos::LAMP_POS / (posScale / objectScale)); // Корректируем позицию
    lampItem->setZValue(1);
    lampItem->setCursor(Qt::PointingHandCursor);
    lampItem->setData(0, "lamp");
    lampItem->setData(1, false);

    // Миска с едой
    QPixmap scaledFood = GameTextures::scaleTexture(textures.foodBowl, objectScale);
    foodItem = gameScene->addPixmap(scaledFood);
    foodItem->setPos(RoomPos::FOOD_BOWL_POS / (posScale / objectScale));
    foodItem->setZValue(1);
    foodItem->setCursor(Qt::PointingHandCursor);
    foodItem->setData(0, "food");

    // Лежанка
    QPixmap scaledBed = GameTextures::scaleTexture(textures.catBed, objectScale);
    bedItem = gameScene->addPixmap(scaledBed);
    bedItem->setPos(RoomPos::CAT_BED_POS / (posScale / objectScale));
    bedItem->setZValue(1);

    // Стол
    QPixmap scaledTable = GameTextures::scaleTexture(textures.table, objectScale);
    QGraphicsPixmapItem* tableItem = gameScene->addPixmap(scaledTable);
    tableItem->setPos(RoomPos::TABLE_POS / (posScale / objectScale));
    tableItem->setZValue(1);

    // Стул
    QPixmap scaledChair = GameTextures::scaleTexture(textures.chair, objectScale);
    QGraphicsPixmapItem* chairItem = gameScene->addPixmap(scaledChair);
    chairItem->setPos(RoomPos::CHAIR_POS / (posScale / objectScale));
    chairItem->setZValue(1);

    // Полка
    QPixmap scaledShelf = GameTextures::scaleTexture(textures.shelf, objectScale);
    QGraphicsPixmapItem* shelfItem = gameScene->addPixmap(scaledShelf);
    shelfItem->setPos(RoomPos::SHELF_POS / (posScale / objectScale));
    shelfItem->setZValue(1);

    // Ковер
    QPixmap scaledCarpet = GameTextures::scaleTexture(textures.carpet, objectScale);
    QGraphicsPixmapItem* carpetItem = gameScene->addPixmap(scaledCarpet);
    carpetItem->setPos(RoomPos::CARPET_POS / (posScale / objectScale));
    carpetItem->setZValue(0.5);

    // Дверь
    QPixmap scaledDoor = GameTextures::scaleTexture(textures.door, objectScale);
    QGraphicsPixmapItem* doorItem = gameScene->addPixmap(scaledDoor);
    doorItem->setPos(RoomPos::DOOR_POS / (posScale / objectScale));
    doorItem->setZValue(1);

    // // Вешалка
    // QPixmap scaledHanger = GameTextures::scaleTexture(textures.hanger, objectScale);
    // QGraphicsPixmapItem* hangerItem = gameScene->addPixmap(scaledHanger);
    // hangerItem->setPos(RoomPos::HANGER_POS / (posScale / objectScale));
    // hangerItem->setZValue(1);

    // QGraphicsRectItem* zone1 = gameScene->addRect(RoomPos::FORBIDDEN_ZONE1);
    // zone1->setBrush(QBrush(QColor(255, 0, 0, 50)));
    // zone1->setPen(QPen(Qt::red, 2));
    // zone1->setZValue(5);

    // QGraphicsRectItem* zone2 = gameScene->addRect(RoomPos::FORBIDDEN_ZONE2);
    // zone2->setBrush(QBrush(QColor(255, 0, 0, 50)));
    // zone2->setPen(QPen(Qt::red, 2));
    // zone2->setZValue(5);

    // QGraphicsRectItem* zone3 = gameScene->addRect(RoomPos::FORBIDDEN_ZONE3);
    // zone3->setBrush(QBrush(QColor(255, 0, 0, 50)));
    // zone3->setPen(QPen(Qt::red, 2));
    // zone3->setZValue(5);

    // qDebug() << "Запрещенные зоны отображены для отладки";
}

void MainWindow::setupUI()
{
    int objectScale = 4; // Масштаб для UI элементов
    int posScale = 16;    // Масштаб для позиций (scaler_factor)

    // Фон для UI баров (размер 83x77, позиция 223x0 после масштабирования)
    QPixmap scaledBarsBg = GameTextures::scaleTexture(textures.bars_background, objectScale);
    QGraphicsPixmapItem* barsBgItem = gameScene->addPixmap(scaledBarsBg);
    barsBgItem->setPos(243 * posScale / objectScale, 0 * posScale / objectScale);
    barsBgItem->setZValue(10);

    // Прогресс-бары (сначала создаем фон, потом сами бары)

    // Hunger Bar (размер 37x7, позиция 257x50)
    QPixmap scaledHungerBar = GameTextures::scaleTexture(textures.hungerBar, objectScale);
    QGraphicsPixmapItem* hungerBarItem = gameScene->addPixmap(scaledHungerBar);
    hungerBarItem->setPos(257 * posScale / objectScale, 50 * posScale / objectScale);
    hungerBarItem->setZValue(11);

    // Happiness Bar (размер 37x7, позиция 257x64)
    QPixmap scaledHappinessBar = GameTextures::scaleTexture(textures.happinessBar, objectScale);
    QGraphicsPixmapItem* happinessBarItem = gameScene->addPixmap(scaledHappinessBar);
    happinessBarItem->setPos(257 * posScale / objectScale, 64 * posScale / objectScale);
    happinessBarItem->setZValue(11);

    // Sleep Bar (размер 37x7, позиция 257x36)
    QPixmap scaledSleepBar = GameTextures::scaleTexture(textures.sleepBar, objectScale);
    QGraphicsPixmapItem* sleepBarItem = gameScene->addPixmap(scaledSleepBar);
    sleepBarItem->setPos(257 * posScale / objectScale, 36 * posScale / objectScale);
    sleepBarItem->setZValue(11);

    // HP Bar (размер 38x10, позиция 249x21)
    QPixmap scaledHpBar = GameTextures::scaleTexture(textures.hpBar, objectScale);
    QGraphicsPixmapItem* hpBarItem = gameScene->addPixmap(scaledHpBar);
    hpBarItem->setPos(249 * posScale / objectScale, 21 * posScale / objectScale);
    hpBarItem->setZValue(11);

    // Иконки (добавляем после баров)

    // Sleep Icon (размер 13x14, позиция 242x32)
    QPixmap scaledSleepIcon = GameTextures::scaleTexture(textures.sleep_icon, objectScale);
    QGraphicsPixmapItem* sleepIconItem = gameScene->addPixmap(scaledSleepIcon);
    sleepIconItem->setPos(248 * posScale / objectScale, 25 * posScale / objectScale);
    sleepIconItem->setZValue(12);

    // Food Icon (размер 12x13, позиция 242x47)
    QPixmap scaledFoodIcon = GameTextures::scaleTexture(textures.food_icon, objectScale);
    QGraphicsPixmapItem* foodIconItem = gameScene->addPixmap(scaledFoodIcon);
    foodIconItem->setPos(247 * posScale / objectScale, 39 * posScale / objectScale);
    foodIconItem->setZValue(12);

    // Gamepad Icon (размер 15x12, позиция 241x63)
    QPixmap scaledGamepadIcon = GameTextures::scaleTexture(textures.gamepad_icon, objectScale);
    QGraphicsPixmapItem* gamepadIconItem = gameScene->addPixmap(scaledGamepadIcon);
    gamepadIconItem->setPos(247 * posScale / objectScale, 57 * posScale / objectScale);
    gamepadIconItem->setZValue(12);

    // Отладочный вывод позиций
    qDebug() << "UI элементы созданы:";
    qDebug() << "  Фон баров: pos =" << barsBgItem->pos() << "size =" << scaledBarsBg.size();
    qDebug() << "  Hunger Bar: pos =" << hungerBarItem->pos();
    qDebug() << "  Happiness Bar: pos =" << happinessBarItem->pos();
    qDebug() << "  Sleep Bar: pos =" << sleepBarItem->pos();
    qDebug() << "  HP Bar: pos =" << hpBarItem->pos();
    qDebug() << "  Sleep Icon: pos =" << sleepIconItem->pos();
    qDebug() << "  Food Icon: pos =" << foodIconItem->pos();
    qDebug() << "  Gamepad Icon: pos =" << gamepadIconItem->pos();
}
void MainWindow::setupCat()
{
    qDebug() << "=== Начинаем setupCat() ===";

    if (catSpriteSheet.isNull()) {
        qDebug() << "ОШИБКА: catSpriteSheet пустой!";
        return;
    }

    // Размеры после масштабирования
    const int SCALE_FACTOR = 4;
    const int FRAME_SIZE = 32 * SCALE_FACTOR; // 128

    qDebug() << "Размер спрайт-листа:" << catSpriteSheet.size();
    qDebug() << "Размер одного кадра:" << FRAME_SIZE << "x" << FRAME_SIZE;

    // Просто выведем информацию, но не будем проверять размеры
    if (catSpriteSheet.width() < 4 * FRAME_SIZE ||
        catSpriteSheet.height() < 8 * FRAME_SIZE) {
        qDebug() << "ВНИМАНИЕ: спрайт-лист может быть слишком маленьким";
        qDebug() << "Требуется минимум:" << 4*FRAME_SIZE << "x" << 8*FRAME_SIZE;
        qDebug() << "Фактический размер:" << catSpriteSheet.size();
        // НЕ выходим! Пробуем работать с тем, что есть
    }

    // Позиция кота
    int startX = RoomPos::WINDOW_WIDTH / 2 - FRAME_SIZE / 2;
    int startY = RoomPos::WALL_HEIGHT + 150;

    // Создаем кота
    cat = new Cat(startX, startY);

    // Берем первый кадр
    QPixmap firstFrame;
    if (catSpriteSheet.width() >= FRAME_SIZE &&
        catSpriteSheet.height() >= FRAME_SIZE) {
        firstFrame = catSpriteSheet.copy(0, 0, FRAME_SIZE, FRAME_SIZE);
    }

    if (firstFrame.isNull()) {
        qDebug() << "Не удалось вырезать кадр, создаем заглушку";
        firstFrame = QPixmap(FRAME_SIZE, FRAME_SIZE);
        firstFrame.fill(QColor(255, 150, 150, 200)); // Розовый
    }

    // Добавляем на сцену
    catItem = gameScene->addPixmap(firstFrame);
    catItem->setPos(startX, startY);
    catItem->setZValue(10);
    catItem->setData(0, "cat");
    catItem->setCursor(Qt::PointingHandCursor);

    qDebug() << "Кот создан успешно";
    qDebug() << "=== Завершен setupCat() ===";
}

void MainWindow::setupTimers()
{
    // Создаем таймер для обновления игры
    gameTimer = new QTimer(this);
    connect(gameTimer, &QTimer::timeout, this, &MainWindow::updateGame);
    gameTimer->start(40); // 20 FPS (50 мс)

    qDebug() << "Таймер игры запущен";
}

// Обработка кликов
void MainWindow::mousePressEvent(QMouseEvent* event)
{
    QGraphicsItem* item = gameScene->itemAt(ui->graphicsView->mapToScene(event->pos()),
                                            ui->graphicsView->transform());

    if (!item) return;

    QString itemType = item->data(0).toString();

    if (itemType == "lamp") {
        toggleLamp();
    }
    else if (itemType == "food") {
        isFeeding = true;
        qDebug() << "Еда выбрана";
    }
    else if (itemType == "cat") {
        if (isFeeding) {
            feedCat();
            isFeeding = false;
        } else {
            petCat();
        }
    }
}
void MainWindow::toggleLamp()
{
    if (!isLampOn) {
        lampItem->setPixmap(GameTextures::scaleTexture(textures.lampOn, 4));
        isLampOn = true;
        qDebug() << "Лампа включена";
    } else {
        lampItem->setPixmap(GameTextures::scaleTexture(textures.lampOff, 4));
        isLampOn = false;
        qDebug() << "Лампа выключена";
    }
}

void MainWindow::feedCat()
{
    if (cat) {
        qDebug() << "Кот покормлен!";
        // Здесь можно добавить логику насыщения кота
    }
}
void MainWindow::petCat()
{
    if (cat) {
        qDebug() << "Кот поглажен!";
        // Здесь можно добавить логику увеличения счастья
    }
}
void MainWindow::updateGame()
{
    if (!cat || !catItem) return;

    const int SCALE_FACTOR = 4;
    const int ORIGINAL_FRAME = 32;
    const int SCALED_FRAME = ORIGINAL_FRAME * SCALE_FACTOR; // 128

    // Сохраняем старую позицию для возможного отката
    int oldX = cat->getX();
    int oldY = cat->getY();

    // Двигаем кота
    cat->move();

    // Проверяем столкновения с запрещенными зонами
    int newX = cat->getX();
    int newY = cat->getY();

    QRectF catRect(newX, newY, SCALED_FRAME, SCALED_FRAME);
    bool collisionDetected = false;
    QRectF* collidedZone = nullptr;

    // Проверяем все запрещенные зоны
    if (catRect.intersects(RoomPos::FORBIDDEN_ZONE1)) {
        collisionDetected = true;
        collidedZone = const_cast<QRectF*>(&RoomPos::FORBIDDEN_ZONE1);
    } else if (catRect.intersects(RoomPos::FORBIDDEN_ZONE2)) {
        collisionDetected = true;
        collidedZone = const_cast<QRectF*>(&RoomPos::FORBIDDEN_ZONE2);
    } else if (catRect.intersects(RoomPos::FORBIDDEN_ZONE3)) {
        collisionDetected = true;
        collidedZone = const_cast<QRectF*>(&RoomPos::FORBIDDEN_ZONE3);
    }

    // Если обнаружено столкновение, отталкиваем кота
    if (collisionDetected && collidedZone) {
        // Вычисляем центр запрещенной зоны и кота
        QPointF zoneCenter = collidedZone->center();
        QPointF catCenter(newX + SCALED_FRAME/2, newY + SCALED_FRAME/2);

        // Вектор от зоны к коту (направление "отталкивания")
        QPointF pushVector = catCenter - zoneCenter;

        // Нормализуем вектор (приводим к длине 1)
        float length = sqrt(pushVector.x()*pushVector.x() + pushVector.y()*pushVector.y());
        if (length > 0) {
            pushVector /= length;

            // Пробуем оттолкнуть на разное расстояние
            bool foundValidPosition = false;
            int pushDistance = SCALED_FRAME; // Начальное расстояние отталкивания

            for (int attempt = 0; attempt < 5; attempt++) {
                // Вычисляем новую позицию
                int pushX = oldX + pushVector.x() * pushDistance;
                int pushY = oldY + pushVector.y() * pushDistance;

                QRectF pushedRect(pushX, pushY, SCALED_FRAME, SCALED_FRAME);

                // Проверяем, что новая позиция не пересекается с запрещенными зонами
                if (!pushedRect.intersects(RoomPos::FORBIDDEN_ZONE1) &&
                    !pushedRect.intersects(RoomPos::FORBIDDEN_ZONE2) &&
                    !pushedRect.intersects(RoomPos::FORBIDDEN_ZONE3) &&
                    pushX >= 0 && pushX <= RoomPos::WINDOW_WIDTH - SCALED_FRAME &&
                    pushY >= RoomPos::WALL_HEIGHT && pushY <= RoomPos::WINDOW_HEIGHT - SCALED_FRAME) {

                    // Нашли валидную позицию
                    cat->setPosition(pushX, pushY);
                    foundValidPosition = true;

                    // Меняем направление движения
                    cat->changeDirection();

                    // Отладочный вывод
                    static int collisionCount = 0;
                    if (collisionCount++ % 10 == 0) {
                        qDebug() << "Кот оттолкнулся от запретной зоны на"
                                 << pushDistance << "пикселей";
                        qDebug() << "Новая позиция:" << pushX << pushY;
                    }
                    break;
                }

                // Уменьшаем расстояние отталкивания для следующей попытки
                pushDistance -= SCALED_FRAME / 4;
                if (pushDistance < 10) pushDistance = 10; // Минимальное расстояние
            }

            // Если не нашли валидную позицию, возвращаем на старое место
            if (!foundValidPosition) {
                cat->setPosition(oldX, oldY);
                cat->changeDirection();
                qDebug() << "Не удалось найти валидную позицию, возврат в:" << oldX << oldY;
            }
        }
    }

    // Анимация (ваш существующий код)
    int currentFrame = cat->getCurrentFrame() % 4;
    PetState currentState = cat->getState();
    int animationRow = cat->getAnimationRowForState(currentState);

    // Ограничиваем ряд
    if (animationRow < 0) animationRow = 0;
    if (animationRow > 7) animationRow = 7;

    // Вырезаем оригинальный кадр
    int sourceX = currentFrame * ORIGINAL_FRAME;
    int sourceY = animationRow * ORIGINAL_FRAME;

    if (sourceX + ORIGINAL_FRAME <= catSpriteSheet.width() &&
        sourceY + ORIGINAL_FRAME <= catSpriteSheet.height()) {

        QPixmap originalFrame = catSpriteSheet.copy(
            sourceX, sourceY, ORIGINAL_FRAME, ORIGINAL_FRAME);

        QPixmap scaledFrame = originalFrame.scaled(
            SCALED_FRAME, SCALED_FRAME,
            Qt::IgnoreAspectRatio,
            Qt::FastTransformation
            );

        catItem->setPixmap(scaledFrame);

    } else {
        QPixmap fallback(SCALED_FRAME, SCALED_FRAME);
        fallback.fill(QColor(255, 200, 150));
        catItem->setPixmap(fallback);
    }

    // Обновляем позицию на сцене
    newX = cat->getX();
    newY = cat->getY();
    catItem->setPos(newX, newY);

    // Проверка границ комнаты (улучшенная версия)
    bool hitWall = false;

    if (newX < 0) {
        cat->setPosition(0, newY);
        hitWall = true;
    }
    if (newX > RoomPos::WINDOW_WIDTH - SCALED_FRAME) {
        cat->setPosition(RoomPos::WINDOW_WIDTH - SCALED_FRAME, newY);
        hitWall = true;
    }
    if (newY < RoomPos::WALL_HEIGHT) {
        cat->setPosition(newX, RoomPos::WALL_HEIGHT);
        hitWall = true;
    }
    if (newY > RoomPos::WINDOW_HEIGHT - SCALED_FRAME) {
        cat->setPosition(newX, RoomPos::WINDOW_HEIGHT - SCALED_FRAME);
        hitWall = true;
    }

    // Если ударился о стену - меняем направление
    if (hitWall) {
        cat->changeDirection();

        // Отладочный вывод
        static int wallHitCount = 0;
        if (wallHitCount++ % 20 == 0) {
            qDebug() << "Кот ударился о стену в позиции:" << newX << newY;
        }
    }

    // Редкий отладочный вывод
    static int frameCount = 0;
    if (frameCount++ % 180 == 0) { // Каждые 3 секунды при 60 FPS
        qDebug() << "Кот: x=" << cat->getX() << "y=" << cat->getY()
                 << "state=" << static_cast<int>(cat->getState());
    }
}

MainWindow::~MainWindow()
{
    delete ui;
    delete cat;  // Удаляем кота
    delete gameTimer;
}

void MainWindow::createCatSpriteSheet()
{
    const int SCALE_FACTOR = 4;
    const int ORIGINAL_FRAME_SIZE = 32;

    // 1. Загружаем оригинальный спрайт-лист
    QPixmap original;
    if (original.load(":/textures/cat_spritesheet.png")) {
        qDebug() << "Спрайт-лист загружен, оригинальный размер:" << original.size();

        // 2. Проверяем, правильный ли размер
        if (original.width() == 128 && original.height() == 256) {
            qDebug() << "Размеры правильные (128x256)";
        } else {
            qDebug() << "ВНИМАНИЕ: ожидалось 128x256, получено:" << original.size();
        }

        // 3. Масштабируем ВЕСЬ спрайт-лист
        catSpriteSheet = original.scaled(
            original.width() * SCALE_FACTOR,
            original.height() * SCALE_FACTOR,
            Qt::IgnoreAspectRatio,
            Qt::SmoothTransformation
            );

        qDebug() << "После масштабирования:" << catSpriteSheet.size();

        // 4. СОХРАНИМ для проверки (можно удалить потом)
        // catSpriteSheet.save("scaled_cat_spritesheet_debug.png");

    } else {
        // Если не загрузился, создаем простой спрайт-лист
        qDebug() << "Не удалось загрузить спрайт-лист, создаем тестовый";

        int frameWidth = ORIGINAL_FRAME_SIZE * SCALE_FACTOR;  // 128
        int frameHeight = ORIGINAL_FRAME_SIZE * SCALE_FACTOR; // 128

        // Создаем спрайт-лист: 4 кадра по ширине, 8 состояний по высоте
        catSpriteSheet = QPixmap(4 * frameWidth, 8 * frameHeight);
        catSpriteSheet.fill(Qt::transparent);

        QPainter painter(&catSpriteSheet);

        for (int row = 0; row < 8; row++) {
            for (int col = 0; col < 4; col++) {
                int x = col * frameWidth;
                int y = row * frameHeight;

                // Цветные квадраты для разных состояний
                QColor colors[] = {
                    Qt::red, Qt::green, Qt::blue, Qt::yellow,
                    Qt::cyan, Qt::magenta, Qt::gray, Qt::darkRed
                };

                painter.fillRect(x, y, frameWidth, frameHeight, colors[row % 8]);

                // Рисуем круг - "кота"
                painter.setBrush(QBrush(QColor(255, 200, 150)));
                painter.setPen(QPen(Qt::black, 3));
                painter.drawEllipse(x + 20, y + 20, frameWidth - 40, frameHeight - 40);

                // Текст для отладки
                painter.setPen(Qt::white);
                QFont font;
                font.setPointSize(20);
                painter.setFont(font);
                painter.drawText(x + 40, y + 70, QString("%1-%2").arg(row).arg(col));
            }
        }

        qDebug() << "Создан тестовый спрайт-лист:" << catSpriteSheet.size();
    }
}

void MainWindow::createTestSpriteSheet()
{
    const int SCALE_FACTOR = 4;
    const int ORIGINAL_FRAME = 32;
    const int FRAME_WIDTH = ORIGINAL_FRAME * SCALE_FACTOR;  // 128
    const int FRAME_HEIGHT = ORIGINAL_FRAME * SCALE_FACTOR; // 128

    int cols = 4;
    int rows = 8;

    catSpriteSheet = QPixmap(cols * FRAME_WIDTH, rows * FRAME_HEIGHT);
    catSpriteSheet.fill(Qt::transparent);

    QPainter painter(&catSpriteSheet);
    painter.setRenderHint(QPainter::Antialiasing);

    for (int row = 0; row < rows; row++) {
        for (int col = 0; col < cols; col++) {
            int x = col * FRAME_WIDTH;
            int y = row * FRAME_HEIGHT;

            // Разные цвета для разных состояний
            QColor colors[] = {
                QColor(255, 200, 150), // 0: IDLE
                QColor(255, 150, 100), // 1: WALK_DOWN
                QColor(200, 255, 150), // 2: WALK_RIGHT
                QColor(150, 200, 255), // 3: WALK_UP
                QColor(255, 150, 255), // 4: WALK_LEFT
                QColor(200, 150, 100), // 5: SIT
                QColor(150, 200, 150), // 6: LICK_PAW
                QColor(150, 150, 255), // 7: SLEEP/JUMP
            };

            painter.fillRect(x, y, FRAME_WIDTH, FRAME_HEIGHT, colors[row % 8]);

            // Номер состояния и кадра
            painter.setPen(Qt::black);
            QFont font;
            font.setPointSize(24);
            painter.setFont(font);
            painter.drawText(x + 20, y + 60, QString("Row %1").arg(row));
            painter.drawText(x + 20, y + 100, QString("Frame %1").arg(col));
        }
    }

    qDebug() << "Создан тестовый спрайт-лист размером:" << catSpriteSheet.size();
    qDebug() << "Ожидаемый размер: 512x1024, фактический:" << catSpriteSheet.size();
}

void MainWindow::loadAndScaleCatSprite()
{
    const int SCALE_FACTOR = 4;

    // Пробуем загрузить
    QPixmap original;
    if (original.load(":/textures/cat_spritesheet.png")) {
        qDebug() << "Оригинальный спрайт загружен:" << original.size();

        // ЯВНО масштабируем
        catSpriteSheet = original.scaled(
            original.width() * SCALE_FACTOR,
            original.height() * SCALE_FACTOR,
            Qt::IgnoreAspectRatio,
            Qt::SmoothTransformation
            );

        qDebug() << "После масштабирования:" << catSpriteSheet.size();

        // Проверяем результат
        if (catSpriteSheet.size() != QSize(512, 1024)) {
            qDebug() << "ОШИБКА: масштабирование не сработало!";
            qDebug() << "Создаем тестовый спрайт";
            createTestSpriteSheet();
        }
    } else {
        qDebug() << "Не удалось загрузить спрайт-лист";
        createTestSpriteSheet();
    }
}
