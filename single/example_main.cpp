#include <bits/stdc++.h>
using namespace std;

// ===== 猴大林排序（单文件版，直接粘进 OJ 提交）=====
// MIT License · Copyright (c) 2026 QFK-267
// 用法：先 #include <bits/stdc++.h>，再把下面这段粘在 main 前面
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
std::vector<int> monkey_stalin_sort(const std::vector<int>& input,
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

int main() {
    int n;
    if (!(cin >> n)) return 0;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    auto r = monkey_stalin_sort(a);
    for (size_t i = 0; i < r.size(); ++i) cout << r[i] << " \n"[i + 1 == r.size()];
}
