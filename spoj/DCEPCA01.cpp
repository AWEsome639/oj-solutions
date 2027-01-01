#include <bits/stdc++.h>
using namespace std;

// Build one lucky digit string.
// d[pos]=1 means digit '4', d[pos]=0 means digit '7'.
// odd chain positions 1,3,5,... start with so; even chain positions 2,4,6,... start with se.
// position 0 is free and set to '4' (1) for minimum.
static string build(int N, int so, int se) {
    vector<int> d(N, 1);
    for (int pos = 1, v = so; pos < N; pos += 2, v ^= 1) d[pos] = v;
    for (int pos = 2, v = se; pos < N; pos += 2, v ^= 1) d[pos] = v;
    string s;
    for (int i = 0; i < N; ++i) s += (d[i] == 1 ? '4' : '7');
    return s;
}

static string addBig(const string& a, const string& b) {
    string res;
    int i = (int)a.size() - 1, j = (int)b.size() - 1, carry = 0;
    while (i >= 0 || j >= 0 || carry) {
        int x = i >= 0 ? a[i--] - '0' : 0;
        int y = j >= 0 ? b[j--] - '0' : 0;
        int s = x + y + carry;
        res.push_back(char('0' + s % 10));
        carry = s / 10;
    }
    reverse(res.begin(), res.end());
    return res;
}

static string solveOne(int N) {
    vector<string> cand;
    for (int so = 0; so <= 1; ++so)
        for (int se = 0; se <= 1; ++se)
            cand.push_back(build(N, so, se));
    sort(cand.begin(), cand.end());
    cand.erase(unique(cand.begin(), cand.end()), cand.end());
    if (cand.size() == 1) return cand[0];
    return addBig(cand[0], cand[1]);
}

int main() {
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int N;
        cin >> N;
        cout << solveOne(N) << '\n';
    }
    return 0;
}
