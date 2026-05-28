// utility/create_pngs.cpp
#include <QImage>
#include <QPainter>
#include <QDir>
#include <QFileInfo>
#include <QDebug>

void createSprite(const QString& path, QColor color, int size = 64) {
    QDir().mkpath(QFileInfo(path).absolutePath());
    QImage img(size, size, QImage::Format_ARGB32);
    img.fill(color);
    QPainter p(&img);
    p.setPen(QPen(Qt::white, 2));
    p.drawRect(2, 2, size-4, size-4);
    p.end();
    img.save(path);
}

int main() {
    QString base = "resources/sprites/";
    QString tiles = "resources/tiles/";
    
    // Персонажи
    createSprite(base + "robot-up.png", QColor(0,100,200));
    createSprite(base + "robot-down.png", QColor(0,100,200));
    createSprite(base + "robot-left.png", QColor(0,100,200));
    createSprite(base + "robot-right.png", QColor(0,100,200));
    createSprite(base + "victim-up.png", QColor(200,100,0));
    createSprite(base + "victim-down.png", QColor(200,100,0));
    createSprite(base + "victim-left.png", QColor(200,100,0));
    createSprite(base + "victim-right.png", QColor(200,100,0));
    
    // Предметы
    createSprite(base + "key.png", QColor(255,215,0));
    createSprite(base + "hydrant.png", QColor(255,0,0));
    createSprite(base + "drop.png", QColor(0,100,255));
    createSprite(base + "inventory-key.png", QColor(255,215,0));
    createSprite(base + "stair-up.png", QColor(0,200,100));
    createSprite(base + "stair-down.png", QColor(0,200,100));
    createSprite(base + "stair-left.png", QColor(0,200,100));
    createSprite(base + "stair-right.png", QColor(0,200,100));
    createSprite(base + "dstair-up.png", QColor(100,0,200));
    createSprite(base + "dstair-down.png", QColor(100,0,200));
    createSprite(base + "dstair-left.png", QColor(100,0,200));
    createSprite(base + "dstair-right.png", QColor(100,0,200));
    
    // Тайлы
    createSprite(tiles + "floor1.png", QColor(150,150,150));
    createSprite(tiles + "floor4.png", QColor(50,50,50));
    createSprite(tiles + "grass.png", QColor(34,139,34));
    createSprite(tiles + "wall-white.png", QColor(200,200,200));
    createSprite(tiles + "wall-black.png", QColor(50,50,50));
    
    // Анимации
    for(int i=0; i<21; i++) {
        QString n = QString("%1").arg(i,4,10,QChar('0'));
        createSprite(base + "fire/"+n+".png", QColor(255,100,0));
        createSprite(base + "robot-walk-d/"+n+".png", QColor(0,100,200));
        createSprite(base + "robot-walk-l/"+n+".png", QColor(0,100,200));
        createSprite(base + "robot-walk-r/"+n+".png", QColor(0,100,200));
        createSprite(base + "robot-walk-u/"+n+".png", QColor(0,100,200));
    }
    
    qDebug() << "Done!";
    return 0;
}