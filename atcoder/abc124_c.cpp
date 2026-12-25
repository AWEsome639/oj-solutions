#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    string S;
    cin >> S;
    int n = S.size();

    // Pattern 1: start with '0', alternate '0','1','0',...
    // Pattern 2: start with '1', alternate '1','0','1',...
    int cnt1 = 0, cnt2 = 0;
    for (int i = 0; i < n; ++i) {
        char expected1 = (i % 2 == 0) ? '0' : '1';
        char expected2 = (i % 2 == 0) ? '1' : '0';
        if (S[i] != expected1) cnt1++;
        if (S[i] != expected2) cnt2++;
    }
    cout << min(cnt1, cnt2) << endl;
    return 0;
}
