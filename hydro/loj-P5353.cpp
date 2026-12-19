#include <bits/stdc++.h>
using namespace std;

struct FastScanner {
    static const int SZ = 1 << 20;
    int idx, size;
    char buf[SZ];

    FastScanner() : idx(0), size(0) {}

    inline char readChar() {
        if (idx >= size) {
            size = (int)fread(buf, 1, SZ, stdin);
            idx = 0;
            if (size == 0) return 0;
        }
        return buf[idx++];
    }

    bool nextInt(int &out) {
        char c = readChar();
        while (c && (c < '0' || c > '9') && c != '-') c = readChar();
        if (!c) return false;
        int sign = 1;
        if (c == '-') {
            sign = -1;
            c = readChar();
        }
        int val = 0;
        while (c >= '0' && c <= '9') {
            val = val * 10 + (c - '0');
            c = readChar();
        }
        out = val * sign;
        return true;
    }

    bool nextString(string &s) {
        char c = readChar();
        while (c && (c == ' ' || c == '\n' || c == '\r' || c == '\t')) {
            c = readChar();
        }
        if (!c) return false;
        s.clear();
        while (c && c != ' ' && c != '\n' && c != '\r' && c != '\t') {
            s.push_back(c);
            c = readChar();
        }
        return true;
    }
};

int main() {
    FastScanner fs;
    int n;
    if (!fs.nextInt(n)) return 0;

    vector<int> parent(n + 1, 0), depth(n + 1, 0);
    int maxDepth = 0;
    for (int i = 2; i <= n; ++i) {
        fs.nextInt(parent[i]);
        depth[i] = depth[parent[i]] + 1;
        if (depth[i] > maxDepth) maxDepth = depth[i];
    }

    string s;
    fs.nextString(s);

    vector<int> rankArr(n + 1, 0), newRank(n + 1, 0), up(n + 1, 0);
    int maxChar = 0;
    for (int i = 1; i <= n; ++i) {
        int c = s[i - 1] - 'a' + 1;
        rankArr[i] = c;
        if (c > maxChar) maxChar = c;
        up[i] = parent[i];
    }

    int classes = maxChar + 1;
    vector<int> sa(n), tmp(n), cnt(n + 2);
    int len = 1;
    int need = maxDepth + 1;

    while (len < need) {
        int *rk = rankArr.data();
        int *nr = newRank.data();
        int *anc = up.data();

        memset(cnt.data(), 0, classes * sizeof(int));
        for (int v = 1; v <= n; ++v) {
            ++cnt[rk[anc[v]]];
        }
        int sum = 0;
        for (int i = 0; i < classes; ++i) {
            int c = cnt[i];
            cnt[i] = sum;
            sum += c;
        }
        for (int v = 1; v <= n; ++v) {
            tmp[cnt[rk[anc[v]]]++] = v;
        }

        memset(cnt.data(), 0, classes * sizeof(int));
        for (int v = 1; v <= n; ++v) {
            ++cnt[rk[v]];
        }
        sum = 0;
        for (int i = 0; i < classes; ++i) {
            int c = cnt[i];
            cnt[i] = sum;
            sum += c;
        }
        for (int i = 0; i < n; ++i) {
            int v = tmp[i];
            sa[cnt[rk[v]]++] = v;
        }

        int newClasses = 0;
        int prev = 0;
        for (int i = 0; i < n; ++i) {
            int v = sa[i];
            if (i == 0 || rk[v] != rk[prev] || rk[anc[v]] != rk[anc[prev]]) {
                ++newClasses;
            }
            nr[v] = newClasses;
            prev = v;
        }

        rankArr.swap(newRank);
        classes = newClasses + 1;

        for (int v = n; v >= 1; --v) {
            up[v] = up[up[v]];
        }

        len <<= 1;
        if (newClasses == n) break;
    }

    vector<int> head(n + 1, 0), nxt(n + 1, 0);
    for (int i = 2; i <= n; ++i) {
        nxt[i] = head[parent[i]];
        head[parent[i]] = i;
    }

    vector<int> byPath(n);
    vector<int> st;
    st.reserve(n);
    st.push_back(1);
    int timer = 0;
    while (!st.empty()) {
        int v = st.back();
        st.pop_back();
        byPath[timer++] = v;

        for (int c = head[v]; c; c = nxt[c]) {
            st.push_back(c);
        }
    }

    memset(cnt.data(), 0, classes * sizeof(int));
    for (int v = 1; v <= n; ++v) {
        ++cnt[rankArr[v]];
    }
    int sum = 0;
    for (int i = 0; i < classes; ++i) {
        int c = cnt[i];
        cnt[i] = sum;
        sum += c;
    }

    vector<int> ans(n);
    for (int i = 0; i < n; ++i) {
        int v = byPath[i];
        ans[cnt[rankArr[v]]++] = v;
    }

    string output;
    output.reserve((size_t)n * 8);
    for (int i = 0; i < n; ++i) {
        if (i) output.push_back(' ');
        output += to_string(ans[i]);
    }
    output.push_back('\n');
    fwrite(output.data(), 1, output.size(), stdout);

    return 0;
}
