// UOJ #663 【IOI2021】dna  —— 函数式，无 main
#include "dna.h"
#include <cassert>
#include <string>
#include <vector>

namespace {

// pre[u*3+v][i]: 前 i 个位置中 a=u, b=v 的个数（u != v 的 6 种边型）
std::vector<int> pre[9];
int n = 0;

inline int id(char c) {
    if (c == 'A') return 0;
    if (c == 'T') return 1;
    return 2;  // 'C'
}

}  // namespace

void init(std::string a, std::string b) {
    n = (int)a.size();
    assert(n <= 100000);          // 题面 n <= 1e5；超限直接 abort
    assert((int)b.size() == n);
    for (int k = 0; k < 9; k++) pre[k].assign(n + 1, 0);
    for (int i = 0; i < n; i++) {
        for (int k = 0; k < 9; k++) pre[k][i + 1] = pre[k][i];
        int u = id(a[i]), v = id(b[i]);
        if (u != v) pre[u * 3 + v][i + 1]++;
    }
}

int get_distance(int x, int y) {
    assert(0 <= x && x <= y && y < n);  // 题面保证，越界直接 abort
    long long c[3][3] = {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}};
    for (int u = 0; u < 3; u++) {
        for (int v = 0; v < 3; v++) {
            if (u != v) {
                int p = u * 3 + v;
                c[u][v] = (long long)pre[p][y + 1] - pre[p][x];
            }
        }
    }
    long long out[3] = {0, 0, 0}, in[3] = {0, 0, 0}, m = 0;
    for (int u = 0; u < 3; u++) {
        for (int v = 0; v < 3; v++) {
            if (u != v) {
                m += c[u][v];
                out[u] += c[u][v];
                in[v] += c[u][v];
            }
        }
    }
    for (int u = 0; u < 3; u++) {
        if (out[u] != in[u]) return -1;  // 多重集不同
    }
    long long t = 0;
    t += c[0][1] < c[1][0] ? c[0][1] : c[1][0];  // A<->T
    t += c[0][2] < c[2][0] ? c[0][2] : c[2][0];  // A<->C
    t += c[1][2] < c[2][1] ? c[1][2] : c[2][1];  // T<->C
    long long k = (m - 2 * t) / 3;               // 剩余 3-环个数
    return (int)(m - t - k);
}
