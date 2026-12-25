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
int main() {
    static FastScanner fs;
    int N = fs.nextInt();
    int X = fs.nextInt();
    if (N <= 0) return 0;
    vector<int> h(N + 1);
    int maxH = 0;
    long long total = 0;
    for (int i = 1; i <= N; i++) {
        h[i] = fs.nextInt();
        total += h[i];
        if (h[i] > maxH) maxH = h[i];
    }
    if (X > N) { printf("%lld\n0\n", total); return 0; }
    int W = N - X + 1; // number of possible roller positions
    vector<int> m(W + 1);
    vector<int> dq(N + 2);
    // Pass 1: m[l] = min(h[l..l+X-1])
    int head = 0, tail = 0;
    for (int i = 1; i <= N; i++) {
        while (head < tail && dq[head] <= i - X) head++;
        while (head < tail && h[dq[tail - 1]] >= h[i]) tail--;
        dq[tail++] = i;
        if (i >= X) m[i - X + 1] = h[dq[head]];
    }
    // Pass 2: sliding maximum of m over window indices covering column j.
    // dq keeps candidate window indices in decreasing m; on ties the newer
    // (rightmost) index replaces the older one, so dq[head] = idx is the
    // rightmost window attaining H_j = m[idx].
    // Greedy proof: a column j can only be fully roller-painted by choosing a
    // covering window whose m-value equals H_j. For a fixed height value v,
    // all windows with m = v have the same color; among the eligible ones in
    // [L, R], the rightmost one ends furthest to the right, so it dominates
    // every earlier eligible window for all future columns. last[v] stores
    // only the latest chosen window index of value v; it is <= j always, so
    // column j is already satisfied iff last[H_j] >= L. Otherwise choosing the
    // rightmost argmax idx is optimal. Different values never share a window.
    vector<int> last(maxH + 1, 0);
    head = tail = 0;
    long long brushArea = 0;
    long long strokes = 0;
    for (int j = 1; j <= N; j++) {
        if (j <= W) {
            while (head < tail && m[dq[tail - 1]] <= m[j]) tail--;
            dq[tail++] = j;
        }
        int L = j - X + 1;
        if (L < 1) L = 1;
        while (head < tail && dq[head] < L) head++;
        int idx = dq[head];
        int H = m[idx];
        brushArea += (long long)h[j] - H;
        if (last[H] < L) {
            last[H] = idx;
            strokes++;
        }
    }
    printf("%lld\n%lld\n", brushArea, strokes);
    return 0;
}
