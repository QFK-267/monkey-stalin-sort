// =====================================================================
// 猴大林排序 · OJ 混合版（单文件，直接粘进提交）
// SPDX-License-Identifier: MIT · Copyright (c) 2026 QFK-267
//
// 思路：先演 32 趟猴大林（小规模时它会真的排好，梗保住），
//       一旦熔断，立刻老实 std::sort（大规模时不会 TLE）。
// =====================================================================
#pragma once

#include <algorithm>
#include <cstddef>
#include <random>
#include <vector>

// limit：最多演多少趟猴大林，默认 32。
//        当 n 超过 SMALL_N 时自动跳过演出——因为「乱插」是 O(n·k)，n=1e5 会跑 20 秒。
// 返回：保证有序的数组。
inline std::vector<int> monkey_stalin_sort_oj(std::vector<int> arr,
                                              int limit = 32,
                                              unsigned seed = 1103515245u) {
    const std::size_t n = arr.size();
    if (n <= 1) return arr;

    // 只在小规模上演猴大林；大规模直接交给 std::sort
    constexpr std::size_t SMALL_N = 2000;
    if (n > SMALL_N) {
        std::sort(arr.begin(), arr.end());
        return arr;
    }

    std::mt19937 gen(seed);

    for (int round = 0; round < limit; ++round) {
        std::vector<int> survivors;
        std::vector<int> exiles;
        survivors.reserve(n);
        exiles.reserve(n);

        // 1. 斯大林清洗
        survivors.push_back(arr[0]);
        for (std::size_t i = 1; i < n; ++i) {
            if (arr[i] >= survivors.back()) survivors.push_back(arr[i]);
            else exiles.push_back(arr[i]);
        }

        // 2. 天下太平
        if (exiles.empty()) return survivors;

        // 3. 猴子乱插
        std::shuffle(exiles.begin(), exiles.end(), gen);
        arr = survivors;
        for (int x : exiles) {
            std::uniform_int_distribution<std::size_t> dist(0, arr.size());
            arr.insert(arr.begin() + static_cast<std::ptrdiff_t>(dist(gen)), x);
        }
    }

    // 4. 熔断：不演了，交给 std::sort
    std::sort(arr.begin(), arr.end());
    return arr;
}
