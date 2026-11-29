# OJ 版 · 猴大林排序（带兜底）

> 「前面三十几趟我做猴大林，之后我做 `std::sort`。」
> **梗留住了，TLE 也躲掉了。**

---

## 为什么不直接用原版

原版（仓库根目录那份）**只适合当乐子**：

| n | 原版耗时 | 结果正确？ |
|---:|---:|---|
| 1,000 | 0.0050s | ❌ 没排好 |
| 10,000 | 0.1462s | ❌ |
| 100,000 | **21.2s** | ❌ |

**n=1e5 要 21 秒，还排不对。** 判题机 1 秒限制，直接 TLE + WA 双杀。

**根因：** 每趟要把流放者随机「插回中间」，`vector::insert` 是 O(n)，
一趟 O(n·k)，跑 32 趟就是 32 倍的平方级开销。

---

## 混合版怎么做的

```cpp
if (n > 2000) { std::sort(arr.begin(), arr.end()); return arr; }   // 大规模：不演
// 小规模：先演 limit(默认 32) 趟猴大林
// 熔断后：std::sort 收尾
```

**一句话：小数据保留猴大林的表演，大数据直接交给 `std::sort`。**

---

## 实测（`g++ -O2 -std=c++17`）

| n | 输入 | 纯猴大林 | **混合版** | `std::sort` |
|---:|---|---:|---:|---:|
| 1,000 | 逆序 | 0.0048s（错） | **0.0049s** | 0.0000s |
| 1,000 | 随机 | 0.0041s（错） | **0.0032s** | 0.0001s |
| 10,000 | 逆序 | 0.1269s（错） | **0.0002s** | 0.0001s |
| 10,000 | 随机 | 0.0992s（错） | **0.0013s** | 0.0015s |
| 100,000 | 逆序 | 21.2s（错） | **0.0023s** | 0.0023s |
| 100,000 | 随机 | 19.9s（错） | **0.0188s** | 0.0190s |

**n ≥ 10⁴ 时，混合版和 `std::sort` 的差距在毫秒级 —— 也就是「几乎一样快」。**

---

## 怎么用

**① 复制函数**

```bash
# 把 monkey_stalin_sort_oj.cpp 整个文件的内容拷走
cat OJ_Edition/monkey_stalin_sort_oj.cpp
```

**② 粘进提交（单文件 OJ 唯一可行的方式 —— `#include` 远程 URL 编译不认，判题机也是离线的）**

```cpp
#include <bits/stdc++.h>
using namespace std;

// ↓ 粘贴 monkey_stalin_sort_oj.cpp 的全部内容

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n; cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    auto r = monkey_stalin_sort_oj(a);
    for (size_t i = 0; i < r.size(); ++i) cout << r[i] << " \n"[i + 1 == r.size()];
}
```

**③ 本地验证**

```bash
g++ -O2 -std=c++17 -Wall -Wextra -o t OJ_Edition/example_main.cpp && echo ok
```

---

## 参数

```cpp
std::vector<int> monkey_stalin_sort_oj(
    std::vector<int> arr,   // 值传递，不改你的原数组
    int limit = 32,         // 最多演几趟猴大林
    unsigned seed = 1103515245u   // 固定种子，结果可复现
);
```

**`limit = 0`** → 退化成纯 `std::sort`
**`limit = 65536` + `n` 很小** → 几乎就是原版猴大林

---

## 什么时候真的该用它

```
✅ 交作业时想恶心一下看代码的人
✅ 教学演示：排序算法能有多离谱
❌ 任何有 1 秒时间限制的真实判题
❌ 生产环境
```

**最后一句：真想通过判题，写 `std::sort`。这个仓库是拿来笑的，不是拿来用的。**

## 许可

MIT，见仓库根目录 [LICENSE](../LICENSE)。
