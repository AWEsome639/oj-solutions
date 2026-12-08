// UOJ #830 【CSP-S 2023】密码锁
// 正确密码 p 合法 <=> 对每个记录状态 s_i，存在一次合法转动把 p 变成 s_i：
//   转一位任意非零幅度，或同时转两位相邻且幅度相同。
// 故 p 必在第一个状态的一次转动可达集内（至多 81 个），逐一验证即可。
#include <cstdio>
#include <vector>
#include <algorithm>

int main() {
    int n = 0;
    if (scanf("%d", &n) != 1) return 0;
    std::vector<std::vector<int>> st(n, std::vector<int>(5, 0));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < 5; ++j) {
            if (scanf("%d", &st[i][j]) != 1) return 0;
        }
    }

    const std::vector<int>& s0 = st[0];
    std::vector<std::vector<int>> cand;
    cand.reserve(81);

    // 仅转动一个拨圈
    for (int j = 0; j < 5; ++j) {
        for (int k = 1; k <= 9; ++k) {
            std::vector<int> p = s0;
            p[j] = (s0[j] + k) % 10;
            cand.push_back(p);
        }
    }
    // 同时转动两个相邻拨圈，幅度相同（同方向）
    for (int j = 0; j + 1 < 5; ++j) {
        for (int k = 1; k <= 9; ++k) {
            std::vector<int> p = s0;
            p[j] = (s0[j] + k) % 10;
            p[j + 1] = (s0[j + 1] + k) % 10;
            cand.push_back(p);
        }
    }
    std::sort(cand.begin(), cand.end());
    cand.erase(std::unique(cand.begin(), cand.end()), cand.end());

    int ans = 0;
    for (size_t t = 0; t < cand.size(); ++t) {
        const std::vector<int>& p = cand[t];
        bool ok = true;
        for (int i = 0; i < n && ok; ++i) {
            int cnt = 0;           // 不同的拨圈个数
            int firstPos = -1;     // 第一个不同位
            int firstDiff = 0;     // 其偏移
            bool pairOk = true;    // 两个不同位是否相邻且偏移相同
            for (int j = 0; j < 5; ++j) {
                int d = ((p[j] - st[i][j]) % 10 + 10) % 10;
                if (d == 0) continue;
                if (cnt == 0) {
                    firstPos = j;
                    firstDiff = d;
                } else if (cnt == 1) {
                    if (j != firstPos + 1 || d != firstDiff) pairOk = false;
                }
                ++cnt;
            }
            if (!(cnt == 1 || (cnt == 2 && pairOk))) ok = false;
        }
        if (ok) ++ans;
    }

    printf("%d\n", ans);
    return 0;
}
