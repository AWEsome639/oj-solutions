// LOJ #10032  LOJ #2653submittable:false
// LOJ #2653 POI2007 R2 Ridges and Valleys
//
// n*n n<=10008
//
//    =>
//             =>
//
//
//
//  8  flood fill
//        /
//  O(n^2) O(n^2) 9 MB 32 MB

#include <cstdio>
#include <cstring>

namespace {

const int MAXN = 1000;
const int MAXV = MAXN * MAXN;   // 1,000,000

int  g[MAXV];          //
unsigned char seen[MAXV];  // 0 =  memset
int  que[MAXV];        // flood fill

// 64 KB  11 MB
class FastIn {
public:
    FastIn() : pos_(0), len_(0) {}

    bool nextInt(int &out) {
        int c = getByte();
        while (c >= 0 && c <= ' ') c = getByte();
        if (c < 0) return false;
        bool neg = false;
        if (c == '-') {
            neg = true;
            c = getByte();
            if (c < 0) return false;
        }
        long long v = 0;
        while (c >= '0' && c <= '9') {
            v = v * 10 + (c - '0');
            c = getByte();
        }
        out = static_cast<int>(neg ? -v : v);
        return true;
    }

private:
    int getByte() {
        if (pos_ == len_) {
            len_ = static_cast<int>(std::fread(buf_, 1, sizeof buf_, stdin));
            pos_ = 0;
            if (len_ <= 0) { len_ = 0; return -1; }
        }
        return static_cast<int>(buf_[pos_++]);
    }

    unsigned char buf_[1 << 16];
    int pos_;
    int len_;
};

}  // namespace

int main() {
    FastIn in;

    int n = 0;
    if (!in.nextInt(n)) {
        std::fprintf(stderr, "fatal: empty input\n");
        return 1;
    }
    if (n <= 0 || n > MAXN) {
        //  2 <= n <= 1000
        std::fprintf(stderr, "fatal: n=%d out of range [1,%d]\n", n, MAXN);
        return 1;
    }

    const int total = n * n;
    for (int i = 0; i < total; ++i) {
        if (!in.nextInt(g[i])) {
            //
            std::fprintf(stderr, "fatal: truncated input at cell %d of %d\n", i, total);
            return 1;
        }
    }

    //
    //  seen  0/
    std::memset(seen, 0, static_cast<size_t>(total));

    long long peaks = 0;
    long long valleys = 0;

    for (int s = 0; s < total; ++s) {
        if (seen[s]) continue;

        const int h = g[s];
        int head = 0;
        int tail = 0;
        que[tail++] = s;
        seen[s] = 1;

        bool hasHigher = false;   //
        bool hasLower  = false;   //

        while (head < tail) {
            const int u  = que[head++];
            const int ui = u / n;
            const int uj = u - ui * n;

            for (int di = -1; di <= 1; ++di) {
                const int vi = ui + di;
                if (vi < 0 || vi >= n) continue;
                for (int dj = -1; dj <= 1; ++dj) {
                    if (di == 0 && dj == 0) continue;
                    const int vj = uj + dj;
                    if (vj < 0 || vj >= n) continue;

                    const int v = vi * n + vj;
                    if (g[v] == h) {
                        if (!seen[v]) { seen[v] = 1; que[tail++] = v; }
                    } else if (g[v] > h) {
                        hasHigher = true;
                    } else {
                        hasLower = true;
                    }
                }
            }
        }

        //  =>  =>
        //  1
        if (!hasHigher) ++peaks;
        if (!hasLower)  ++valleys;
    }

    std::printf("%lld %lld\n", peaks, valleys);
    return 0;
}
