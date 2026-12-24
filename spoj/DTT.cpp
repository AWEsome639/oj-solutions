#include <bits/stdc++.h>
using namespace std;
struct Triple { int a, b, c; int delta; };
static vector<Triple> triples;
static int pw3[14];
static unordered_map<int,int> memo;
static int solveState(int state) {
    auto it = memo.find(state);
    if (it != memo.end()) return it->second;
    int cnt[14];
    int tmp = state;
    for (int v = 1; v <= 13; ++v) { cnt[v] = tmp % 3; tmp /= 3; }
    int best = 0;
    for (const Triple &t : triples) {
        int a = t.a, b = t.b, c = t.c;
        bool ok;
        if (a == b) ok = (cnt[a] >= 2 && cnt[c] >= 1);
        else if (b == c) ok = (cnt[b] >= 2 && cnt[a] >= 1);
        else ok = (cnt[a] >= 1 && cnt[b] >= 1 && cnt[c] >= 1);
        if (!ok) continue;
        int val = 1 + solveState(state - t.delta);
        if (val > best) best = val;
    }
    memo[state] = best;
    return best;
}
static void playerScore(const vector<int> &cnt, int &perfect, int &common) {
    perfect = 0;
    int state = 0;
    for (int v = 1; v <= 13; ++v) {
        perfect += cnt[v] / 3;
        state += (cnt[v] % 3) * pw3[v - 1];
    }
    common = solveState(state);
}
int main() {
    pw3[0] = 1;
    for (int i = 1; i <= 13; ++i) pw3[i] = pw3[i - 1] * 3;
    for (int a = 1; a <= 13; ++a)
        for (int b = a; b <= 13; ++b)
            for (int c = b; c <= 13; ++c) {
                if (a == c) continue; // equilateral excluded
                if (a + b <= c) continue;
                triples.push_back({a, b, c, pw3[a - 1] + pw3[b - 1] + pw3[c - 1]});
            }
    memo.reserve(1 << 18);
    memo[0] = 0;
    int N;
    string out;
    while (scanf("%d", &N) == 1 && N != 0) {
        vector<int> c1(14, 0), c2(14, 0);
        for (int i = 0; i < N; ++i) {
            int x;
            scanf("%d", &x);
            if (i % 2 == 0) c1[x]++; else c2[x]++;
        }
        int p1, q1, p2, q2;
        playerScore(c1, p1, q1);
        playerScore(c2, p2, q2);
        int winner;
        if (p1 != p2) winner = p1 > p2 ? 1 : 2;
        else if (q1 != q2) winner = q1 > q2 ? 1 : 2;
        else winner = 0;
        out += to_string(winner);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
