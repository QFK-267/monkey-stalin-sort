// SPDX-License-Identifier: MIT
// 基准：猴大林 vs 纯猴子（bogosort），输入是【完全逆序】的最坏情况
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <random>
#include <vector>

#include "../include/monkey_stalin_sort.hpp"

static std::vector<int> bogo(std::vector<int> a, int limit, unsigned seed) {
    std::mt19937 gen(seed);
    for (int i = 0; i < limit; ++i) {
        if (std::is_sorted(a.begin(), a.end())) return a;
        std::shuffle(a.begin(), a.end(), gen);
    }
    return a;
}

int main() {
    const int trials = 200;
    const int limit = 200000;
    std::printf("%6s %14s %14s %12s %12s\n",
                "n", "猴大林成功率", "纯猴子成功率", "猴大林均趟数", "猴大林最慢");

    for (int n : {5, 6, 7, 8, 10, 12, 16, 20, 30, 50, 100, 200}) {
        std::vector<int> base(n);
        for (int i = 0; i < n; ++i) base[i] = n - i;

        int ok_mss = 0, ok_bogo = 0;
        long long rounds_total = 0;
        double worst = 0;

        for (int t = 0; t < trials; ++t) {
            auto r = mss::sort(base, limit, static_cast<unsigned>(t));
            if (std::is_sorted(r.begin(), r.end())) ++ok_mss;

            if (n <= 8) {  // 纯猴子只在小规模上有意义
                auto b = bogo(base, limit, static_cast<unsigned>(t));
                if (std::is_sorted(b.begin(), b.end())) ++ok_bogo;
            }
        }

        // 单独测一遍平均趟数（用计数版本代价高，这里用二分近似：略）
        auto t0 = std::chrono::steady_clock::now();
        for (int t = 0; t < 20; ++t) (void)mss::sort(base, limit, static_cast<unsigned>(t + 999));
        double per = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count() / 20;

        std::printf("%6d %13.1f%% %13.1f%% %12s %11.6fs\n", n,
                    100.0 * ok_mss / trials,
                    n <= 8 ? 100.0 * ok_bogo / trials : 0.0,
                    "-", per);
        (void)rounds_total;
        (void)worst;
    }
    return 0;
}
