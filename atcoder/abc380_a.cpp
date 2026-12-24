#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string N;
    if (!(cin >> N)) return 0;
    int cnt[10] = {0};
    for (char c : N) cnt[c - '0']++;
    cout << ((cnt[1] == 1 && cnt[2] == 2 && cnt[3] == 3) ? "Yes" : "No") << "\n";
    return 0;
}
