#include <bits/stdc++.h>
using namespace std;

static const int BUFSIZE = 1 << 20;
static char fbuf[BUFSIZE];
static int bufPos = 0, bufLen = 0;
static inline int gc() {
    if (bufPos >= bufLen) {
        bufLen = (int)fread(fbuf, 1, BUFSIZE, stdin);
        bufPos = 0;
        if (bufLen <= 0) return -1;
    }
    return fbuf[bufPos++];
}
static inline int readInt() {
    int c;
    do { c = gc(); } while (c <= ' ' && c != -1);
    int sign = 1;
    if (c == '-') { sign = -1; c = gc(); }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x * sign;
}

int N;
vector<int> a;
deque<int> dL, dR;
vector<int> ans;

void update(int i, int op1, int op2) {
    ans[i] = op1;
    ans[N - i + 1] = op2;
}

bool check() {
    for (int i = 2; i <= N / 2; i++) {
        if (!dL.empty()) {
            if (dL.size() > 1 && dL.front() == dL.back()) {
                update(i, 0, 0);
                dL.pop_front(); dL.pop_back();
                continue;
            }
            if (!dR.empty() && dL.front() == dR.front()) {
                update(i, 0, 1);
                dL.pop_front(); dR.pop_front();
                continue;
            }
        }
        if (!dR.empty()) {
            if (!dL.empty() && dR.back() == dL.back()) {
                update(i, 1, 0);
                dR.pop_back(); dL.pop_back();
                continue;
            }
            if (dR.size() > 1 && dR.back() == dR.front()) {
                update(i, 1, 1);
                dR.pop_back(); dR.pop_front();
                continue;
            }
        }
        return false;
    }
    return true;
}

bool solveFirst(int side) {
    dL.clear(); dR.clear();
    if (side == 0) {
        int idx = 1;
        update(1, 0, 0);
        for (int i = 2; i <= N; i++) {
            if (a[i] == a[1]) idx = i;
            else if (idx == 1) dL.push_back(a[i]);
            else dR.push_back(a[i]);
        }
    } else {
        int idx = N;
        update(1, 1, 0);
        for (int i = 1; i < N; i++) {
            if (a[i] == a[N]) idx = i;
            else if (idx == N) dL.push_back(a[i]);
            else dR.push_back(a[i]);
        }
    }
    return check();
}

int main() {
    freopen("palin.in", "r", stdin);
    freopen("palin.out", "w", stdout);
    int T = readInt();
    string out;
    while (T--) {
        int n = readInt();
        N = 2 * n;
        a.assign(N + 1, 0);
        ans.assign(N + 1, 0);
        for (int i = 1; i <= N; i++) a[i] = readInt();
        bool ok = solveFirst(0);
        if (!ok) ok = solveFirst(1);
        if (ok) {
            for (int i = 1; i <= N; i++) out.push_back("LR"[ans[i]]);
            out.push_back('\n');
        } else {
            out += "-1\n";
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
