#include <bits/stdc++.h>
using namespace std;
class FastScanner {
    static const int SZ = 1 << 16;
    char buf[SZ];
    int idx, size;
    char getChar() {
        if (idx >= size) {
            size = (int)fread(buf, 1, SZ, stdin);
            idx = 0;
            if (size <= 0) return 0;
        }
        return buf[idx++];
    }
public:
    int nextInt() {
        char c;
        do { c = getChar(); } while (c && (c < '0' || c > '9'));
        int x = 0;
        while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = getChar(); }
        return x;
    }
};
class FastOutput {
    static const int SZ = 1 << 16;
    char buf[SZ];
    int idx;
public:
    FastOutput() : idx(0) {}
    ~FastOutput() { flush(); }
    void flush() { if (idx) { fwrite(buf, 1, idx, stdout); idx = 0; } }
    void putChar(char c) { if (idx == SZ) flush(); buf[idx++] = c; }
    void writeLongLong(long long x) {
        if (x == 0) { putChar('0'); putChar('\n'); return; }
        char s[24]; int n = 0;
        while (x > 0) { s[n++] = char('0' + x % 10); x /= 10; }
        while (n--) putChar(s[n]);
        putChar('\n');
    }
};
int main() {
    static FastScanner fs;
    int N = fs.nextInt();
    int K = fs.nextInt();
    if (N <= 0) return 0;
    vector<int> freq(N, 0);
    for (int i = 0; i < K; i++) {
        int x = fs.nextInt(); // 1 <= x < N by the constraints
        freq[x]++;
    }
    // seq[i] = number of calls whose jump divides i; every call also hits i = 0.
    vector<int> seq(N, 0);
    for (int x = 1; x < N; x++) {
        if (freq[x] == 0) continue;
        int f = freq[x];
        for (int i = 0; i < N; i += x) seq[i] += f;
    }
    // prefix[i] = seq[0] + ... + seq[i-1]
    vector<long long> prefix(N + 1, 0);
    for (int i = 0; i < N; i++) prefix[i + 1] = prefix[i] + seq[i];
    int Q = fs.nextInt();
    static FastOutput fo;
    for (int qi = 0; qi < Q; qi++) {
        int L = fs.nextInt(), R = fs.nextInt();
        fo.writeLongLong(prefix[R + 1] - prefix[L]);
    }
    fo.flush();
    return 0;
}
