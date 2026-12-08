// LOJ #10244 「一本通 6.7 练习 1」取石子游戏
// 官方题源：BeiJing 2009 WC
// 做法：Sprague-Grundy。多堆相互独立、每人一次只动一堆 => 拆分博弈，整局 SG = 各堆 SG 的异或。
//   g[0] = 0, g[x] = mex{ g[x - B[i]] | B[i] <= x }.
//   P-局面 <=> 异或和 = 0。
// 必胜时求字典序最小的第一步（堆号最小，其次取法最少）：
//   要用一次 b 把 A[i] 变成 y，使得新异或为 0，即 g[A[i]-b] == g[A[i]] ^ X。
// 复杂度 O(maxA * M + N * M)，maxA <= 1000, M <= 10。

#include <bits/stdc++.h>
using namespace std;

int main() {
    int N;
    if (!(cin >> N)) return 0;

    vector<int> A;
    A.reserve(N);
    for (int i = 0; i < N; ++i) {
        int a;
        cin >> a;
        A.push_back(a);
    }

    int M;
    cin >> M;
    vector<int> B(M);
    for (int i = 0; i < M; ++i) cin >> B[i];

    int maxA = 0;
    for (int a : A) maxA = max(maxA, a);

    // 归纳：所有可达的 SG 值都 <= M（每层最多 M 个可达值，mex 也 <= M），
    // 故 has 只需 M+1 格（下标 0..M），不需要任何截断/clamp。
    vector<int> sg(maxA + 1, 0);
    vector<char> has(M + 1, 0);
    for (int x = 1; x <= maxA; ++x) {
        for (int k = 0; k <= M; ++k) has[k] = 0;
        for (int i = 0; i < M; ++i) {
            int b = B[i];
            if (b > x) break;                 // B 递增，后面的更不行
            has[sg[x - b]] = 1;               // sg[x-b] <= M，下标安全
        }
        int g = 0;
        while (g <= M && has[g]) ++g;         // 至多 M 个可达值 => g <= M
        sg[x] = g;
    }

    int X = 0;
    for (int a : A) X ^= sg[a];

    if (X == 0) {
        cout << "NO\n";
        return 0;
    }

    // 词典序最小：堆号从小到大，取法从小到大（B 已递增）。
    for (int i = 0; i < N; ++i) {
        int need = sg[A[i]] ^ X;               // 这一步之后该堆必须变成的 SG
        for (int j = 0; j < M; ++j) {
            int b = B[j];
            if (b > A[i]) break;
            // need 可能大于 sg[A[i]]，不能剪（mex 只保证 < sg 的都能到，
            // 大于 sg 的值也可能可达）。必须逐 b 实查。
            if (sg[A[i] - b] == need) {
                cout << "YES\n";
                cout << (i + 1) << ' ' << b << "\n";
                return 0;
            }
        }
    }

    // 理论不可达：X != 0 时整体必存在一步（取 X 的最高位，选该位上为 1 的堆 i，
    // g(A[i])^X < g(A[i])，mex 保证 0..g-1 全部可达）。此处不静默修正、不冒充答案。
    cerr << "internal error: no winning move found, X = " << X << "\n";
    return 1;
}
