#include <bits/stdc++.h>
using namespace std;
static const int BUFSIZE = 1 << 20;
static char fbuf[BUFSIZE];
static int fidx = 0, fsize = 0;
static inline char readChar() {
    if (fidx >= fsize) {
        fsize = (int)fread(fbuf, 1, BUFSIZE, stdin);
        fidx = 0;
        if (fsize <= 0) return 0;
    }
    return fbuf[fidx++];
}
static inline int nextInt() {
    char c;
    do { c = readChar(); if (!c) return -1; } while (c <= ' ');
    int x = 0;
    while (c > ' ') { x = x * 10 + (c - '0'); c = readChar(); }
    return x;
}
static inline char nextNonSpace() {
    char c;
    do { c = readChar(); if (!c) return 0; } while (c <= ' ');
    return c;
}
int main() {
    int K = nextInt();
    if (K < 0) return 0;
    string out;
    while (K--) {
        int M = nextInt(), N = nextInt();
        vector<int> heights(N + 1, 0);
        vector<int> st;
        st.reserve(N + 1);
        long long best = 0;
        for (int i = 0; i < M; ++i) {
            for (int j = 0; j < N; ++j) {
                char ch = nextNonSpace();
                if (ch == 'F') heights[j]++;
                else heights[j] = 0;
            }
            heights[N] = 0;
            st.clear();
            for (int j = 0; j <= N; ++j) {
                int h = heights[j];
                while (!st.empty() && heights[st.back()] > h) {
                    int idx = st.back();
                    st.pop_back();
                    int left = st.empty() ? -1 : st.back();
                    long long area = (long long)heights[idx] * (j - left - 1);
                    if (area > best) best = area;
                }
                st.push_back(j);
            }
        }
        out += to_string(best * 3);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
