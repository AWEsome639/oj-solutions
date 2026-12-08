#include <cstdio>
#include <cstring>
#include <iostream>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int p, e, i, d;
    int cs = 0;
    while (cin >> p >> e >> i >> d) {
        if (p == -1 && e == -1 && i == -1 && d == -1) break;
        // 中国剩余定理（模 23/28/33 的预计算系数）
        long long t = (p * 5544LL + e * 14421LL + i * 1288LL) % 21252;
        t = (t - d) % 21252;
        if (t <= 0) t += 21252;
        cout << "Case " << ++cs << ": the next triple peak occurs in " << t << " days.\n";
    }
    return 0;
}
