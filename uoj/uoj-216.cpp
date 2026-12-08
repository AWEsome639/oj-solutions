// UOJ #216. 【UNR #1】Jakarta Skyscrapers
// 标准 IO，必须带 main。
//
// 模型：初始已知编号集合 S={a,b}；一次操作取 i>j 且 i,j 都已知，令 i-j 也已知。
// 不变式：所有已知数都是 g=gcd(a,b) 的倍数，且 <= max(a,b)。
// 反过来，Euclid 减法链可造出 g，再由 g 与 max(a,b) 可造出 [1,max(a,b)] 中每个 g 的倍数。
// 故 -1 当且仅当 c > max(a,b) 或 g ∤ c。
//
// 构造（<=400 次）：
//   核心原语 subQ(X,Y,q) = X - q*Y（0<q*Y<X），用「倍增 + 二进制分解」在 O(log q) 次操作内完成：
//     D_i = X - 2^i*Y,  P_i = 2^i*Y = X - D_i  （每级 2 次操作）
//     然后按 q 的二进制位从高到低逐位减 P_i 得到 X - q*Y。
//   阶段 1：对 (X,Y)=主对反复求 X mod Y，得到 g。Σ log2(q_i) ≤ log2(max/g)，总代价 O(log) 。
//   阶段 2：以 M=max(a,b)、Y=g、q=(M-c)/g 调一次 subQ，得 M - (M-c) = c。
#include <cstdio>
#include <cstdint>
#include <vector>
#include <unordered_set>

typedef std::uint64_t u64;

static std::unordered_set<u64> known;
static std::vector<std::pair<u64, u64> > ops;

// 前置条件：x>y>0，x,y 均已知。返回 x-y；若该值尚不知道才记录一次操作。
static u64 doSub(u64 x, u64 y) {
    u64 d = x - y;
    if (known.find(d) == known.end()) {
        ops.push_back(std::make_pair(x, y));
        known.insert(d);
    }
    return d;
}

// 前置条件：X,Y 已知，X>Y>0，q>=1，且 q*Y < X（保证所有中间值为正）。
// 返回 X - q*Y。
static u64 subtractQ(u64 X, u64 Y, u64 q) {
    int nb = 0;
    for (u64 t = q; t != 0; t >>= 1) nb++;

    std::vector<u64> P;          // P[i] = 2^i * Y
    P.reserve((size_t)nb);
    P.push_back(Y);              // i = 0
    if (nb >= 2) {
        u64 v = doSub(X, Y);     // X - Y
        u64 D = doSub(v, Y);     // D_1 = X - 2Y
        for (int i = 1; i < nb; i++) {
            u64 Pi = doSub(X, D);          // P_i = 2^i * Y = X - D_i
            P.push_back(Pi);
            if (i + 1 < nb) D = doSub(D, Pi);  // D_{i+1} = X - 2^{i+1} Y
        }
    }
    u64 T = X;
    for (int i = nb - 1; i >= 0; i--) {
        if ((q >> i) & 1ULL) T = doSub(T, P[i]);
    }
    return T;
}

int main() {
    u64 a = 0, b = 0, c = 0;
    if (std::scanf("%llu %llu %llu", (unsigned long long *)&a,
                   (unsigned long long *)&b,
                   (unsigned long long *)&c) != 3) return 0;

    u64 mn = a < b ? a : b;
    u64 mx = a < b ? b : a;

    // g = gcd(a,b)（先算出来用于判 -1；构造时再用操作链把它做出来）
    u64 g0, x0 = mx, y0 = mn;
    while (y0 != 0) { u64 t = x0 % y0; x0 = y0; y0 = t; }
    g0 = x0;

    if (c > mx || c % g0 != 0) {
        std::printf("-1\n");
        return 0;
    }
    if (c == a || c == b) {
        std::printf("0\n");
        return 0;
    }

    known.clear();
    ops.clear();
    known.insert(a);
    known.insert(b);

    // 阶段 1：用操作造出 g
    u64 X = mx, Y = mn;
    while (Y != 0 && X % Y != 0) {
        u64 q = X / Y;
        u64 r = subtractQ(X, Y, q);   // r = X mod Y, 1 <= r < Y
        X = Y;
        Y = r;
    }
    // 此时 Y | X，g = Y（Y 必然已知）
    u64 g = Y;

    // 阶段 2：从 g 造出 c = C*g，方法：M - (A-C)*g = C*g，其中 M=max(a,b), A=M/g
    if (c != g) {
        u64 A = mx / g;      // mx = A*g
        u64 C = c / g;       // c  = C*g
        u64 d = A - C;       // 1 <= d （因 c != mx）
        if (d != 0) {
            (void)subtractQ(mx, g, d);   // 结果即 c，已插入 known
        }
    }

    std::printf("%d\n", (int)ops.size());
    for (size_t i = 0; i < ops.size(); i++) {
        std::printf("%llu %llu\n", (unsigned long long)ops[i].first,
                    (unsigned long long)ops[i].second);
    }
    return 0;
}
