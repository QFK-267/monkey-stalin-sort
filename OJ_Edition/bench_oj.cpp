// 对比：纯猴大林（无兜底） vs 混合版，在 OJ 规模上的表现
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <random>
#include <vector>
#include "monkey_stalin_sort_oj.cpp"

static std::vector<int> pure(std::vector<int> arr, int limit) {
    const std::size_t n = arr.size();
    std::mt19937 gen(1);
    for (int r = 0; r < limit; ++r) {
        std::vector<int> s, e; s.reserve(n); e.reserve(n);
        s.push_back(arr[0]);
        for (std::size_t i = 1; i < n; ++i)
            if (arr[i] >= s.back()) s.push_back(arr[i]); else e.push_back(arr[i]);
        if (e.empty()) return s;
        std::shuffle(e.begin(), e.end(), gen);
        arr = s;
        for (int x : e) { std::uniform_int_distribution<std::size_t> d(0, arr.size());
                          arr.insert(arr.begin() + static_cast<std::ptrdiff_t>(d(gen)), x); }
    }
    return arr;  // 没排好就原样交
}

int main() {
    std::mt19937 g(2026);
    std::printf("%8s %10s %14s %14s %10s\n", "n", "输入", "纯猴大林", "混合版", "std::sort");
    for (int n : {1000, 10000, 100000}) {
        for (int kind = 0; kind < 2; ++kind) {
            std::vector<int> a(n);
            for (int i = 0; i < n; ++i) a[i] = kind == 0 ? n - i : static_cast<int>(g() % 1000000);
            const char* name = kind == 0 ? "逆序" : "随机";

            auto t0 = std::chrono::steady_clock::now();
            auto r1 = pure(a, 32);
            double d1 = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
            bool ok1 = std::is_sorted(r1.begin(), r1.end());

            t0 = std::chrono::steady_clock::now();
            auto r2 = monkey_stalin_sort_oj(a);
            double d2 = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
            bool ok2 = std::is_sorted(r2.begin(), r2.end());

            t0 = std::chrono::steady_clock::now();
            auto r3 = a; std::sort(r3.begin(), r3.end());
            double d3 = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
            (void)r3;

            std::printf("%8d %10s %9.4fs%s %9.4fs%s %9.4fs\n", n, name,
                        d1, ok1 ? "" : "(错!)", d2, ok2 ? "" : "(错!)", d3);
        }
    }
}
