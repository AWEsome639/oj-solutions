#include <bits/stdc++.h>
// MARCHand
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    // The five initials we care about
    const string initials = "MARCH";
    map<char, long long> cnt;
    int N;
    cin >> N;
    for (int i = 0; i < N; ++i) {
        string s;
        cin >> s;
        char c = s[0];
        if (initials.find(c) != string::npos) {
            cnt[c]++;
        }
    }
    // Collect counts in order
    vector<long long> v;
    for (char c : initials) {
        if (cnt.count(c)) v.push_back(cnt[c]);
        else v.push_back(0);
    }
    // Count all ways to choose 3 different initials
    long long ans = 0;
    for (int i = 0; i < 5; ++i) {
        for (int j = i+1; j < 5; ++j) {
            for (int k = j+1; k < 5; ++k) {
                ans += v[i] * v[j] * v[k];
            }
        }
    }
    cout << ans << '\n';
    return 0;
}
