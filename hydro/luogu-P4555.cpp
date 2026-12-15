#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    if (!(cin >> s)) return 0;

    int n = (int)s.size();
    int m = 2 * n + 1;

    // Build the transformed string with separators.
    string t(m, '#');
    for (int i = 0; i < n; ++i) {
        t[2 * i + 1] = s[i];
    }

    // Manacher: rad[i] is the radius including the center.
    vector<int> rad(m);
    int left = 0, right = -1;

    for (int i = 0; i < m; ++i) {
        int k = 1;
        if (i <= right) {
            k = min(rad[left + right - i], right - i + 1);
        }
        while (i - k >= 0 && i + k < m && t[i - k] == t[i + k]) {
            ++k;
        }
        rad[i] = k;
        if (i + k - 1 > right) {
            left = i - k + 1;
            right = i + k - 1;
        }
    }

    vector<int> endLen(m, 0), startLen(m, 0);

    for (int i = 0; i < m; ++i) {
        if (rad[i] <= 1) continue;

        int len = rad[i] - 1;
        int b = i - rad[i] + 1;
        int e = i + rad[i] - 1;

        endLen[e] = max(endLen[e], len);
        startLen[b] = max(startLen[b], len);
    }

    // Extend all shorter palindromes that share the same center.
    for (int e = m - 1; e >= 2; --e) {
        endLen[e - 2] = max(endLen[e - 2], endLen[e] - 2);
    }
    for (int b = 0; b + 2 < m; ++b) {
        startLen[b + 2] = max(startLen[b + 2], startLen[b] - 2);
    }

    int answer = 0;

    // Split after original position i.
    for (int i = 0; i + 1 < n; ++i) {
        int leftPart = endLen[2 * i + 2];
        int rightPart = startLen[2 * i + 2];
        answer = max(answer, leftPart + rightPart);
    }

    cout << answer << '\n';
    return 0;
}
