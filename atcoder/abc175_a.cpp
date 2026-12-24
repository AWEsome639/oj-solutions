#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    string S;
    cin >> S;
    int max_cnt = 0; // Maximum consecutive 'R'
    int cnt = 0;     // Current consecutive 'R'
    for (int i = 0; i < 3; ++i) {
        if (S[i] == 'R') {
            cnt++;
            if (cnt > max_cnt) max_cnt = cnt;
        } else {
            cnt = 0;
        }
    }
    cout << max_cnt << endl;
    return 0;
}
