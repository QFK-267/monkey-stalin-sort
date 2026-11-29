// SPDX-License-Identifier: MIT
// Monkey-Stalin Sort —— 猴子排序 + 斯大林排序的杂交品种
#pragma once

#include <algorithm>
#include <cstddef>
#include <random>
#include <vector>

namespace mss {

/**
 * @brief 猴大林排序。
 *
 * 每一趟：
 *   1. 斯大林扫描：从左往右保留「不小于前一个幸存者」的元素，其余全部流放；
 *   2. 流放者随机打乱后，随机插回幸存者队列里的任意位置；
 *   3. 没有流放者时，幸存者必然单调不减，直接返回。
 *
 * @param input 待排序数据
 * @param limit 熔断趟数上限；达到上限后返回当前（可能局部有序的）数组
 * @return 排序结果（正常收敛时保证有序）
 */
inline std::vector<int> sort(const std::vector<int>& input,
                             int limit = 100000,
                             unsigned seed = std::random_device{}()) {
    if (input.size() <= 1) return input;

    std::vector<int> arr = input;
    std::mt19937 gen(seed);

    for (int round = 1; round <= limit; ++round) {
        std::vector<int> survivors;
        std::vector<int> exiles;
        survivors.reserve(arr.size());
        exiles.reserve(arr.size());

        // 1. 斯大林清洗
        survivors.push_back(arr[0]);
        for (std::size_t i = 1; i < arr.size(); ++i) {
            if (arr[i] >= survivors.back()) survivors.push_back(arr[i]);
            else exiles.push_back(arr[i]);
        }

        // 2. 天下太平
        if (exiles.empty()) return survivors;

        // 3. 猴子乱插
        std::shuffle(exiles.begin(), exiles.end(), gen);
        arr = survivors;
        for (int exile : exiles) {
            std::uniform_int_distribution<std::size_t> dist(0, arr.size());
            arr.insert(arr.begin() + static_cast<std::ptrdiff_t>(dist(gen)), exile);
        }
    }

    // 4. 熔断：不发脾气，只交作业
    return arr;
}

}  // namespace mss
