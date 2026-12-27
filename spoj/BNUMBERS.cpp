#include <bits/stdc++.h>
using namespace std;
void gen(int len, string &cur) {
    if ((int)cur.size() == len) { cout << cur << '\n'; return; }
    for (char d = '1'; d <= '3'; ++d) { cur.push_back(d); gen(len, cur); cur.pop_back(); }
}
int main() {
    int k;
    bool first = true;
    while (cin >> k) {
        if (k < 1 || k > 5) continue;
        if (!first) cout << '\n';
        first = false;
        string cur;
        gen(k, cur);
    }
    return 0;
}
