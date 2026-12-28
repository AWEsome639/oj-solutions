#include <bits/stdc++.h>
using namespace std;
static string better(const string& a, const string& b) {
    if (a.empty()) return b;
    if (b.empty()) return a;
    if (a.size() != b.size()) return a.size() < b.size() ? a : b;
    return a < b ? a : b;
}
static string solveDigitSet(int n, const vector<int>& digs) {
    vector<int> par(n, -1), pd(n, -1);
    queue<int> q;
    for (int d : digs) {
        if (d == 0) continue;
        int r = d % n;
        if (par[r] == -1) {
            par[r] = -2; pd[r] = d;
            if (r == 0) return string(1, char('0' + d));
            q.push(r);
        }
    }
    while (!q.empty()) {
        int r = q.front(); q.pop();
        for (int d : digs) {
            int nr = (int)(((long long)r * 10 + d) % n);
            if (par[nr] == -1) {
                par[nr] = r; pd[nr] = d;
                if (nr == 0) {
                    string s;
                    int cur = 0;
                    while (cur != -2) {
                        s.push_back(char('0' + pd[cur]));
                        cur = par[cur];
                    }
                    reverse(s.begin(), s.end());
                    return s;
                }
                q.push(nr);
            }
        }
    }
    return "";
}
int main() {
    ios::sync_with_stdio(false);
    int n;
    while (cin >> n && n) {
        string best;
        for (int k = 1; k <= 10; k++) {
            bool found = false;
            string bestForK;
            vector<int> comb(k);
            function<void(int,int)> gen = [&](int start, int idx) {
                if (idx == k) {
                    string s = solveDigitSet(n, comb);
                    if (!s.empty()) {
                        found = true;
                        bestForK = better(bestForK, s);
                    }
                    return;
                }
                for (int d = start; d <= 10 - (k - idx); d++) {
                    comb[idx] = d;
                    gen(d + 1, idx + 1);
                }
            };
            gen(0, 0);
            if (found) {
                cout << bestForK << '\n';
                break;
            }
        }
    }
    return 0;
}
