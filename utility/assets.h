#pragma once

#include <QPixmap>
#include <QColor>
#include <QDebug>
#include <QPainter>
#include <QString>
#include <QTransform>
#include <map>
#include <vector>
#include <string>
#include "utility/geometry.h"

struct Asset {
    QPixmap pixmap;
    Asset() = default;
    Asset(const QPixmap& p) : pixmap(p) {}

    void ChangeColor(const QColor& color) {
        if (pixmap.isNull()) return;
        QPixmap colored = pixmap;
        QPainter painter(&colored);
        painter.setCompositionMode(QPainter::CompositionMode_SourceIn);
        painter.fillRect(colored.rect(), color);
        painter.end();
        pixmap = colored;
    }

    void Rotate(int times) {
        if (pixmap.isNull() || times == 0) return;
        QTransform transform;
        transform.rotate(90 * times);
        pixmap = pixmap.transformed(transform, Qt::SmoothTransformation);
    }
    
    bool IsValid() const {
        return !pixmap.isNull();
    }
};

struct AssetInDirections {
    Asset up, down, left, right;
    const Asset& Get(Direction dir) const {
        switch (dir) {
            case Direction::kUp:    return up;
            case Direction::kDown:  return down;
            case Direction::kLeft:  return left;
            case Direction::kRight: return right;
        }
        return down;
    }
};

struct AnimatedAsset {
    std::vector<Asset> frames;
    const Asset& GetFrame(int index) const {
        if (frames.empty()) { static Asset empty; return empty; }
        return frames[index % frames.size()];
    }
    const Asset& GetAt(double progress) const {
        if (frames.empty()) { static Asset empty; return empty; }
        int index = static_cast<int>(progress * frames.size());
        index = std::min(index, static_cast<int>(frames.size() - 1));
        return frames[index];
    }
};

struct AnimatedAssetInDirections {
    AnimatedAsset up, down, left, right;
    const AnimatedAsset& Get(Direction dir) const {
        switch (dir) {
            case Direction::kUp:    return up;
            case Direction::kDown:  return down;
            case Direction::kLeft:  return left;
            case Direction::kRight: return right;
        }
        return down;
    }
};

class AssetLoader {
public:
    Asset LoadSprite(const std::string& category, const std::string& name) {
        QString key = QString::fromStdString(category + "/" + name);
        auto it = cache_.find(key);
        if (it != cache_.end()) return it->second;

        QString path = QString(":/%1/%2.png")
            .arg(QString::fromStdString(category))
            .arg(QString::fromStdString(name));

        QPixmap pixmap(path);
        if (pixmap.isNull()) {
            qWarning() << "Failed to load:" << path;
        }
        Asset a(pixmap);
        cache_[key] = a;
        return a;
    }

    Asset LoadTile(const std::string& category, const std::string& name) {
        return LoadSprite(category, name);
    }

    AssetInDirections LoadWithDirection(const std::string& category, const std::string& name) {
        AssetInDirections r;
        r.up    = LoadSprite(category, name + "-up");
        r.down  = LoadSprite(category, name + "-down");
        r.left  = LoadSprite(category, name + "-left");
        r.right = LoadSprite(category, name + "-right");
        return r;
    }

    AnimatedAssetInDirections LoadAnimatedWithDirection(
        const std::string& category,
        const std::string& name,
        int frame_count)
    {
        AnimatedAssetInDirections r;
        for (int i = 0; i < frame_count; ++i) {
            QString num = QString("%1").arg(i, 4, 10, QChar('0'));
            std::string n = num.toStdString();
            r.up.frames.push_back(   LoadSprite(category, name + "-u/" + n));
            r.down.frames.push_back( LoadSprite(category, name + "-d/" + n));
            r.left.frames.push_back( LoadSprite(category, name + "-l/" + n));
            r.right.frames.push_back(LoadSprite(category, name + "-r/" + n));
        }
        return r;
    }

    AnimatedAsset LoadAnimatedObject(
        const std::string& category,
        const std::string& path,
        int frame_count)
    {
        AnimatedAsset r;
        for (int i = 0; i < frame_count; ++i) {
            QString num = QString("%1").arg(i, 4, 10, QChar('0'));
            r.frames.push_back(LoadSprite(category, path + num.toStdString()));
        }
        return r;
    }

private:
    std::map<QString, Asset> cache_;
};