// LOJ #10182 「一本通 5.5 练习 3」理想的正方形（HAOI 2007）
// 求 a*b 矩阵中所有 n*n 子阵的 (最大值 - 最小值) 的最小值。
// 两遍单调队列：先按行求出每行每个长度 n 窗口的 max/min，
// 再按列对这两组值做长度 n 的滑动窗口，即得每个 n*n 子阵的 max/min。
// 复杂度 O(a*b)，内存 O(a*(b-n+1))。
#include <cstdio>
#include <vector>

namespace {

const int BUFSIZE = 1 << 20;
char inbuf[BUFSIZE];
int inlen = 0, inpos = 0;

// 读一个整数（题面保证非负，这里兼容负号）；到达输入末尾返回 -1。
int nextInt() {
    for (;;) {
        if (inpos == inlen) {
            inlen = (int)fread(inbuf, 1, BUFSIZE, stdin);
            inpos = 0;
            if (inlen <= 0) return -1;
        }
        if ((unsigned char)inbuf[inpos] > ' ') break;
        ++inpos;
    }
    int sign = 1;
    if (inbuf[inpos] == '-') {
        sign = -1;
        ++inpos;
    }
    int value = 0;
    for (;;) {
        if (inpos == inlen) {
            inlen = (int)fread(inbuf, 1, BUFSIZE, stdin);
            inpos = 0;
            if (inlen <= 0) break;
        }
        char ch = inbuf[inpos];
        if (ch < '0' || ch > '9') {
            ++inpos;
            break;
        }
        value = value * 10 + (ch - '0');
        ++inpos;
    }
    return sign * value;
}

}  // namespace

int main() {
    int a = nextInt();
    if (a < 0) return 0;
    int b = nextInt();
    int n = nextInt();
    if (b < 0 || n < 0) return 0;
    if (n > a || n > b) return 0;  // 题面保证 n <= a, n <= b；此处仅防御非法输入

    const int w = b - n + 1;  // 每行长度为 n 的窗口个数
    const size_t stride = (size_t)w;

    // rowMax[i*w+c] / rowMin[i*w+c]：第 i 行第 c 个长度 n 窗口的最大/最小值。
    std::vector<int> rowMax((size_t)a * (size_t)w);
    std::vector<int> rowMin((size_t)a * (size_t)w);
    std::vector<int> line((size_t)b);
    std::vector<int> mono((size_t)b);  // 单调队列（存下标）

    for (int i = 0; i < a; ++i) {
        for (int j = 0; j < b; ++j) line[j] = nextInt();

        int head = 0, tail = 0;
        for (int j = 0; j < b; ++j) {
            while (tail > head && line[mono[tail - 1]] <= line[j]) --tail;
            mono[tail++] = j;
            if (mono[head] < j - n + 1) ++head;
            if (j >= n - 1) rowMax[(size_t)i * stride + (size_t)(j - n + 1)] = line[mono[head]];
        }

        head = tail = 0;
        for (int j = 0; j < b; ++j) {
            while (tail > head && line[mono[tail - 1]] >= line[j]) --tail;
            mono[tail++] = j;
            if (mono[head] < j - n + 1) ++head;
            if (j >= n - 1) rowMin[(size_t)i * stride + (size_t)(j - n + 1)] = line[mono[head]];
        }
    }

    // 按列做第二次滑动窗口：对固定的列起点 c，纵向滑 n 行。
    std::vector<int> dqMax((size_t)a), dqMin((size_t)a);
    int best = 2147483647;  // 至少存在一个 n*n 子阵，必然被更新
    for (int c = 0; c < w; ++c) {
        int hMax = 0, tMax = 0, hMin = 0, tMin = 0;
        for (int i = 0; i < a; ++i) {
            int vMax = rowMax[(size_t)i * stride + (size_t)c];
            int vMin = rowMin[(size_t)i * stride + (size_t)c];

            while (tMax > hMax && rowMax[(size_t)dqMax[tMax - 1] * stride + (size_t)c] <= vMax) --tMax;
            dqMax[tMax++] = i;
            if (dqMax[hMax] < i - n + 1) ++hMax;

            while (tMin > hMin && rowMin[(size_t)dqMin[tMin - 1] * stride + (size_t)c] >= vMin) --tMin;
            dqMin[tMin++] = i;
            if (dqMin[hMin] < i - n + 1) ++hMin;

            if (i >= n - 1) {
                int diff = rowMax[(size_t)dqMax[hMax] * stride + (size_t)c] -
                           rowMin[(size_t)dqMin[hMin] * stride + (size_t)c];
                if (diff < best) best = diff;
            }
        }
    }

    printf("%d\n", best);
    return 0;
}
