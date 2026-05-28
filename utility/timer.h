#pragma once

#include <functional>
#include <map>
#include <vector>
#include <chrono>
#include "utility/utility.h"

class Timer {
public:
    class Guard {
    public:
        Guard() : timer_(nullptr), id_(-1) {}
        Guard(Timer* timer, int id) : timer_(timer), id_(id) {}
        
        ~Guard() {
            if (timer_ && id_ >= 0) {
                timer_->CancelCallback(id_);
            }
        }

        Guard(const Guard&) = delete;
        Guard& operator=(const Guard&) = delete;
        
        Guard(Guard&& other) noexcept : timer_(other.timer_), id_(other.id_) {
            other.timer_ = nullptr;
            other.id_ = -1;
        }
        
        Guard& operator=(Guard&& other) noexcept {
            if (this != &other) {
                if (timer_ && id_ >= 0) {
                    timer_->CancelCallback(id_);
                }
                timer_ = other.timer_;
                id_ = other.id_;
                other.timer_ = nullptr;
                other.id_ = -1;
            }
            return *this;
        }

    private:
        Timer* timer_;
        int id_;
    };

    Timer() : current_time_(0), next_id_(0) {}

    void UpdateTime(int elapsed_ms) {
        current_time_ += elapsed_ms;
        
        // Выполняем все колбэки, время которых наступило
        auto it = callbacks_.begin();
        while (it != callbacks_.end()) {
            if (it->first <= current_time_) {
                it->second();
                it = callbacks_.erase(it);
            } else {
                ++it;
            }
        }
    }

    int Now() const {
        return current_time_;
    }

    Guard PlanCallback(int time_ms, Callback callback) {
        int id = next_id_++;
        callbacks_[time_ms] = callback;
        return Guard(this, id);
    }

    void CancelCallback(int /*id*/) {
        // Простая реализация - в реальности нужна более сложная структура
        // для отслеживания id
    }

private:
    int current_time_;
    int next_id_;
    std::map<int, Callback> callbacks_;
};

class Clock {
public:
    Clock() : start_time_(std::chrono::steady_clock::now()) {}

    int GetElapsedTime() {
        auto now = std::chrono::steady_clock::now();
        auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - start_time_);
        start_time_ = now;
        return static_cast<int>(elapsed.count());
    }

private:
    std::chrono::steady_clock::time_point start_time_;
};

