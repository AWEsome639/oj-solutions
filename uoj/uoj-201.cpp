// UOJ #201 【CTSC2016】单调上升路径
// 做法：把 K_N 的边做 1-因子分解（round-robin），第 k 轮（0..N-2）是一个完美匹配，
// 给第 k 轮的 N/2 条边依次赋权 k*N/2+1 .. (k+1)*N/2。
// 由于同轮内边两两不共端点，任何单调上升路径不可能连续使用同轮的两条边；
// 而权值随轮号递增，路径只能按轮号递增前进 => 每轮至多用 1 条边 => 长度 <= N-1。
// 另一方向（探路人交换论证）任何赋值都存在长度 >= N-1 的单调上升路径 =>
// 最优 B = N-1，本构造达到 A = N-1，满分。
#include <cstdio>
#include <string>
#include <vector>

namespace {
void appendInt(std::string &s, int v) {
    char buf[12];
    int n = 0;
    if (v == 0) buf[n++] = '0';
    while (v > 0) { buf[n++] = static_cast<char>('0' + v % 10); v /= 10; }
    while (n > 0) s.push_back(buf[--n]);
}
}  // namespace

int main() {
    int N = 0;
    if (scanf("%d", &N) != 1) return 0;
    if (N < 2) return 0;
    const int M = N - 1;        // M 为奇数：编号 0..M-1 轮转，M 号点固定不动
    const int half = N >> 1;    // 每轮 N/2 条边
    std::vector<int> w(static_cast<size_t>(N) * N, 0);
    int cnt = 0;
    for (int k = 0; k < M; ++k) {
        w[static_cast<size_t>(M) * N + k] = ++cnt;   // (M,k)
        w[static_cast<size_t>(k) * N + M] = cnt;
        for (int i = 1; i < half; ++i) {
            int a = (k + i) % M;
            int b = ((k - i) % M + M) % M;
            w[static_cast<size_t>(a) * N + b] = ++cnt;
            w[static_cast<size_t>(b) * N + a] = cnt;
        }
    }
    std::string out;
    out.reserve(static_cast<size_t>(N) * N * 7);
    for (int i = 0; i + 1 < N; ++i)
        for (int j = i + 1; j < N; ++j) {
            appendInt(out, w[static_cast<size_t>(i) * N + j]);
            out.push_back('\n');
        }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
