// LOJ 10110 「一本通 3.7 练习 4」太鼓达人 (BZOJ 3033)
// de Bruijn 序列：答案为 M = 2^K；在 K-1 位点构成的 de Bruijn 图上做
// Hierholzer 欧拉回路，每次优先走标号 0 的边，得到回路后旋转到以 K 个 0 开头
// 即为字典序最小的方案。
#include <cstdio>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

static int K, M, mask_;
static bool used_[1 << 11][2];
static vector<int> lab;

static void dfs(int u) {
    for (int b = 0; b < 2; b++) {
        if (!used_[u][b]) {
            used_[u][b] = true;
            int v = ((u << 1) | b) & mask_;
            dfs(v);
            lab.push_back(b);
        }
    }
}

int main() {
    if (scanf("%d", &K) != 1) return 0;
    M = 1 << K;
    mask_ = (1 << (K - 1)) - 1;
    dfs(0);
    reverse(lab.begin(), lab.end());  // 欧拉回路（按边标号顺序）

    int start = 0;
    for (int i = 0; i < M; i++) {
        bool allZero = true;
        for (int j = 0; j < K; j++)
            if (lab[(i + j) % M] != 0) { allZero = false; break; }
        if (allZero) { start = i; break; }
    }

    string s;
    s.reserve(M + 1);
    for (int i = 0; i < M; i++) s.push_back(char('0' + lab[(start + i) % M]));
    printf("%d %s\n", M, s.c_str());
    return 0;
}
