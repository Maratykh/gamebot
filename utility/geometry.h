#pragma once

#include <string>
#include <cmath>
#include <optional>

enum class Direction {
    kUp,
    kDown,
    kLeft,
    kRight
};

enum class Orientation {
    kHorizontal,
    kVertical
};

struct Coordinate {
    int x_pos = 0;
    int y_pos = 0;
    int z_pos = 0;

    Coordinate() = default;
    Coordinate(int x, int y) : x_pos(x), y_pos(y), z_pos(0) {}
    Coordinate(int x, int y, int z) : x_pos(x), y_pos(y), z_pos(z) {}

    Coordinate operator+(const Coordinate& other) const {
        return Coordinate(x_pos + other.x_pos, y_pos + other.y_pos, z_pos + other.z_pos);
    }

    Coordinate operator-(const Coordinate& other) const {
        return Coordinate(x_pos - other.x_pos, y_pos - other.y_pos, z_pos - other.z_pos);
    }

    Coordinate operator*(int scalar) const {
        return Coordinate(x_pos * scalar, y_pos * scalar, z_pos * scalar);
    }

    bool operator==(const Coordinate& other) const {
        return x_pos == other.x_pos && y_pos == other.y_pos && z_pos == other.z_pos;
    }

    bool operator<(const Coordinate& other) const {
        if (z_pos != other.z_pos) return z_pos < other.z_pos;
        if (y_pos != other.y_pos) return y_pos < other.y_pos;
        return x_pos < other.x_pos;
    }

    static Coordinate FromDirection(Direction dir);
};

struct Coordinate2D {
    int x_pos = 0;
    int y_pos = 0;

    Coordinate2D() = default;
    Coordinate2D(int x, int y) : x_pos(x), y_pos(y) {}
    Coordinate2D(const Coordinate& coord) : x_pos(coord.x_pos), y_pos(coord.y_pos) {}

    Coordinate2D operator+(const Coordinate2D& other) const {
        return Coordinate2D(x_pos + other.x_pos, y_pos + other.y_pos);
    }

    Coordinate2D operator-(const Coordinate2D& other) const {
        return Coordinate2D(x_pos - other.x_pos, y_pos - other.y_pos);
    }

    Coordinate2D operator*(int scalar) const {
        return Coordinate2D(x_pos * scalar, y_pos * scalar);
    }

    bool operator==(const Coordinate2D& other) const {
        return x_pos == other.x_pos && y_pos == other.y_pos;
    }
};

struct CoordinateF {
    double x_pos = 0.0;
    double y_pos = 0.0;
    double z_pos = 0.0;

    CoordinateF() = default;
    CoordinateF(double x, double y) : x_pos(x), y_pos(y), z_pos(0.0) {}
    CoordinateF(double x, double y, double z) : x_pos(x), y_pos(y), z_pos(z) {}
    CoordinateF(const Coordinate& coord) : x_pos(coord.x_pos), y_pos(coord.y_pos), z_pos(coord.z_pos) {}
    CoordinateF(const Coordinate2D& coord) : x_pos(coord.x_pos), y_pos(coord.y_pos), z_pos(0.0) {}

    CoordinateF operator+(const CoordinateF& other) const {
        return CoordinateF(x_pos + other.x_pos, y_pos + other.y_pos, z_pos + other.z_pos);
    }

    CoordinateF operator-(const CoordinateF& other) const {
        return CoordinateF(x_pos - other.x_pos, y_pos - other.y_pos, z_pos - other.z_pos);
    }

    CoordinateF operator*(double scalar) const {
        return CoordinateF(x_pos * scalar, y_pos * scalar, z_pos * scalar);
    }

    double Norm() const {
        return std::sqrt(x_pos * x_pos + y_pos * y_pos + z_pos * z_pos);
    }

    static double Scalar(const CoordinateF& a, const CoordinateF& b) {
        return a.x_pos * b.x_pos + a.y_pos * b.y_pos + a.z_pos * b.z_pos;
    }

    CoordinateF Rotate90() const {
        return CoordinateF(-y_pos, x_pos, z_pos);
    }
};

struct Size {
    int width = 0;
    int height = 0;

    Size() = default;
    Size(int w, int h) : width(w), height(h) {}
};

inline Coordinate Coordinate::FromDirection(Direction dir) {
    switch (dir) {
        case Direction::kUp:
            return Coordinate(0, -1, 0);
        case Direction::kDown:
            return Coordinate(0, 1, 0);
        case Direction::kLeft:
            return Coordinate(-1, 0, 0);
        case Direction::kRight:
            return Coordinate(1, 0, 0);
    }
    return Coordinate(0, 0, 0);
}

inline Orientation ToOrientation(Direction dir) {
    switch (dir) {
        case Direction::kUp:
        case Direction::kDown:
            return Orientation::kVertical;
        case Direction::kLeft:
        case Direction::kRight:
            return Orientation::kHorizontal;
    }
    return Orientation::kHorizontal;
}

inline std::string ToString(const Coordinate& coord) {
    return "(" + std::to_string(coord.x_pos) + ", " + std::to_string(coord.y_pos) + ", " + std::to_string(coord.z_pos) + ")";
}

inline std::string ToString(Direction dir) {
    switch (dir) {
        case Direction::kUp:
            return "Up";
        case Direction::kDown:
            return "Down";
        case Direction::kLeft:
            return "Left";
        case Direction::kRight:
            return "Right";
    }
    return "Unknown";
}

inline Direction Invert(Direction dir) {
    switch (dir) {
        case Direction::kUp:
            return Direction::kDown;
        case Direction::kDown:
            return Direction::kUp;
        case Direction::kLeft:
            return Direction::kRight;
        case Direction::kRight:
            return Direction::kLeft;
    }
    return dir;
}

inline int GetDistance(const Coordinate& a, const Coordinate& b) {
    int dx = a.x_pos - b.x_pos;
    int dy = a.y_pos - b.y_pos;
    int dz = a.z_pos - b.z_pos;
    return static_cast<int>(std::sqrt(dx * dx + dy * dy + dz * dz));
}

inline std::optional<Direction> GetDirectionToward(const Coordinate& from, const Coordinate& to) {
    int dx = to.x_pos - from.x_pos;
    int dy = to.y_pos - from.y_pos;
    
    if (std::abs(dx) > std::abs(dy)) {
        return dx > 0 ? Direction::kRight : Direction::kLeft;
    } else if (dy != 0) {
        return dy > 0 ? Direction::kDown : Direction::kUp;
    }
    return std::nullopt;
}

