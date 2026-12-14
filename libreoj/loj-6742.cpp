#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll MOD = 1LL << 31;

vector<string> add, res;
bool leading[26];
bool forbid[26][10];
int digit[26];
int L;
ll ans = 0;

void dfs(int c, int carry) {
    if (c == L) {
        if (carry == 0) ans = (ans + 1) % MOD;
        return;
    }
    vector<int> addL, colL;
    set<int> seen;
    for (string& w : add) {
        if (c < (int)w.size()) {
            int x = w[w.size() - 1 - c] - 'A';
            addL.push_back(x);
            if (!seen.count(x)) { seen.insert(x); colL.push_back(x); }
        }
    }
    int resLetter = -1;
    if (c < (int)res[0].size()) {
        resLetter = res[0][res[0].size() - 1 - c] - 'A';
        if (!seen.count(resLetter)) colL.push_back(resLetter);
    }

    // recursive digit assignment for this column's letters
    function<void(int)> assign = [&](int idx) {
        if (idx == (int)colL.size()) {
            int sum = carry;
            for (int x : addL) sum += digit[x];
            if (resLetter == -1) {
                if (sum == 0) dfs(c + 1, 0);
                return;
            }
            int rd = digit[resLetter];
            if (sum == rd) dfs(c + 1, 0);
            else if (sum == rd + 10) dfs(c + 1, 1);
            return;
        }
        int let = colL[idx];
        if (digit[let] != -1) { assign(idx + 1); return; }
        for (int d = 0; d <= 9; ++d) {
            if (forbid[let][d]) continue;
            if (leading[let] && d == 0) continue;
            digit[let] = d;
            assign(idx + 1);
        }
        digit[let] = -1;
    };
    assign(0);
}

int main() {
    string eq;
    cin >> eq;
    int m;
    cin >> m;
    for (int i = 0; i < m; ++i) {
        char a; int b;
        cin >> a >> b;
        forbid[a - 'A'][b] = true;
    }
    size_t eqpos = eq.find('=');
    string left = eq.substr(0, eqpos);
    string right = eq.substr(eqpos + 1);
    stringstream ss(left);
    string tok;
    while (getline(ss, tok, '+')) add.push_back(tok);
    res.push_back(right);

    L = 0;
    for (string& w : add) L = max(L, (int)w.size());
    L = max(L, (int)res[0].size());
    for (string& w : add) leading[w[0] - 'A'] = true;
    leading[res[0][0] - 'A'] = true;
    for (int i = 0; i < 26; ++i) digit[i] = -1;

    dfs(0, 0);
    cout << ans % MOD << "\n";
    return 0;
}
// Time: O(10^letters), Memory: O(letters)
