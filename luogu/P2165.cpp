// luogu P2165 矩形计数：圆内接矩形 <=> 两条直径，答案 C(k,2)，k 为对径点对数
#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;
int main() {
    int n;
    if (!(cin >> n)) return 0;
    vector<long long> p(static_cast<size_t>(n) + 1, 0);
    for (int i = 1; i <= n; ++i) {
        long long x;
        cin >> x;
        p[i] = p[i - 1] + x;
    }
    long long total = p[n];
    if (total % 2 != 0 || n < 4) {
        cout << 0 << '\n';
        return 0;
    }
    long long half = total / 2;
    unordered_map<long long, int> cnt;
    cnt.reserve(static_cast<size_t>(n) * 2 + 8);
    for (int i = 0; i < n; ++i) ++cnt[p[i]];
    long long k = 0;
    for (int i = 0; i < n; ++i) {
        auto it = cnt.find(p[i] + half);
        if (it != cnt.end()) k += it->second;
    }
    cout << k * (k - 1) / 2 << '\n';
    return 0;
}
