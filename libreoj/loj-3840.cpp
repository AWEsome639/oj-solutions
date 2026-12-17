#include <bits/stdc++.h>
using namespace std;

// b (the current last number) is kept as a run-length encoded decimal string.
// Invariant: adjacent segments have different digits, so the trailing run of 9s
// (if any) is exactly the last segment.
struct Seg { char d; int cnt; };
static vector<Seg> segs;
static long long curLen = 0;

static void pushSeg(char d, long long cnt) {
    if (cnt <= 0) return;
    if (!segs.empty() && segs.back().d == d) segs.back().cnt += (int)cnt;
    else { Seg s; s.d = d; s.cnt = (int)cnt; segs.push_back(s); }
}

static void resetTo(const string& s, long long zeros) {
    segs.clear();
    curLen = 0;
    for (size_t i = 0; i < s.size(); i++) {
        pushSeg(s[i], 1);
        curLen++;
    }
    if (zeros > 0) { pushSeg('0', zeros); curLen += zeros; }
}

static string getPrefix(int k) {
    string r;
    r.reserve(k);
    for (size_t i = 0; i < segs.size() && (int)r.size() < k; i++) {
        int take = (int)min<long long>(segs[i].cnt, k - (int)r.size());
        r.append(take, segs[i].d);
    }
    return r;
}

static long long trailing9() {
    if (!segs.empty() && segs.back().d == '9') return segs.back().cnt;
    return 0;
}

// add 1 to b; called only when b is not all 9s, so length stays the same
static void increment() {
    long long t9 = 0;
    while (!segs.empty() && segs.back().d == '9') {
        t9 += segs.back().cnt;
        segs.pop_back();
    }
    if (segs.empty()) {
        // should not happen on the equality path, but stay safe
        pushSeg('1', 1);
        pushSeg('0', t9);
        curLen = t9 + 1;
        return;
    }
    char nd = (char)(segs.back().d + 1);
    segs.back().cnt--;
    if (segs.back().cnt == 0) segs.pop_back();
    pushSeg(nd, 1);
    pushSeg('0', t9);
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    char buf[64];
    if (scanf("%s", buf) != 1) return 0;
    string s = buf;
    resetTo(s, 0);
    long long ans = 0;
    for (int i = 1; i < n; i++) {
        if (scanf("%s", buf) != 1) break;
        s = buf;
        int l = (int)s.size();
        long long L = curLen;
        if (L < l) {
            resetTo(s, 0);
        } else if (L == l) {
            string cur = getPrefix(l);
            if (s > cur) resetTo(s, 0);
            else resetTo(s, 1);
        } else {
            string pref = getPrefix(l);
            if (s < pref) {
                resetTo(s, L + 1 - l);
            } else if (s > pref) {
                resetTo(s, L - l);
            } else {
                long long need = L - l;
                if (trailing9() >= need) resetTo(s, L + 1 - l);
                else increment();
            }
        }
        ans += curLen - l;
    }
    printf("%lld\n", ans);
    return 0;
}
