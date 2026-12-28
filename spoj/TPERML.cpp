#include <bits/stdc++.h>
using namespace std;

string divideSmall(string s, int k) {
    long long rem = 0;
    string q;
    bool started = false;
    for (char ch : s) {
        rem = rem * 10 + (ch - '0');
        int digit = (int)(rem / k);
        rem %= k;
        if (digit != 0 || started) {
            q.push_back((char)('0' + digit));
            started = true;
        }
    }
    if (q.empty()) q = "0";
    return q;
}

int modSmall(const string& s, int k) {
    long long rem = 0;
    for (char ch : s) {
        rem = (rem * 10 + (ch - '0')) % k;
    }
    return (int)rem;
}

vector<int> unrank(int n, const string& index) {
    string cur = index;
    vector<int> lehmer(n);
    for (int k = 1; k <= n; ++k) {
        int rem = modSmall(cur, k);
        cur = divideSmall(cur, k);
        lehmer[n - k] = rem;
    }
    vector<int> avail(n);
    iota(avail.begin(), avail.end(), 1);
    vector<int> perm(n);
    for (int i = 0; i < n; ++i) {
        int pos = lehmer[i];
        perm[i] = avail[pos];
        avail.erase(avail.begin() + pos);
    }
    return perm;
}

void printPerm(const vector<int>& p) {
    for (size_t i = 0; i < p.size(); ++i) {
        if (i) cout << ' ';
        cout << p[i];
    }
    cout << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    bool firstTest = true;
    while (t--) {
        int n, m;
        string idx;
        cin >> n >> idx >> m;
        if (!firstTest) cout << '\n';
        firstTest = false;
        vector<int> perm = unrank(n, idx);
        for (int cnt = 0; cnt < m; ++cnt) {
            printPerm(perm);
            if (cnt + 1 < m) {
                next_permutation(perm.begin(), perm.end());
            }
        }
    }
    return 0;
}
