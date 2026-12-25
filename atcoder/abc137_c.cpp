#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    unordered_map<string, long long> cnt;

    for (int i = 0; i < N; ++i) {
        string s;
        cin >> s;
        // Sort the string to get its canonical anagram form
        sort(s.begin(), s.end());
        cnt[s]++;
    }

    long long ans = 0;
    // For each group of anagrams, count the number of pairs
    for (const auto& p : cnt) {
        long long c = p.second;
        ans += c * (c - 1) / 2;
    }

    cout << ans << '\n';
    return 0;
}
