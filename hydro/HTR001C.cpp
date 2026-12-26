#include <bits/stdc++.h>
using namespace std;
static const int LENGTH = 1 << 20;
static char buffer_[LENGTH];
static char *ptr_ = buffer_, *end_ = buffer_;
static inline int nextChar() {
    if (ptr_ == end_) {
        end_ = buffer_ + fread(buffer_, 1, LENGTH, stdin);
        ptr_ = buffer_;
        if (ptr_ == end_) return EOF;
    }
    return (unsigned char)*ptr_++;
}
static inline bool nextInt(int &x) {
    int c = nextChar();
    while ((c < '0' || c > '9') && c != '-') { if (c == EOF) return false; c = nextChar(); }
    int neg = 0;
    if (c == '-') { neg = 1; c = nextChar(); }
    x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = nextChar(); }
    if (neg) x = -x;
    return true;
}
int main() {
    int T, n;
    nextInt(T);
    static int ps[2000005];
    const int BIAS = 1000000, RANGE = 2000000;
    string out;
    while (T--) {
        nextInt(n);
        fill(ps, ps + RANGE + 1, 0);
        for (int i = 0; i < n; i++) {
            int x, y;
            nextInt(x); nextInt(y);
            if (y < 0) y = -y;
            int idx = x + BIAS;
            if (y > ps[idx]) ps[idx] = y;
        }
        int low = 0, high = RANGE;
        long long D = 0;
        while (low < high) {
            long long cand = 1LL * (high - low) * min(ps[low], ps[high]);
            if (cand > D) D = cand;
            if (ps[low] <= ps[high]) low++;
            else high--;
        }
        out += to_string(D);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
