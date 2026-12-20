#include <bits/stdc++.h>
using namespace std;

class FastScanner {
    static const int BUFSIZE = 1 << 20;
    char buf[BUFSIZE];
    int idx = 0, sz = 0;

    char readChar() {
        if (idx >= sz) {
            sz = (int)fread(buf, 1, BUFSIZE, stdin);
            idx = 0;
            if (sz == 0) return 0;
        }
        return buf[idx++];
    }

public:
    template <class T>
    bool nextInt(T &out) {
        char c = readChar();
        while (c && (c < '0' || c > '9') && c != '-') c = readChar();
        if (!c) return false;

        int sign = 1;
        if (c == '-') {
            sign = -1;
            c = readChar();
        }

        T num = 0;
        while (c >= '0' && c <= '9') {
            num = num * 10 + (c - '0');
            c = readChar();
        }

        out = num * sign;
        return true;
    }
};

int main() {
    FastScanner fs;
    int n, m;
    if (!fs.nextInt(n)) return 0;
    fs.nextInt(m);

    vector<int> orig(n);
    for (int i = 0; i < n; ++i) fs.nextInt(orig[i]);

    vector<int> vals = orig;
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());

    int V = (int)vals.size();
    vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        a[i] = (int)(lower_bound(vals.begin(), vals.end(), orig[i]) - vals.begin());
    }

    int blockSize = (int)(n / sqrt(2.0 * m));
    if (blockSize < 1) blockSize = 1;
    int blockCount = (n + blockSize - 1) / blockSize;

    vector<int> pref((size_t)(blockCount + 1) * V, 0);
    for (int b = 0; b < blockCount; ++b) {
        int *cur = &pref[(size_t)(b + 1) * V];
        int *prev = &pref[(size_t)b * V];
        memcpy(cur, prev, sizeof(int) * (size_t)V);

        int st = b * blockSize;
        int en = min(n, st + blockSize);
        for (int p = st; p < en; ++p) ++cur[a[p]];
    }

    vector<int> mode((size_t)blockCount * blockCount, 0);
    vector<int> cnt(V, 0);

    for (int i = 0; i < blockCount; ++i) {
        fill(cnt.begin(), cnt.end(), 0);

        int bestCnt = 0;
        int bestVal = V;
        int st = i * blockSize;

        for (int p = st; p < n; ++p) {
            int v = a[p];
            int c = ++cnt[v];

            if (c > bestCnt || (c == bestCnt && v < bestVal)) {
                bestCnt = c;
                bestVal = v;
            }

            if ((p + 1) % blockSize == 0 || p == n - 1) {
                int j = p / blockSize;
                mode[(size_t)i * blockCount + j] = bestVal;
            }
        }
    }

    vector<int> freq(V, 0);
    vector<int> seen(V, -1);
    vector<int> touched;
    touched.reserve(2 * blockSize + 5);

    string output;
    output.reserve((size_t)m * 12);

    int last = 0;

    for (int qi = 0; qi < m; ++qi) {
        int l0, r0;
        fs.nextInt(l0);
        fs.nextInt(r0);

        long long l = ((long long)l0 + last - 1) % n + 1;
        long long r = ((long long)r0 + last - 1) % n + 1;
        if (l > r) swap(l, r);

        int L = (int)l - 1;
        int R = (int)r - 1;
        int bl = L / blockSize;
        int br = R / blockSize;

        int bestCnt = -1;
        int bestVal = -1;

        if (br <= bl + 1) {
            for (int p = L; p <= R; ++p) {
                int v = a[p];

                if (seen[v] != qi) {
                    seen[v] = qi;
                    freq[v] = 1;
                } else {
                    ++freq[v];
                }

                int c = freq[v];
                if (c > bestCnt || (c == bestCnt && v < bestVal)) {
                    bestCnt = c;
                    bestVal = v;
                }
            }
        } else {
            touched.clear();

            int leftEnd = (bl + 1) * blockSize;
            for (int p = L; p < leftEnd; ++p) {
                int v = a[p];

                if (seen[v] != qi) {
                    seen[v] = qi;
                    freq[v] = 1;
                    touched.push_back(v);
                } else {
                    ++freq[v];
                }
            }

            int rightStart = br * blockSize;
            for (int p = rightStart; p <= R; ++p) {
                int v = a[p];

                if (seen[v] != qi) {
                    seen[v] = qi;
                    freq[v] = 1;
                    touched.push_back(v);
                } else {
                    ++freq[v];
                }
            }

            int midLeft = bl + 1;
            int midRight = br - 1;
            int cand = mode[(size_t)midLeft * blockCount + midRight];

            int midCnt = pref[(size_t)br * V + cand]
                       - pref[(size_t)midLeft * V + cand];

            bestVal = cand;
            bestCnt = midCnt + (seen[cand] == qi ? freq[cand] : 0);

            for (int v : touched) {
                int inMid = pref[(size_t)br * V + v]
                          - pref[(size_t)midLeft * V + v];
                int total = inMid + freq[v];

                if (total > bestCnt || (total == bestCnt && v < bestVal)) {
                    bestCnt = total;
                    bestVal = v;
                }
            }
        }

        last = vals[bestVal];
        output += to_string(last);
        output.push_back('\n');
    }

    fwrite(output.data(), 1, output.size(), stdout);
    return 0;
}
