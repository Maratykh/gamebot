#pragma once

#include <QPainter>
#include <QPolygonF>
#include <QPen>
#include <QBrush>
#include <algorithm>
#include "utility/geometry.h"
#include "utility/assets.h"

class Painter {
public:
    Painter(QPainter& painter) : painter_(painter) {}

    void PreparePaint(CoordinateF player_pos, Size field_size, Size window_size) {
        const int tile_size = 64;
        int field_pixel_width = field_size.width * tile_size;
        int field_pixel_height = field_size.height * tile_size;
        
        double camera_x = player_pos.x_pos * tile_size - window_size.width / 2.0;
        double camera_y = player_pos.y_pos * tile_size - window_size.height / 2.0;
        
        camera_x = std::max(0.0, std::min(camera_x, static_cast<double>(field_pixel_width - window_size.width)));
        camera_y = std::max(0.0, std::min(camera_y, static_cast<double>(field_pixel_height - window_size.height)));
        
        painter_.resetTransform();
        painter_.translate(-camera_x, -camera_y);
    }

    void DrawFloor(const Asset& asset, Coordinate pos, double darkness) {
        const int tile_size = 64;
        int x = pos.x_pos * tile_size;
        int y = pos.y_pos * tile_size;
        
        double opacity = 1.0 - darkness;
        if (opacity <= 0.0) return;
        
        painter_.setOpacity(opacity);
        if (asset.pixmap.isNull()) {
            painter_.setBrush(QColor(100, 150, 100));
            painter_.setPen(QPen(QColor(80, 120, 80), 1));
            painter_.drawRect(x, y, tile_size, tile_size);
        } else {
            painter_.drawPixmap(x, y, tile_size, tile_size, asset.pixmap);
        }
        painter_.setOpacity(1.0);
    }

    void DrawWall(const Asset& asset, Coordinate pos, Orientation orientation, double darkness) {
        const int tile_size = 64;
        int x = pos.x_pos * tile_size;
        int y = pos.y_pos * tile_size;
        
        double opacity = 1.0 - darkness;
        if (opacity <= 0.0) return;
        
        painter_.setOpacity(opacity);
        if (asset.pixmap.isNull()) {
            painter_.setBrush(QColor(150, 150, 150));
            painter_.setPen(QPen(QColor(100, 100, 100), 2));
        }
        
        if (orientation == Orientation::kHorizontal) {
            painter_.drawPixmap(x, y - tile_size / 4, tile_size, tile_size / 2, asset.pixmap);
        } else {
            painter_.drawPixmap(x - tile_size / 4, y, tile_size / 2, tile_size, asset.pixmap);
        }
        painter_.setOpacity(1.0);
    }

    void DrawObject(const Asset& asset, CoordinateF pos, double darkness) {
        const int tile_size = 64;
        double x = pos.x_pos * tile_size;
        double y = pos.y_pos * tile_size;
        
        double opacity = 1.0 - darkness;
        if (opacity <= 0.0) return;
        
        painter_.setOpacity(opacity);
        if (asset.pixmap.isNull()) {
            painter_.setBrush(QColor(200, 100, 100));
            painter_.setPen(QPen(QColor(150, 50, 50), 2));
            painter_.drawEllipse(static_cast<int>(x) + tile_size/4,
                                 static_cast<int>(y) + tile_size/4,
                                 tile_size/2, tile_size/2);
        } else {
            painter_.drawPixmap(static_cast<int>(x), static_cast<int>(y), asset.pixmap);
        }
        painter_.setOpacity(1.0);
    }

    void DrawInventoryItem(int offset, const Asset& asset) {
        const int item_size = 48;
        painter_.drawPixmap(offset, 10, item_size, item_size, asset.pixmap);
    }

    void DrawWaterIndicator(int x, int y, int size, bool has_water, const Asset& water_asset) {
        // Рамка
        painter_.setPen(QPen(QColor(100, 100, 100), 2));
        painter_.setBrush(QColor(0, 0, 0, 100));
        painter_.drawRoundedRect(x, y, size, size, 8, 8);
        
        if (has_water) {
            painter_.drawPixmap(x + 4, y + 4, size - 8, size - 8, water_asset.pixmap);
        } else {
            // Серая капля (нет воды)
            painter_.setPen(QPen(QColor(80, 80, 80), 2));
            painter_.setBrush(QColor(60, 60, 60, 100));
            painter_.drawEllipse(x + size/2 - 8, y + size/2 - 10, 16, 20);
        }
    }

    void DrawDoorRect(int x, int y, int w, int h,
                      const QColor& fill, const QColor& edge, int edge_width) {
        painter_.setBrush(fill);
        painter_.setPen(QPen(edge, edge_width));
        painter_.drawRect(x, y, w, h);
    }

    void SetOpacity(double opacity) {
        painter_.setOpacity(std::clamp(opacity, 0.0, 1.0));
    }

    QPainter& GetPainter() { return painter_; }

private:
    QPainter& painter_;
};