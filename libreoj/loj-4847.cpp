#include <bits/stdc++.h>
using namespace std;

const int MAXL = 17;
int n, m;
vector<int> s;
unordered_map<int,int> cnt[MAXL+1];
int distinct[MAXL+1];

int encode(int l, int st) {
    int code = 0;
    for (int i = 0; i < l; i++) code = (code << 1) | s[st+i];
    return code;
}

void add(int l, int code) {
    int &c = cnt[l][code];
    if (c == 0) distinct[l]++;
    c++;
}

void del(int l, int code) {
    int &c = cnt[l][code];
    c--;
    if (c == 0) distinct[l]--;
}

int answer() {
    for (int l = 1; l <= MAXL; l++) {
        if (distinct[l] < (1 << l)) return l;
    }
    return MAXL + 1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    string str;
    cin >> str;
    s.assign(n+2, 0);
    for (int i = 1; i <= n; i++) s[i] = str[i-1] - '0';
    for (int l = 1; l <= MAXL; l++) {
        for (int st = 1; st + l - 1 <= n; st++) add(l, encode(l, st));
    }
    cout << answer() << "\n";
    while (m--) {
        int p;
        cin >> p;
        vector<tuple<int,int,int>> oldCodes; // l, start, code
        for (int l = 1; l <= MAXL; l++) {
            int lo = max(1, p - l + 1);
            int hi = min(p, n - l + 1);
            for (int st = lo; st <= hi; st++) {
                oldCodes.push_back(make_tuple(l, st, encode(l, st)));
            }
        }
        for (auto &t : oldCodes) del(get<0>(t), get<2>(t));
        s[p] ^= 1;
        for (auto &t : oldCodes) add(get<0>(t), encode(get<0>(t), get<1>(t)));
        cout << answer() << "\n";
    }
    return 0;
}
// Time: O(m * L^2), Memory: O(n * L)
