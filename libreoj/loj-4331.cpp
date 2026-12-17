#include <bits/stdc++.h>
using namespace std;

// Node at level d is an integer x in [0, 2^d); write x as a d-bit string
// (MSB first). Moves:
//   '1' -> append bit 0      '2' -> append bit 1
//   'U' -> drop last bit     'L' / 'R' -> x-1 / x+1 (fixed length)
// Maintain the bit string as runs of equal bits so that increment/decrement
// only touch the last O(1) runs -> O(|S|) total simulation.
struct Sim {
    struct Run { int start; int bit; };
    vector<Run> R;
    int d;
    Sim() : d(0) {}

    void pushRun(int start, int bit) {
        if (!R.empty() && R.back().bit == bit) return; // merges with previous run
        Run r; r.start = start; r.bit = bit;
        R.push_back(r);
    }
    void append(int b) {
        if (d > 0 && R.back().bit == b) {
            d++;
        } else {
            Run r; r.start = d; r.bit = b;
            R.push_back(r);
            d++;
        }
    }
    void pop() {
        // d >= 1 guaranteed by valid input
        d--;
        if (!R.empty() && R.back().start == d) R.pop_back();
    }
    void inc() {
        // x < 2^d - 1 guaranteed by valid input (so rightmost zero exists)
        if (R.back().bit == 0) {
            int s = R.back().start; R.pop_back();
            if (s < d - 1) { Run r; r.start = s; r.bit = 0; R.push_back(r); }
            pushRun(d - 1, 1);
        } else {
            int s = R.back().start; R.pop_back();
            int t = R.back().start; R.pop_back();
            if (t < s - 1) { Run r; r.start = t; r.bit = 0; R.push_back(r); }
            pushRun(s - 1, 1);
            pushRun(s, 0);
        }
    }
    void dec() {
        // x > 0 guaranteed by valid input (so rightmost one exists)
        if (R.back().bit == 1) {
            int s = R.back().start; R.pop_back();
            if (s < d - 1) { Run r; r.start = s; r.bit = 1; R.push_back(r); }
            pushRun(d - 1, 0);
        } else {
            int s = R.back().start; R.pop_back();
            int t = R.back().start; R.pop_back();
            if (t < s - 1) { Run r; r.start = t; r.bit = 1; R.push_back(r); }
            pushRun(s - 1, 0);
            pushRun(s, 1);
        }
    }
    void apply(const string& s) {
        for (size_t i = 0; i < s.size(); ++i) {
            char c = s[i];
            if (c == '1') append(0);
            else if (c == '2') append(1);
            else if (c == 'U') pop();
            else if (c == 'R') inc();
            else if (c == 'L') dec();
        }
    }
    vector<int> bits() const {
        vector<int> b(d, 0);
        for (size_t i = 0; i < R.size(); ++i) {
            int end = (i + 1 < R.size()) ? R[i + 1].start : d;
            for (int j = R[i].start; j < end; ++j) b[j] = R[i].bit;
        }
        return b;
    }
};

int main() {
    string s1, s2;
    if (!getline(cin, s1)) s1 = "";
    if (!getline(cin, s2)) s2 = "";
    // strip trailing '\r' and whitespace
    while (!s1.empty() && (s1.back() == '\r' || s1.back() == ' ' || s1.back() == '\n')) s1.pop_back();
    while (!s2.empty() && (s2.back() == '\r' || s2.back() == ' ' || s2.back() == '\n')) s2.pop_back();

    Sim A, B;
    A.apply(s1);
    B.apply(s2);
    vector<int> b1 = A.bits(), b2 = B.bits();
    long long d1 = b1.size(), d2 = b2.size();

    // Shortest path = min over h in [0, min(d1,d2)] of
    //   (d1 - h) + (d2 - h) + |anc_h(A) - anc_h(B)|,
    // where anc_h is the top h bits (floor(x / 2^(d-h))).
    long long ans = d1 + d2; // h = 0
    long long delta = 0;
    long long m = min(d1, d2);
    for (long long h = 1; h <= m; ++h) {
        delta = 2 * delta + (b1[h - 1] - b2[h - 1]);
        long long cand = d1 + d2 - 2 * h + (delta < 0 ? -delta : delta);
        if (cand < ans) ans = cand;
        // Once |delta| >= 3 it grows by >= |delta|-1 >= 2 per step and
        // -2h can no longer compensate, so f(h) is non-decreasing afterwards.
        if (delta >= 3 || delta <= -3) break;
    }
    printf("%lld\n", ans);
    return 0;
}
// Time: O(|S1| + |S2|), Memory: O(|S1| + |S2|)
