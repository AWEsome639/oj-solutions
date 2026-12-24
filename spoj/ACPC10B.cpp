#include <bits/stdc++.h>
using namespace std;
static int nextValue(long long x) {
    int s = 0;
    while (x > 0) { int d = (int)(x % 10); s += d * d; x /= 10; }
    return s;
}
static unordered_map<int,int> getSeq(long long start) {
    unordered_map<int,int> pos;
    long long cur = start;
    int idx = 1;
    while (pos.find((int)cur) == pos.end()) {
        pos[(int)cur] = idx++;
        cur = nextValue(cur);
    }
    return pos;
}
int main() {
    long long A, B;
    string out;
    while (scanf("%lld %lld", &A, &B) == 2) {
        if (A == 0 && B == 0) break;
        auto pa = getSeq(A);
        auto pb = getSeq(B);
        int best = INT_MAX;
        if (pa.size() > pb.size()) swap(pa, pb);
        for (auto &kv : pa) {
            auto it = pb.find(kv.first);
            if (it != pb.end()) best = min(best, kv.second + it->second);
        }
        if (best == INT_MAX) best = 0;
        out += to_string(A) + " " + to_string(B) + " " + to_string(best) + "\n";
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
