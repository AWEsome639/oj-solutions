// UOJ #758 【IOI2022】囚徒挑战 —— 第 2 轮：m = 20（90 分档）
// 形态：IOI 函数题，只需实现 devise_strategy(N)，【不带 main】。
// 本地测试：-DLOCAL_MAIN 时自带 main（只读 stdin / argv），越界一律 abort()，不做任何 clamp。
//
// ── 不变量（与第 1 轮「纯高位前缀」的区别）────────────────────────────────
// 把 i (1..N) 写成混合进制 5 位：
//     i = d1 + 62*(d2 + 3*(d3 + 3*(d4 + 3*d5))),  d1∈[0,61], d2..d5∈[0,2]
//     权重 w1=1, w2=62, w3=186, w4=558, w5=1674；乘积 62*3^4 = 5022 >= 5001 > 5000。
// 高 4 位（d5,d4,d3,d2）仍按「高位前缀相同」逐位比较（这是第 1 轮就有的部分）；
// 低 1 位（d1，基数 62）**不再用 62 个比位态**，而是换成「区间嵌套 + 端点性质」：
//   * 若读到的是当前类的**最小/最大**元素，对方既然也在同一类里，大小关系立刻确定；
//   * 否则把类按 3 段均分（20/20/20），只是「记住对方的段号」，下一人再比；
//   * 段内再分 3 子段（6/6/6），子段内再分 2 对（2/2），最后一对相邻，必可判。
// 所以 62 的代价是 3+3+2 = 8 个态（而不是 62 个），总态数 = 3*4 + 3+3+2 = 20 => x = 20。
// 关键差异：第 1 轮的态语义是「另一袋 ∈ 某个全局集合（高位前缀类）」，
// 本轮的态语义是「另一袋在某个类的第几个 3 分点区间里」——是**区间内的相对位置**，
// 每个 3 分点都把「顶到两头就结束」这条性质吃掉一次，于是 62 只花 8 个态。
//
// ── 状态表（21 个态，x=20）──────────────────────────────────────────────
//   0       查 A，写下 d5(A)                          -> 1..3
//   1+t     查 B，d5(B) 与 t 比；相等则写下 d4(B)      -> 4..6
//   4+u     查 A，d4(A) 与 u 比；相等则写下 d3(A)      -> 7..9
//   7+v     查 B，d3(B) 与 v 比；相等则写下 d2(B)      -> 10..12
//   10+w    查 A，d2(A) 与 w 比；若四位全等则看 d1(A)：
//              d1(A)=0 -> A 是类最小 -> -1；d1(A)=61 -> A 是类最大 -> -2；
//              否则写下 A 的段号 (d1-1)/20                 -> 13..15
//   13+sA   查 B，d1(B)=0 -> -2；=61 -> -1；段号不同 -> 判定；
//              同段内 pos=(d1-1)%20：pos=0 -> -2；pos=19 -> -1；
//              否则写下子段号 (pos-1)/6                     -> 16..18
//   16+qB   查 A，pos=(d1-1)%20：pos=0 -> -1；pos=19 -> -2；子段号不同 -> 判定；
//              同子段内 r=(pos-1)%6：r=0 -> -1；r=5 -> -2；
//              否则写下对号 (r-1)/2                         -> 19..20
//   19+pA   查 B，r=(pos-1)%6：r=0 -> -2；r=5 -> -1；对号不同 -> 判定；
//              同一对内 (r-1)%2==0 -> -2，否则 -> -1（相邻两数必分胜负）
//
// 语义提醒（易读错）：-1 = A 少（a<b），-2 = B 少（a>b）；s[i][j] 的 j 是硬币数不是状态号。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <climits>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

// i = d1 + 62*(d2 + 3*(d3 + 3*(d4 + 3*d5)))
static const int W2 = 62, W3 = 186, W4 = 558, W5 = 1674;   // d2..d5 的权重
static int dig1(int v) { return v % 62; }                  // d1
static int dig3(int v, int w) { return (v / w) % 3; }      // d2..d5

vector<vector<int>> devise_strategy(int N) {
    const int S = 21;                                    // 21 个态 => x = S-1 = 20
    vector<vector<int>> s(S, vector<int>(N + 1, 0));

    // 0：查 A，写 d5(A) -> 1..3
    s[0][0] = 0;
    for (int j = 1; j <= N; j++) s[0][j] = 1 + dig3(j, W5);

    // 1..3：查 B，比 d5(B) 与 1+t 记录；相等写 d4(B) -> 4..6
    for (int t = 0; t < 3; t++) {
        int q = 1 + t;
        s[q][0] = 1;
        for (int j = 1; j <= N; j++) {
            int d = dig3(j, W5);
            if (d > t) s[q][j] = -1;                       // b 的高位大 => a < b => A 少
            else if (d < t) s[q][j] = -2;
            else s[q][j] = 4 + dig3(j, W4);
        }
    }
    // 4..6：查 A，比 d4(A) 与 4+u 记录；相等写 d3(A) -> 7..9
    for (int u = 0; u < 3; u++) {
        int q = 4 + u;
        s[q][0] = 0;
        for (int j = 1; j <= N; j++) {
            int d = dig3(j, W4);
            if (d > u) s[q][j] = -2;                       // a 的高位大 => a > b => B 少
            else if (d < u) s[q][j] = -1;
            else s[q][j] = 7 + dig3(j, W3);
        }
    }
    // 7..9：查 B，比 d3(B) 与 7+v 记录；相等写 d2(B) -> 10..12
    for (int v = 0; v < 3; v++) {
        int q = 7 + v;
        s[q][0] = 1;
        for (int j = 1; j <= N; j++) {
            int d = dig3(j, W3);
            if (d > v) s[q][j] = -1;
            else if (d < v) s[q][j] = -2;
            else s[q][j] = 10 + dig3(j, W2);
        }
    }
    // 10..12：查 A，比 d2(A) 与 10+w 记录；相等则进入 d1(A) 的端点/段号判断
    for (int w = 0; w < 3; w++) {
        int q = 10 + w;
        s[q][0] = 0;
        for (int j = 1; j <= N; j++) {
            int d = dig3(j, W2);
            if (d > w) s[q][j] = -2;
            else if (d < w) s[q][j] = -1;
            else {
                int a1 = dig1(j);
                if (a1 == 0) s[q][j] = -1;                 // A 是本类最小 => a<b
                else if (a1 == 61) s[q][j] = -2;           // A 是本类最大 => a>b
                else s[q][j] = 13 + (a1 - 1) / 20;         // 3 段：1..20/21..40/41..60
            }
        }
    }
    // 13..15：查 B，按 A 的段号 sA 分割 d1(B)
    for (int sa = 0; sa < 3; sa++) {
        int q = 13 + sa;
        s[q][0] = 1;
        for (int j = 1; j <= N; j++) {
            int b1 = dig1(j);
            if (b1 == 0) s[q][j] = -2;                     // B 是本类最小 => b<a
            else if (b1 == 61) s[q][j] = -1;               // B 是本类最大 => b>a
            else {
                int sb = (b1 - 1) / 20;
                if (sb < sa) s[q][j] = -2;
                else if (sb > sa) s[q][j] = -1;
                else {
                    int p = (b1 - 1) % 20;
                    if (p == 0) s[q][j] = -2;              // B 是段首 => b<a
                    else if (p == 19) s[q][j] = -1;        // B 是段尾 => b>a
                    else s[q][j] = 16 + (p - 1) / 6;       // 3 子段：6/6/6
                }
            }
        }
    }
    // 16..18：查 A，按 B 的子段号 qB 分割 d1(A)
    for (int qb = 0; qb < 3; qb++) {
        int q = 16 + qb;
        s[q][0] = 0;
        for (int j = 1; j <= N; j++) {
            int a1 = dig1(j);
            int p = (a1 - 1) % 20;                         // a1=0 时 C++ 给 -1（该格不可达）
            if (a1 == 0 || p == 0) s[q][j] = -1;           // A 是段首（a1=0 分支不可达）
            else if (a1 == 61 || p == 19) s[q][j] = -2;
            else {
                int qa = (p - 1) / 6;
                if (qa < qb) s[q][j] = -1;
                else if (qa > qb) s[q][j] = -2;
                else {
                    int r = (p - 1) % 6;
                    if (r == 0) s[q][j] = -1;              // A 是子段首
                    else if (r == 5) s[q][j] = -2;         // A 是子段尾
                    else s[q][j] = 19 + (r - 1) / 2;       // 2 对：2/2
                }
            }
        }
    }
    // 19..20：查 B，按 A 的对号 pA 分割 d1(B)；相邻两数必分胜负
    for (int pa = 0; pa < 2; pa++) {
        int q = 19 + pa;
        s[q][0] = 1;
        for (int j = 1; j <= N; j++) {
            int b1 = dig1(j);
            int p = (b1 - 1) % 20;
            if (b1 == 0 || p == 0) s[q][j] = -2;           // B 是段首
            else if (b1 == 61 || p == 19) s[q][j] = -1;    // B 是段尾
            else {
                int r = (p - 1) % 6;
                if (r == 0) s[q][j] = -2;                  // B 是子段首
                else if (r == 5) s[q][j] = -1;             // B 是子段尾
                else {
                    int pb = (r - 1) / 2;
                    if (pb < pa) s[q][j] = -2;
                    else if (pb > pa) s[q][j] = -1;
                    else s[q][j] = ((r - 1) % 2 == 0) ? -2 : -1;   // 同一对相邻
                }
            }
        }
    }
    return s;                                              // 长度 21 => x = 20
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
