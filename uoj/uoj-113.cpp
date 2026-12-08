// UOJ #113. 【UER #2】手机的生产
// 输入: n, 以及 n-1 个 "&&"/"||"；输出: 手机总数 mod 998244353
// 结论: 按 || 切分成 m 个 && 连通段, 段长 a_1..a_m,
//       answer = 1 + a_1 + a_1*a_2 + ... + a_1*...*a_m
#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    const long long MOD = 998244353;

    long long n = 0;
    if (!(std::cin >> n)) return 0;

    long long pref = 1;   // a_1 * ... * a_{i}
    long long ans = 1;    // 1 + sum of prefix products
    long long run = 1;    // 当前 && 段的长度

    for (long long i = 0; i + 1 < n; ++i) {
        std::string op;
        std::cin >> op;
        if (op == "&&") {
            ++run;
        } else {                       // "||" 结束当前段
            pref = pref % MOD * (run % MOD) % MOD;
            ans  = (ans + pref) % MOD;
            run  = 1;
        }
    }

    // 最后一段
    pref = pref % MOD * (run % MOD) % MOD;
    ans  = (ans + pref) % MOD;

    std::cout << ans % MOD << '\n';
    return 0;
}
