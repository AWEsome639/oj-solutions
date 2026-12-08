// LOJ #10054 「一本通 2.3 练习 3」Secret Message 秘密信息
// 原题：USACO 2008 Dec. Gold
// 题意：N 条二进制信息、M 条密码。对每条密码求有多少条信息与它“匹配”：
//       匹配 = 两者相同前缀长度达到 min(len(info), len(pwd))。
// 做法：把所有信息插入 Trie，每个结点维护
//         pass[u] = 经过 u 的信息条数（即以 u 的路径为前缀的信息条数，含在 u 结束的）
//         end[u]  = 恰好在 u 结束的信息条数
//       对密码沿 Trie 走：
//         · 走过的每个非终点结点 u：累加 end[u]（信息更短，是密码前缀）
//         · 若走完全程：答案再加 pass[终点]（覆盖“信息更长”“恰好相等”两类）
//         · 若中途走断：答案即为沿途已累加的 end 之和
// 复杂度 O(sumB + sumC)，约 5e5 次结点访问。
#include <cstdio>

namespace {

const int MAXNODE = 500005;  // sum B_i <= 500000，故结点数 <= 500001

int child[MAXNODE][2];
int passCnt[MAXNODE];
int endCnt[MAXNODE];
int nodeCnt;

inline int newNode() {
    ++nodeCnt;
    child[nodeCnt][0] = 0;
    child[nodeCnt][1] = 0;
    passCnt[nodeCnt] = 0;
    endCnt[nodeCnt] = 0;
    return nodeCnt;
}

const int IN_BUF = 1 << 22;  // 4 MiB，总输入约 1 MiB 量级
char inBuf[IN_BUF];
int inLen = 0;
int inPos = 0;

inline int readChar() {
    if (inPos == inLen) {
        inLen = (int)fread(inBuf, 1, IN_BUF, stdin);
        inPos = 0;
        if (inLen <= 0) return -1;
    }
    return (unsigned char)inBuf[inPos++];
}

// 读非负整数（输入无负数）
inline int readInt() {
    int c = readChar();
    while (c != -1 && (c < '0' || c > '9')) c = readChar();
    if (c == -1) return -1;
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = readChar();
    }
    return x;
}

// 读一个二进制位：跳过所有非 0/1 字符，因此
// “0 1 0”与“010”两种题面写法都能正确解析。
inline int readBit() {
    int c = readChar();
    while (c != -1 && c != '0' && c != '1') c = readChar();
    return (c == '1') ? 1 : 0;
}

const int OUT_BUF = 1 << 20;
char outBuf[OUT_BUF];
int outLen = 0;
bool firstOut = true;

inline void putCharOut(char ch) {
    if (outLen == OUT_BUF) {
        fwrite(outBuf, 1, outLen, stdout);
        outLen = 0;
    }
    outBuf[outLen++] = ch;
}

inline void outFlush() {
    if (outLen > 0) {
        fwrite(outBuf, 1, outLen, stdout);
        outLen = 0;
    }
}

// 换行只作分隔符、不作行尾终止符：输出与样例逐字节一致
inline void writeInt(int x) {
    if (!firstOut) putCharOut('\n');
    firstOut = false;
    if (x == 0) {
        putCharOut('0');
        return;
    }
    char tmp[16];
    int t = 0;
    while (x > 0) {
        tmp[t++] = (char)('0' + x % 10);
        x /= 10;
    }
    while (t > 0) putCharOut(tmp[--t]);
}

}  // namespace

int main() {
    int n = readInt();
    int m = readInt();
    if (n < 0 || m < 0) return 0;  // 空输入保护

    // 0 号结点即根，初始化
    child[0][0] = child[0][1] = 0;
    passCnt[0] = endCnt[0] = 0;
    nodeCnt = 0;

    for (int i = 0; i < n; ++i) {
        int b = readInt();
        if (b < 0) return 0;
        int cur = 0;
        ++passCnt[0];
        for (int j = 0; j < b; ++j) {
            int bit = readBit();
            if (child[cur][bit] == 0) child[cur][bit] = newNode();
            cur = child[cur][bit];
            ++passCnt[cur];
        }
        ++endCnt[cur];
    }

    for (int q = 0; q < m; ++q) {
        int c = readInt();
        if (c < 0) break;
        int cur = 0;
        int ans = 0;
        bool alive = true;
        // 空信息串是任何非空密码的前缀；空密码时由末尾的 passCnt[0] 统一覆盖，
        // 避免与 passCnt[0] 重复计数。
        if (c > 0) ans = endCnt[0];
        for (int j = 0; j < c; ++j) {
            int bit = readBit();
            if (!alive) continue;  // 已走断，仍需把剩余位读完
            int nxt = child[cur][bit];
            if (nxt == 0) {
                alive = false;
                continue;
            }
            cur = nxt;
            if (j != c - 1) ans += endCnt[cur];  // 非终点结点：信息在此结束
        }
        if (alive) ans += passCnt[cur];  // 走完全程：含更长/相等的所有信息
        writeInt(ans);
    }
    outFlush();
    return 0;
}
