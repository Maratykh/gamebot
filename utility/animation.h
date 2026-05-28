#pragma once

#include "utility/timer.h"
#include "utility/geometry.h"
#include "utility/utility.h"
#include <algorithm>

template<class T>
class Transition {
public:
    Transition(Timer& timer, const T& start, const T& end, int duration_ms, Callback on_complete)
        : start_(start)
        , end_(end)
        , duration_(duration_ms)
        , on_complete_(on_complete)
        , start_time_(timer.Now())
        , timer_(timer)
    {
        guard_ = timer_.PlanCallback(start_time_ + duration_ms, [this]() {
            if (on_complete_) {
                on_complete_();
            }
        });
    }

    double GetProgress() const {
        int elapsed = timer_.Now() - start_time_;
        double progress = static_cast<double>(elapsed) / static_cast<double>(duration_);
        return std::clamp(progress, 0.0, 1.0);
    }

    T GetPosition() const {
        double progress = GetProgress();
        return Interpolate(start_, end_, progress);
    }

    void StopNow() {
        guard_ = Timer::Guard(); // Отменяем колбэк
    }

private:
    T Interpolate(const T& start, const T& end, double t) const {
        if constexpr (std::is_same_v<T, CoordinateF>) {
            return CoordinateF(
                start.x_pos + (end.x_pos - start.x_pos) * t,
                start.y_pos + (end.y_pos - start.y_pos) * t,
                start.z_pos + (end.z_pos - start.z_pos) * t
            );
        } else {
            // Для других типов нужна специализация
            return start;
        }
    }

    T start_;
    T end_;
    int duration_;
    Callback on_complete_;
    int start_time_;
    Timer& timer_;
    Timer::Guard guard_;
};

