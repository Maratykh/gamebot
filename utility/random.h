#pragma once

#include <vector>
#include <random>
#include <algorithm>

class RandomGen {
public:
    RandomGen() : gen_(std::random_device{}()), dist_(0, 1000000) {}

    template<class T>
    T GetRandomElem(const std::vector<T>& vec) {
        if (vec.empty()) {
            return T{};
        }
        std::uniform_int_distribution<size_t> index_dist(0, vec.size() - 1);
        return vec[index_dist(gen_)];
    }

    int GetInRange(int min, int max) {
        if (min >= max) {
            return min;
        }
        std::uniform_int_distribution<int> range_dist(min, max - 1);
        return range_dist(gen_);
    }

private:
    std::mt19937 gen_;
    std::uniform_int_distribution<int> dist_;
};

