// LOJ 176 动理序列最值
// 维护 B_i(t) = k_i * t + b_i（t 为全局累计的 X），操作 1 只推进 t（O(1)），
// 操作 3 反解 b_i = b - k_i * t；操作 2 直接扫描区间用 nth_element 取第 Y 大。
// 注：复杂度 O(len) / 询问，仅适合小数据（本题正解需可动态维护 k 大的线段树）。
#include <cstdio>
#include <cstring>
#include <cmath>
#include <cstdlib>
#include <vector>
#include <string>
#include <algorithm>
#include <map>
#include <set>
#include <queue>
#include <iostream>
using namespace std;
typedef long long ll;

int main() {
    int n, q;
    if (scanf("%d %d", &n, &q) != 2) return 0;
    vector<ll> K(n + 1), B(n + 1);
    for (int i = 1; i <= n; i++) scanf("%lld", &K[i]);
    for (int i = 1; i <= n; i++) scanf("%lld", &B[i]);
    ll t = 0;
    vector<ll> buf;
    for (int qi = 0; qi < q; qi++) {
        int op;
        scanf("%d", &op);
        if (op == 1) {
            ll X;
            scanf("%lld", &X);
            t += X;
        } else if (op == 2) {
            int L, R, Y;
            scanf("%d %d %d", &L, &R, &Y);
            buf.clear();
            for (int i = L; i <= R; i++) buf.push_back(K[i] * t + B[i]);
            nth_element(buf.begin(), buf.begin() + (Y - 1), buf.end(), greater<ll>());
            printf("%lld\n", buf[Y - 1]);
        } else {
            int i;
            ll k, b;
            scanf("%d %lld %lld", &i, &k, &b);
            K[i] = k;
            B[i] = b - k * t;  // 使当前时刻值恰为 b
        }
    }
    return 0;
}
