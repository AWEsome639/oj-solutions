// UOJ #758 【IOI2022】囚徒挑战
// 形态：IOI 函数题，只需实现 devise_strategy(N)，【不带 main】。
// 本地测试：g++ -DLOCAL_MAIN（main 只读 stdin，超 500 步 abort）。
//
// 构造（自己推的）：把 1..N 看成混合进制 d 位数，从最高位向最低位逐位比较。
// 不变量：进入第 p 位时，双方所有更高位相同。
// 状态 = d 个“取位态”（查 A，报出 A 的第 p 位）+ Σ r_p 个“比位态”（查 B，用 B 的第 p 位比）。
// x = d + Σ r_p - 1，其中 Π r_p ≥ N+1。对 N=5000 取 d=6, r=(4,4,4,4,4,5) => x=30。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <climits>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

static long long maxProd(int d, int S) {          // sum S 分给 d 个 >=2 的整数，最大乘积
    if (d <= 0) return 0;
    int q = S / d, r = S % d;
    if (q < 2) return -1;
    long long pr = 1;
    for (int i = 0; i < d - r; i++) { pr *= q; if (pr > 4000000000LL) return 4000000000LL; }
    for (int i = 0; i < r; i++)     { pr *= q + 1; if (pr > 4000000000LL) return 4000000000LL; }
    return pr;
}

vector<vector<int>> devise_strategy(int N) {
    int need = N + 1;                              // 1..N 都能表示
    int bd = 1, bs = 2, best = INT_MAX;
    for (int d = 1; d <= 16; d++)
        for (int S = 2 * d; S <= 240; S++)
            if (maxProd(d, S) >= need) { if (d + S < best) { best = d + S; bd = d; bs = S; } break; }
    int d = bd, S = bs;
    int q = S / d, r = S % d;
    vector<int> rad(d);
    for (int p = 0; p < d; p++) rad[p] = (p < d - r) ? q : q + 1;
    vector<int> place(d);                          // place[p] = 第 p 位权重
    place[d - 1] = 1;
    for (int p = d - 2; p >= 0; p--) place[p] = place[p + 1] * rad[p + 1];

    int tot = d;
    for (int p = 0; p < d; p++) tot += rad[p];
    vector<vector<int>> s(tot, vector<int>(N + 1, 0));
    vector<int> aAt(d);
    vector<vector<int>> cmp(d);
    int id = 0;
    for (int p = 0; p < d; p++) {
        aAt[p] = id++;
        cmp[p].resize(rad[p]);
        for (int t = 0; t < rad[p]; t++) cmp[p][t] = id++;
    }
    auto digit = [&](int v, int p) { return (v / place[p]) % rad[p]; };
    for (int p = 0; p < d; p++) {
        s[aAt[p]][0] = 0;                          // 取位态查 A
        for (int j = 1; j <= N; j++) s[aAt[p]][j] = cmp[p][digit(j, p)];
        for (int t = 0; t < rad[p]; t++) {
            int st = cmp[p][t];
            s[st][0] = 1;                          // 比位态查 B
            for (int j = 1; j <= N; j++) {
                int db = digit(j, p);
                if (db > t) s[st][j] = -1;         // b 的这一位大 => a 小 => A 小
                else if (db < t) s[st][j] = -2;    // b 的这一位小 => B 小
                else s[st][j] = (p + 1 < d) ? aAt[p + 1] : -1; // 全位相等 <=> a==b，不可达
            }
        }
    }
    return s;
}

#ifdef LOCAL_MAIN
static void runOne(const vector<vector<int>>& s, int a, int b, int& steps, int& verdict) {
    int st = 0, x = (int)s.size() - 1;
    for (steps = 1; steps <= 500; steps++) {
        int bag = s[st][0];
        if (bag != 0 && bag != 1) { fprintf(stderr, "bad bag\n"); abort(); }
        int v = bag == 0 ? a : b;
        if (v < 1 || v > (int)s[0].size() - 1) { fprintf(stderr, "bad value\n"); abort(); }
        int nxt = s[st][v];
        if (nxt < -2 || nxt > x) { fprintf(stderr, "bad cell %d\n", nxt); abort(); }
        if (nxt == -1) { verdict = 0; return; }
        if (nxt == -2) { verdict = 1; return; }
        st = nxt;
    }
    verdict = -1;
}
int main(int argc, char** argv) {
    if (argc >= 3 && string(argv[1]) == "ex") {
        int N = atoi(argv[2]);
        auto s = devise_strategy(N);
        int x = (int)s.size() - 1, maxst = 0;
        for (auto& row : s) if ((int)row.size() != N + 1) { printf("BADLEN\n"); return 1; }
        for (auto& row : s) { if (row[0] != 0 && row[0] != 1) { printf("BADBAG\n"); return 1; }
            for (int j = 1; j <= N; j++) if (row[j] < -2 || row[j] > x) { printf("BADCELL\n"); return 1; } }
        long long cnt = 0;
        for (int a = 1; a <= N; a++) for (int b = 1; b <= N; b++) {
            if (a == b) continue;
            int steps = 0, v = -1; runOne(s, a, b, steps, v);
            if (v != (a < b ? 0 : 1)) { printf("WRONG a=%d b=%d v=%d steps=%d\n", a, b, v, steps); return 1; }
            if (steps > maxst) maxst = steps;
            cnt++;
        }
        printf("N=%d x=%d pairs=%lld maxsteps=%d ALLOK\n", N, x, cnt, maxst);
        return 0;
    }
    int N; if (!(cin >> N)) return 0;
    auto s = devise_strategy(N);
    int x = (int)s.size() - 1;
    for (auto& row : s) if ((int)row.size() != N + 1) { puts("s[i] contains incorrect length"); return 0; }
    for (auto& row : s) { if (row[0] != 0 && row[0] != 1) { puts("First element of s[i] is non-binary"); return 0; }
        for (int j = 1; j <= N; j++) if (row[j] < -2 || row[j] > x) { puts("s[i][j] contains incorrect value"); return 0; } }
    string line; int a, b; vector<pair<int,int>> sc;
    while (cin >> a && a != -1) { cin >> b; sc.push_back({a, b}); }
    FILE* lg = fopen("log.txt", "w");
    for (auto& pr : sc) {
        int st = 0; string out;
        for (int step = 1; step <= 500; step++) {
            int bag = s[st][0], v = bag == 0 ? pr.first : pr.second, nxt = s[st][v];
            if (nxt == -1) { out = "A"; break; }
            if (nxt == -2) { out = "B"; break; }
            st = nxt;
            fprintf(lg, "%d ", st);
        }
        if (out.empty()) out = "X";
        printf("%s\n", out.c_str());
        fprintf(lg, "\n");
    }
    fclose(lg);
    printf("x=%d\n", x);
    return 0;
}
#endif
