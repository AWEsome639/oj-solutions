#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> id(n), x(n);
    vector<string> s(n);
    for (int i = 0; i < n; ++i) {
        id[i] = i + 1;
        cin >> s[i] >> x[i];
    }
    vector<int> adv;
    for (int i = 0; i < n; ++i) {
        if (s[i] == "TAK" && (int)adv.size() < 10) adv.push_back(id[i]);
    }
    set<int> used(adv.begin(), adv.end());
    for (int i = 0; i < n && (int)adv.size() < 20; ++i) {
        if (s[i] == "TAK" && !used.count(id[i]) && x[i] < 2) adv.push_back(id[i]);
    }
    sort(adv.begin(), adv.end());
    for (int i = 0; i < 20; ++i) {
        cout << adv[i] << (i + 1 == 20 ? '\n' : ' ');
    }
    return 0;
}
// Time: O(N log N), Memory: O(N)
