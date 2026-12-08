// UOJ #688 【NOIP2021】报数
// 非交互 / 无 SPJ / 非 output-only：标准输入输出单文件提交。
//
// 一个正整数 x 不能报出 <=> 存在 y|x 且 y 的十进制表示含数字 7。
// 预处理：先筛出所有 "含 7" 的数，再把它们的倍数全部标记为不可报。
// 询问：若 x 不可报输出 -1，否则输出 x 之后第一个可报的数。
// 数据范围 T<=2e5, x<=1e7，筛到 1e7+1e4 足够（1e7 之后可报数很密）。

#include <cstdio>
#include <cstddef>

namespace {

const int LIM = 10000000 + 10000;

int nxt[LIM + 2];              // nxt[i] = 大于等于 i 的第一个可报数，0 表示不存在
unsigned char valid[LIM + 1];  // 1 = 可报（能报出）
unsigned char has7[LIM + 1];   // 1 = 十进制表示含 7

const int IN_BUF = 1 << 16;
char inBuf[IN_BUF];
int inPos = 0, inLen = 0;

inline int readChar() {
    if (inPos == inLen) {
        inLen = (int)fread(inBuf, 1, IN_BUF, stdin);
        inPos = 0;
        if (inLen <= 0) return -1;
    }
    return (unsigned char)inBuf[inPos++];
}

inline int readInt() {
    int c = readChar();
    while (c != -1 && (c < '0' || c > '9')) c = readChar();
    int v = 0;
    while (c >= '0' && c <= '9') {
        v = v * 10 + (c - '0');
        c = readChar();
    }
    return v;
}

char outBuf[1 << 20];
int outLen = 0;

inline void writeInt(int v) {
    if (v < 0) {
        outBuf[outLen++] = '-';
        v = -v;
    }
    char tmp[16];
    int n = 0;
    do {
        tmp[n++] = (char)('0' + v % 10);
        v /= 10;
    } while (v > 0);
    while (n > 0) outBuf[outLen++] = tmp[--n];
    outBuf[outLen++] = '\n';
    if (outLen > (1 << 20) - 32) {
        fwrite(outBuf, 1, (std::size_t)outLen, stdout);
        outLen = 0;
    }
}

}  // namespace

int main() {
    has7[0] = 0;
    valid[0] = 0;
    for (int i = 1; i <= LIM; ++i) {
        has7[i] = (unsigned char)(has7[i / 10] || (i % 10 == 7));
        valid[i] = 1;
    }
    // 若 i 已被更小的含 7 的数整除，它的倍数也都已被覆盖，可跳过
    for (int i = 7; i <= LIM; ++i) {
        if (!has7[i] || !valid[i]) continue;
        for (int j = i; j <= LIM; j += i) valid[j] = 0;
    }
    nxt[LIM + 1] = 0;
    for (int i = LIM; i >= 1; --i) nxt[i] = valid[i] ? i : nxt[i + 1];

    int T = readInt();
    while (T-- > 0) {
        int x = readInt();
        if (x < 1 || x > LIM) {  // 题面保证 1<=x<=1e7，此处仅作保护
            writeInt(-1);
        } else if (!valid[x]) {
            writeInt(-1);
        } else {
            int y = nxt[x + 1];
            writeInt(y ? y : -1);
        }
    }
    fwrite(outBuf, 1, (std::size_t)outLen, stdout);
    return 0;
}
