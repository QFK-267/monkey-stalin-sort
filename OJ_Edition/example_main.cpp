#include <bits/stdc++.h>
using namespace std;

#include "monkey_stalin_sort_oj.cpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    auto r = monkey_stalin_sort_oj(a);
    for (size_t i = 0; i < r.size(); ++i) cout << r[i] << " \n"[i + 1 == r.size()];
}
