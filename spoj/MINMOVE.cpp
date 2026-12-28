#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string S;
    cin >> S;
    int n = (int)S.size();
    string s2 = S + S;

    int i = 0, j = 1, k = 0;
    while (i < n && j < n && k < n) {
        char a = s2[i + k];
        char b = s2[j + k];
        if (a == b) {
            ++k;
            continue;
        }
        if (a > b) {
            i = i + k + 1;
            if (i <= j) i = j + 1;
        } else {
            j = j + k + 1;
            if (j <= i) j = i + 1;
        }
        k = 0;
    }

    int ans = (i < j) ? i : j;
    cout << ans << "\n";
    return 0;
}
