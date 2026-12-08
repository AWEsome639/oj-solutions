// UOJ #533 【IOI2019】排列鞋子
//
// 接口核实（本机 curl，未开浏览器、未提交）：
//   /download/problem/533/attachment.zip      -> HTTP 404  ⇒ 无附件、无 shoes.h、无 grader.cpp
//   提交表单 source_code_form_group('answer_answer','源文件', C++03..C++20/C/Py/Java/Pascal)
//                                            -> 单一「源文件」+ 标准 IO 题面 ⇒ 标准 IO 提交
//   题面含「输入格式/输出格式/样例」三段；限制：n<=1e5, 1<=|S_i|<=n, TL 1s, ML 1GB
// 因此按标准 IO 写 main（与本地既有 #514/#540/#532 一致）。
// 同时保留 IOI 官方签名 count_swaps(vector<int>)；若日后确认是函数式提交，
// 用 -DSHOES_NO_MAIN 编译即可剥掉 main、直接与 grader 链接（本机无附件可验）。
//
// 编译：g++ -std=c++14 -O2 -Wall -Wextra -o uoj-533 uoj-533.cpp
// 运行：./uoj-533 < input
#include <cstdio>
#include <cstddef>
#include <vector>

typedef std::size_t sz_t;

namespace {

struct Fenwick {
    int n;
    std::vector<int> t;
    explicit Fenwick(int n_) : n(n_), t(static_cast<sz_t>(n_) + 1, 0) {}
    void add(int i, int v) {                     // i: 1-based
        for (; i <= n; i += i & (-i)) t[static_cast<sz_t>(i)] += v;
    }
    int sum(int i) const {                       // [1..i] 存活数
        int s = 0;
        for (; i > 0; i -= i & (-i)) s += t[static_cast<sz_t>(i)];
        return s;
    }
};

}  // namespace

// |s[i]| = 大小；s[i] < 0 是左脚，s[i] > 0 是右脚。返回最少相邻对调次数。
long long count_swaps(std::vector<int> s) {
    const int m = static_cast<int>(s.size());     // m = 2n
    int maxs = 0;
    for (int i = 0; i < m; ++i) {
        int a = s[static_cast<sz_t>(i)];
        if (a < 0) a = -a;
        if (a > maxs) maxs = a;
    }

    // 每个尺码各自维护「左脚位置队列 / 右脚位置队列」，队内位置递增，只从队首弹出。
    std::vector<std::vector<int> > L(static_cast<sz_t>(maxs) + 1), R(static_cast<sz_t>(maxs) + 1);
    for (int i = 0; i < m; ++i) {
        const int v = s[static_cast<sz_t>(i)];
        if (v < 0)
            L[static_cast<sz_t>(-v)].push_back(i);
        else
            R[static_cast<sz_t>(v)].push_back(i);
    }
    std::vector<int> hl(static_cast<sz_t>(maxs) + 1, 0), hr(static_cast<sz_t>(maxs) + 1, 0);

    Fenwick bit(m);                               // 1 = 仍在序列里
    for (int i = 1; i <= m; ++i) bit.add(i, 1);
    std::vector<char> alive(static_cast<sz_t>(m), 1);

    long long ans = 0;
    int front = 0;

    // 从最终序列左端成对放置：p = 当前最靠左的存活鞋，必是下一对的第一只。
    for (int step = 0; step < m / 2; ++step) {
        while (front < m && !alive[static_cast<sz_t>(front)]) ++front;
        const int p = front;
        const int v = s[static_cast<sz_t>(p)];
        const sz_t sz = static_cast<sz_t>(v < 0 ? -v : v);   // 尺码
        const int P = p + 1;                                  // BIT 为 1-based

        int q;
        if (v < 0) {
            // p 是左脚：配同尺码最近的右脚（= 其队列队首），把它左移到 p 右邻
            q = R[sz][static_cast<sz_t>(hr[sz]++)];
            ++hl[sz];                                        // p 本身也是左脚队首，一起弹出
            const int Q = q + 1;
            ans += bit.sum(Q - 1) - bit.sum(P);              // (p,q) 之间存活数
        } else {
            // p 是右脚：这一对须以同尺码左脚打头（= 其队列队首），把它移到队首
            q = L[sz][static_cast<sz_t>(hl[sz]++)];
            ++hr[sz];                                        // p 本身也是右脚队首，一起弹出
            const int Q = q + 1;
            ans += bit.sum(Q - 1) - bit.sum(P - 1);          // [p,q) 之间存活数
        }

        alive[static_cast<sz_t>(p)] = 0;
        alive[static_cast<sz_t>(q)] = 0;
        bit.add(p + 1, -1);
        bit.add(q + 1, -1);
    }
    return ans;
}

#ifndef SHOES_NO_MAIN
int main(void) {
    int n = 0;
    if (scanf("%d", &n) != 1) return 0;
    std::vector<int> s(static_cast<sz_t>(2 * n));
    for (int i = 0; i < 2 * n; ++i)
        if (scanf("%d", &s[static_cast<sz_t>(i)]) != 1) return 0;
    printf("%lld\n", count_swaps(s));
    return 0;
}
#endif
