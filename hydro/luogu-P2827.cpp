#include <bits/stdc++.h>
using namespace std;

class FastInput {
    static const int SZ = 1 << 20;
    char buf[SZ];
    int pos, len;

public:
    FastInput() : pos(0), len(0) {}

    inline char getChar() {
        if (pos == len) {
            len = (int)fread(buf, 1, SZ, stdin);
            pos = 0;
            if (len == 0) return 0;
        }
        return buf[pos++];
    }

    template <typename T>
    bool readInt(T &out) {
        char c = getChar();
        if (!c) return false;
        while (c != '-' && (c < '0' || c > '9')) {
            c = getChar();
            if (!c) return false;
        }

        int sign = 1;
        if (c == '-') {
            sign = -1;
            c = getChar();
        }

        T val = 0;
        while (c >= '0' && c <= '9') {
            val = val * 10 + (c - '0');
            c = getChar();
        }
        out = val * sign;
        return true;
    }
};

class FastOutput {
    static const int SZ = 1 << 20;
    char buf[SZ];
    int pos;

public:
    FastOutput() : pos(0) {}
    ~FastOutput() { flush(); }

    inline void flush() {
        if (pos) {
            fwrite(buf, 1, pos, stdout);
            pos = 0;
        }
    }

    inline void putChar(char c) {
        if (pos == SZ) flush();
        buf[pos++] = c;
    }

    inline void writeInt(int x) {
        if (x == 0) {
            putChar('0');
            return;
        }
        char tmp[12];
        int len = 0;
        while (x > 0) {
            tmp[len++] = char('0' + x % 10);
            x /= 10;
        }
        while (len > 0) {
            putChar(tmp[--len]);
        }
    }
};

int main() {
    FastInput in;
    FastOutput out;

    int n, m, q, u, v, t;
    if (!in.readInt(n)) return 0;
    in.readInt(m);
    in.readInt(q);
    in.readInt(u);
    in.readInt(v);
    in.readInt(t);

    vector<int> q1(n);
    for (int i = 0; i < n; ++i) {
        in.readInt(q1[i]);
    }
    sort(q1.begin(), q1.end(), greater<int>());

    vector<int> q2(m), q3(m);

    int h1 = 0, h2 = 0, h3 = 0;
    int t2 = 0, t3 = 0;

    int nextCut = t;
    bool first = true;

    for (int sec = 1; sec <= m; ++sec) {
        int best = INT_MIN;
        int who = 0;

        if (h1 < n && q1[h1] > best) {
            best = q1[h1];
            who = 1;
        }
        if (h2 < t2 && q2[h2] > best) {
            best = q2[h2];
            who = 2;
        }
        if (h3 < t3 && q3[h3] > best) {
            best = q3[h3];
            who = 3;
        }

        if (who == 1) ++h1;
        else if (who == 2) ++h2;
        else ++h3;

        int x = (int)((long long)best + (long long)(sec - 1) * q);

        if (sec == nextCut) {
            if (!first) out.putChar(' ');
            out.writeInt(x);
            first = false;
            nextCut += t;
        }

        long long part1 = (long long)u * x / v;
        long long part2 = (long long)x - part1;

        q2[t2++] = (int)(part1 - (long long)sec * q);
        q3[t3++] = (int)(part2 - (long long)sec * q);
    }

    out.putChar('\n');

    int total = (n - h1) + (t2 - h2) + (t3 - h3);
    int nextRank = t;
    first = true;

    for (int rank = 1; rank <= total; ++rank) {
        int best = INT_MIN;
        int who = 0;

        if (h1 < n && q1[h1] > best) {
            best = q1[h1];
            who = 1;
        }
        if (h2 < t2 && q2[h2] > best) {
            best = q2[h2];
            who = 2;
        }
        if (h3 < t3 && q3[h3] > best) {
            best = q3[h3];
            who = 3;
        }

        if (who == 1) ++h1;
        else if (who == 2) ++h2;
        else ++h3;

        if (rank == nextRank) {
            int cur = (int)((long long)best + (long long)m * q);
            if (!first) out.putChar(' ');
            out.writeInt(cur);
            first = false;
            nextRank += t;
        }
    }

    out.putChar('\n');
    return 0;
}
