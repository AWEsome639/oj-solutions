#include <bits/stdc++.h>
using namespace std;

struct Line {
    long long m;
    long long k;
};

static inline __int128 valueAt(const Line &line, long long x) {
    return (__int128)line.m * x + line.k;
}

// Returns true when line2 is never better than line1 or line3.
static inline bool redundant(const Line &line1, const Line &line2, const Line &line3) {
    return (__int128)(line2.k - line1.k) * (line2.m - line3.m) >=
           (__int128)(line3.k - line2.k) * (line1.m - line2.m);
}

class FastInput {
    static const int BUFFER_SIZE = 1 << 20;
    char buffer[BUFFER_SIZE];
    int pos;
    int len;

public:
    FastInput() : pos(0), len(0) {}

    inline char readChar() {
        if (pos >= len) {
            len = (int)fread(buffer, 1, BUFFER_SIZE, stdin);
            pos = 0;
            if (len == 0) return 0;
        }
        return buffer[pos++];
    }

    bool readLongLong(long long &out) {
        char ch = readChar();
        if (ch == 0) return false;
        while (ch != '-' && (ch < '0' || ch > '9')) {
            ch = readChar();
            if (ch == 0) return false;
        }

        long long sign = 1;
        if (ch == '-') {
            sign = -1;
            ch = readChar();
        }

        long long number = 0;
        while (ch >= '0' && ch <= '9') {
            number = number * 10 + (ch - '0');
            ch = readChar();
        }
        out = number * sign;
        return true;
    }
};

int main() {
    FastInput input;

    long long n;
    long long a, b, c;
    if (!input.readLongLong(n)) return 0;
    input.readLongLong(a);
    input.readLongLong(b);
    input.readLongLong(c);

    vector<Line> hull;
    hull.reserve((size_t)n + 1);
    hull.push_back(Line{0, 0});

    int bestIndex = 0;
    long long prefix = 0;
    long long dp = 0;

    for (long long i = 1; i <= n; ++i) {
        long long x;
        input.readLongLong(x);
        prefix += x;

        if (bestIndex >= (int)hull.size()) {
            bestIndex = (int)hull.size() - 1;
        }
        while (bestIndex + 1 < (int)hull.size() &&
               valueAt(hull[bestIndex + 1], prefix) >= valueAt(hull[bestIndex], prefix)) {
            ++bestIndex;
        }

        __int128 best = valueAt(hull[bestIndex], prefix);
        __int128 current = (__int128)a * prefix * prefix +
                           (__int128)b * prefix + c + best;
        dp = (long long)current;

        Line newLine;
        newLine.m = -2LL * a * prefix;
        newLine.k = (long long)((__int128)dp + (__int128)a * prefix * prefix -
                               (__int128)b * prefix);

        while (hull.size() >= 2 &&
               redundant(hull[hull.size() - 2], hull[hull.size() - 1], newLine)) {
            hull.pop_back();
        }
        hull.push_back(newLine);
    }

    printf("%lld\n", dp);
    return 0;
}
