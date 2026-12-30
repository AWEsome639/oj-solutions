#include <bits/stdc++.h>
using namespace std;

class FastInput {
    static const int BUFSIZE = 1 << 20;
    char buf[BUFSIZE];
    int pos, len;

public:
    FastInput() : pos(0), len(0) {}

    inline char readChar() {
        if (pos >= len) {
            len = (int)fread(buf, 1, BUFSIZE, stdin);
            pos = 0;
            if (len == 0) return 0;
        }
        return buf[pos++];
    }

    bool readInt(int &out) {
        char c = readChar();
        while (c != 0 && c <= ' ') c = readChar();
        if (c == 0) return false;

        int sign = 1;
        if (c == '-') {
            sign = -1;
            c = readChar();
        }

        int value = 0;
        while (c >= '0' && c <= '9') {
            value = value * 10 + (c - '0');
            c = readChar();
        }

        out = value * sign;
        return true;
    }
};

int main() {
    FastInput in;

    // Possible integer thresholds are 0, 1, ..., 1001.
    const int MAX_T = 1001;

    vector<int> scores;
    vector<long long> diff(MAX_T + 3, 0);

    int n;
    while (in.readInt(n)) {
        if (n == -1) break;

        fill(diff.begin(), diff.end(), 0LL);

        for (int d = 0; d < n; ++d) {
            int k = 0;
            in.readInt(k);

            scores.resize(k);
            for (int i = 0; i < k; ++i) {
                in.readInt(scores[i]);
            }

            sort(scores.begin(), scores.end());

            // Number of advanced students on the current threshold interval.
            long long advanced = k;
            int start = 0;
            int i = 0;

            while (i < k) {
                int s = scores[i];
                int j = i + 1;
                while (j < k && scores[j] == s) ++j;

                long long cnt = j - i;

                // For T in [start, s], the advanced count is unchanged.
                long long twice = 2LL * advanced;
                long long cost = (twice > k) ? (twice - k) : (k - twice);

                diff[start] += cost;
                diff[s + 1] -= cost;

                // At T = s + 1, all students with score s become basic.
                advanced -= cnt;
                start = s + 1;
                i = j;
            }

            // Remaining interval [start, MAX_T], where advanced is already 0.
            long long twice = 2LL * advanced;
            long long cost = (twice > k) ? (twice - k) : (k - twice);

            diff[start] += cost;
            diff[MAX_T + 1] -= cost;
        }

        long long current = 0;
        long long best = LLONG_MAX;

        for (int t = 0; t <= MAX_T; ++t) {
            current += diff[t];
            if (current < best) best = current;
        }

        printf("%lld\n", best);
    }

    return 0;
}
