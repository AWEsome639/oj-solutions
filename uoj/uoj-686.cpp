// UOJ #686 【CSP-S 2021】回文
// 标准 I/O；答案唯一要求「字典序最小」，故普通比对判题，无需 checker/grader。
//
// 关键结论：
//  1) 所有左端弹出的下标恰为前缀 1..m（按递增序），右端弹出为后缀 2n..m+1（递减序）；
//     故「最后一次弹出」所在下标 p 满足 m=p（把末次视为左弹，字典序最优，因只剩一个元素时 L 与 R 等价）。
//  2) 于是问题等价于：A = a[1..p]，B = rev(a[p+1..2n])，从两端向中间配对合并成回文。
//     每步「前侧」取 A 头或 B 头，「后侧」取 A 尾或 B 尾，两者值必须相等。
//  3) 每步最多只有两种合法组合 {(A,A),(B,B)} 或 {(A,B),(B,A)}，两者消耗的四个元素相同、
//     剩余状态完全一致 => 优先取字典序小的（先 L 后 R）永不失解，纯贪心 O(n)。
#include <cstdio>
#include <cstring>
#include <string>

static const int MAXN = 1000005;   // 2n <= 1e6
static const int MAXV = 500005;    // n <= 5e5

static int a[MAXN];
static int partner[MAXN];
static int firstpos[MAXV];

// ---------- 快速读入 ----------
static char ibuf[1 << 16];
static int ipos = 0, ilen = 0;
static int readInt() {
    int x = 0;
    char c;
    for (;;) {
        if (ipos == ilen) { ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin); ipos = 0; if (ilen <= 0) return -1; }
        c = ibuf[ipos++];
        if (c >= '0' && c <= '9') { x = c - '0'; break; }
        if (c == '-') { /* 本题无非负以外的数 */ }
    }
    for (;;) {
        if (ipos == ilen) { ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin); ipos = 0; if (ilen <= 0) return x; }
        c = ibuf[ipos++];
        if (c < '0' || c > '9') break;
        x = x * 10 + (c - '0');
    }
    return x;
}

// 构造操作串：A = a[0..p]，B = rev(a[p+1..N-1])，B[bi] = a[N-1-bi]
// firstRight=true 表示第一次操作是 R（取 a[N-1]），否则为 L（取 a[0]）
static bool build(int N, int p, bool firstRight, std::string &s) {
    s.assign(N, '?');
    int n = N >> 1;
    int al = 0, ar = p;                 // A 区间 [al, ar]
    int lenB = N - p - 1;
    int bl = 0, br = lenB - 1;          // B 区间 [bl, br]

    if (firstRight) {
        if (bl > br || a[N - 1] != a[ar]) return false;
        s[0] = 'R'; ++bl;
    } else {
        if (al > ar || a[0] != a[ar]) return false;
        s[0] = 'L'; ++al;
    }
    --ar;                               // 末尾 a[p] 与首个元素配对，末次为左弹
    s[N - 1] = 'L';

    for (int k = 2; k <= n; ++k) {
        int pos = k - 1, posB = N - k;
        if (al < ar && a[al] == a[ar]) { s[pos] = 'L'; s[posB] = 'L'; ++al; --ar; continue; }
        if (al <= ar && bl <= br && a[al] == a[N - 1 - br]) { s[pos] = 'L'; s[posB] = 'R'; ++al; --br; continue; }
        if (bl <= br && al <= ar && a[N - 1 - bl] == a[ar]) { s[pos] = 'R'; s[posB] = 'L'; ++bl; --ar; continue; }
        if (bl < br && a[N - 1 - bl] == a[N - 1 - br]) { s[pos] = 'R'; s[posB] = 'R'; ++bl; --br; continue; }
        return false;
    }
    return al > ar && bl > br;
}

int main() {
    int T = readInt();
    if (T <= 0) return 0;
    static std::string s1, s2;
    static char obuf[1 << 16];
    (void)obuf;
    while (T--) {
        int n = readInt();
        int N = n << 1;
        for (int i = 0; i < N; ++i) a[i] = readInt();
        memset(firstpos, -1, sizeof(int) * (size_t)(n + 1));
        for (int i = 0; i < N; ++i) {
            int v = a[i];
            if (firstpos[v] < 0) firstpos[v] = i;
            else { partner[i] = firstpos[v]; partner[firstpos[v]] = i; }
        }
        bool ok = build(N, partner[0], false, s1);     // 先试首步 L（'L' < 'R'）
        if (!ok) {
            int p2 = partner[N - 1];
            ok = build(N, p2, true, s2);
            if (ok) s1.swap(s2);
        }
        if (ok) { fwrite(s1.c_str(), 1, (size_t)N, stdout); fputc('\n', stdout); }
        else fputs("-1\n", stdout);
    }
    return 0;
}
