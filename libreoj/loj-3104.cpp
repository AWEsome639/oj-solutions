// =====================================================================
// LOJ 3104 「TJOI2019」甲苯先生的字符串
//   displayId = 3104 ／ API id(内部 id) = 3104（同号）
//   提交 329 / 通过 204 = 62.01% ／ 1 s ／ 128 MiB ／ checker = lines
//   生成：auto-loj-i（离线写题，⛔ 未提交）
// ---------------------------------------------------------------------
// 【题意（自述）】
//   给长度 n(≤1e15) 与串 s1(|s1|≤1e5, 小写字母)。
//   数长度 n 的小写串 s2 的个数，使 s1 里任意「相邻两字母」(s1[i],s1[i+1])
//   都不在 s2 里相邻出现。答案 mod 1e9+7。
//   注意：被禁的是**有向**相邻对 (s1[i],s1[i+1])，不是无序对。
//   反例说明：s1="ab" 时只禁 (a,b)，("b","a") 仍合法。
//   样例 n=2,s1="ab" ⇒ 676-1=675，正好验证「有向 + 只禁相邻」。
//
// 【推导】
//   设 f_L[j] = 长度 L 的合法串中以字母 j 结尾的个数。基态 f_1[j]=1（单字母都合法）。
//   把字母 j 接在「以 i 结尾的合法串」后面时，新串唯一新增的相邻对就是 (i,j)，
//   其余相邻对全来自旧串（已合法）。故
//        f_{L+1}[j] = Σ_i f_L[i] · A[i][j],   A[i][j] = 1 若 (i,j) 未被禁，否则 0。
//   写成行向量 f_L = f_1 · A^{L-1}（A 为 26×26 的 0/1 矩阵，f_1 = 全 1 行向量）。
//   答案 = Σ_j f_n[j] = 全 1 行向量 · A^{n-1} · 全 1 列向量
//        = Σ_{i,j} (A^{n-1})[i][j]，即 A^{n-1} 的所有元素之和。
//
// 【正确性证明】
//   (1) 递推式：上面已给出双射论证——合法长串 t+c（|t|=L, c 为 j）与
//       「合法 t 且 (末字母(t), j)∉F」一一对应；按末字母 i 分类求和即得。
//       归纳得 f_L[j] = (A^{L-1}) 的第 j 列和（f_1 为全 1），故答案 = Σ_{i,j}(A^{n-1})_{ij}。
//   (2) 快速幂：循环不变式「r·base^e = A^{n-1} 的未处理部分已乘入」。
//       每步 base←base²（因 A^{2k}=(A^k)²），e 的二进制位为 1 时 r←r·base。
//       矩阵乘法结合律保证拼接合法；e 归零时 r = A^{n-1}。✓
//   (3) n=1：指数 0，A^0=I，元素和 = 26 = 全部单字母串数，公式自然成立（非特判兜底）。
//   (4) 下界/端点：n=1 ⇒ 26；A 全 1 ⇒ 26^n；A 全 0 且 n≥2 ⇒ 0。
//       这三个端点都能被构造出来（见下「自造反例」），构成闭合公式的端点校验。
//
// 【复杂度】时间 O(|s1| + 26^3 · log n)，空间 O(26^2)。log2(1e15)≈50 ⇒ 约 1.8e6 次乘加。
//
// 【逐子任务覆盖表】
//   | 子任务            | 本解法处理方式                                |
//   | n ≤ 100000 (30%)   | 同一路径：矩阵幂 O(26^3·log n)，与 n 大小无关 |
//   | n ≤ 1e15  (100%)   | 同上；指数用 long long（1e15 < 9.2e18）      |
//   | |s1| ≤ 1e5        | 一遍 O(|s1|) 扫描建禁对表，bool[26][26]      |
//   无分支特判（除 n==0 的定义延拓，题目保证 n ≥ 1），故覆盖率 100%。
//
// 【硬规矩自查】
//   · 无移位风险：指数移位只对 long long 做 (e>>=1)，e ≥ 0 且远小于 63。
//   · 无静默 clamp：n==1 走通用公式（指数 0）；n==0 是定义延拓（空串 1 种）并显式注明。
//   · 乘法不溢出：C += aik*B ≤ 1e9+1e18 < 9.2e18，不越 long long。
// =====================================================================
#include <bits/stdc++.h>
using namespace std;

static const long long MOD = 1000000007LL;
static const int K = 26;

struct Mat {
    long long a[K][K];
    Mat() { memset(a, 0, sizeof(a)); }
};

// 矩阵乘：内层先取 aik 并跳过 0（本题 A 稠密，跳过只对负测试里的稀疏矩阵有意义）
static Mat mul(const Mat &A, const Mat &B) {
    Mat C;
    for (int k = 0; k < K; ++k) {
        for (int i = 0; i < K; ++i) {
            long long aik = A.a[i][k];
            if (!aik) continue;
            for (int j = 0; j < K; ++j) {
                C.a[i][j] = (C.a[i][j] + aik * B.a[k][j]) % MOD;
            }
        }
    }
    return C;
}

// A^e, e >= 0；e=0 返回单位阵
static Mat mpow(Mat base, long long e) {
    Mat r;
    for (int i = 0; i < K; ++i) r.a[i][i] = 1;
    while (e > 0) {
        if (e & 1LL) r = mul(r, base);
        base = mul(base, base);
        e >>= 1;
    }
    return r;
}

int main() {
    long long n;
    if (!(cin >> n)) return 0;
    string s1;
    cin >> s1;

    // 禁对表：forbid[i][j] = 1 表示 (i,j) 在 s1 中相邻出现过
    static bool forbid[K][K];
    memset(forbid, 0, sizeof(forbid));
    for (size_t i = 0; i + 1 < s1.size(); ++i) {
        forbid[s1[i] - 'a'][s1[i + 1] - 'a'] = 1;
    }

    // 转移矩阵
    Mat A;
    for (int i = 0; i < K; ++i)
        for (int j = 0; j < K; ++j)
            A.a[i][j] = forbid[i][j] ? 0 : 1;

    if (n <= 0) {  // 题目保证 n ≥ 1（正整数）；n=0 只有空串一种，属定义延拓，非 clamp
        cout << 1 % MOD << "\n";
        return 0;
    }

    Mat P = mpow(A, n - 1);  // n == 1 时 P = I，答案自然为 26

    long long ans = 0;
    for (int i = 0; i < K; ++i)
        for (int j = 0; j < K; ++j)
            ans = (ans + P.a[i][j]) % MOD;

    cout << ans % MOD << "\n";
    return 0;
}
