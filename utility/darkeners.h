#pragma once

#include "utility/darkener.h"
#include <algorithm>
#include <cmath>

class RadialDarkener : public Darkener {
public:
    RadialDarkener(CoordinateF start_point, int radius) : point_{ start_point }, radius_{ radius } {
    }

    double GetDarkness(CoordinateF pos) const override {
        double dist = (pos - point_).Norm();
        if (dist <= radius_) {
            return 0.0;
        }
        return 1.0;
    }

private:
    CoordinateF point_;
    int radius_;
};

class FlashlightDarkener : public Darkener {
public:
    FlashlightDarkener(CoordinateF start_point, int radius, Direction dir, int distance)
        : point_{ start_point }, radius_{ radius }, dir_{ dir }, distance_{ distance } {
    }

    double GetDarkness(CoordinateF pos) const override {
        auto vec = pos - point_;
        CoordinateF dir_vec(Coordinate::FromDirection(dir_));
        double length_in_dir = CoordinateF::Scalar(dir_vec, vec);

        if (length_in_dir > 0) {
            length_in_dir = std::max(0., length_in_dir - distance_);
        } else {
            length_in_dir = std::abs(length_in_dir) * 1.5;
        }

        double length_perpendicular = CoordinateF::Scalar(dir_vec.Rotate90(), vec) * 1.3;

        double cone_darkness = std::hypot(length_in_dir, length_perpendicular) / radius_;
        
        if (cone_darkness <= 1.0) {
            return std::clamp(cone_darkness, 0.0, 1.0);
        }
        return 1.0;
    }

private:
    CoordinateF point_;
    int radius_;
    Direction dir_;
    int distance_;
};