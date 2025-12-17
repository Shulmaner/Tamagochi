#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPixmap>
#include <QTimer>
#include <QThread>
#include <QGraphicsEffect>
#include <QGraphicsOpacityEffect>
#include <QGraphicsScene>
#include <QGraphicsItem>
#include <QMouseEvent>
#include "textures.h"
#include "cat.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void setupRoomBackground();
    void setupFurniture();
    void setupUI();
    void setupCat();
    void setupTimers();
    void toggleLamp();
    void feedCat();
    void petCat();
    void updateGame();
    void createCatSpriteSheet();
    void createTestSpriteSheet();
    void loadAndScaleCatSprite();

private:
    Ui::MainWindow *ui;
    QGraphicsScene *gameScene;
    GameTextures textures;
    Cat* cat;
    QGraphicsPixmapItem* lampItem;
    QGraphicsPixmapItem* foodItem;
    QGraphicsPixmapItem* bedItem;
    QGraphicsPixmapItem* catItem;
    QTimer* gameTimer;
    bool isFeeding = false;          // Выбрана ли еда для кормления
    bool isSleeping = false;         // Спит ли кот
    bool isLampOn = false;

    QPixmap catSpriteSheet;

protected:
    void mousePressEvent(QMouseEvent* event) override;

};
#endif // MAINWINDOW_H
