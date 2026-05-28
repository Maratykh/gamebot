#pragma once

#include <vector>
#include <map>
#include <functional>
#include <algorithm>
#include "utility/geometry.h"

template<class T>
class ObjectMap {
public:
    void Place(Coordinate pos, T* obj) {
        auto& cell = map_[pos];
        if (std::find(cell.begin(), cell.end(), obj) == cell.end()) {
            cell.push_back(obj);
        }
    }

    std::vector<T*>& Get(Coordinate pos) {
        return map_[pos];
    }

    const std::vector<T*>& Get(Coordinate pos) const {
        auto it = map_.find(pos);
        if (it != map_.end()) {
            return it->second;
        }
        static const std::vector<T*> empty;
        return empty;
    }

    void Remove(Coordinate pos, T* obj) {
        auto it = map_.find(pos);
        if (it != map_.end()) {
            auto& vec = it->second;
            vec.erase(std::remove(vec.begin(), vec.end(), obj), vec.end());
            if (vec.empty()) {
                map_.erase(it);
            }
        }
    }

private:
    std::map<Coordinate, std::vector<T*>> map_;
};

template<class T>
class Array2D {
public:
    Array2D() : width_(0), height_(0) {}
    Array2D(int width, int height) : width_(width), height_(height), data_(width * height) {}

    T& Get(int x, int y) {
        return data_[y * width_ + x];
    }

    const T& Get(int x, int y) const {
        return data_[y * width_ + x];
    }

    T& Get(const Coordinate2D& pos) {
        return Get(pos.x_pos, pos.y_pos);
    }

    const T& Get(const Coordinate2D& pos) const {
        return Get(pos.x_pos, pos.y_pos);
    }

    int GetWidth() const { return width_; }
    int GetHeight() const { return height_; }

private:
    int width_;
    int height_;
    std::vector<T> data_;
};

using Callback = std::function<void()>;

