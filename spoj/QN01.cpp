#include <bits/stdc++.h>
using namespace std;

// XOR Game: Find non-empty contiguous subarray with maximum XOR value
int main() {
    int n;
    cin >> n;
    vector<int> a(n);
    for(int i=0;i<n;++i) cin >> a[i];

    int best = -1;
    int bi = 0, bj = 0; // 0-based, will output 1-based

    for(int i=0;i<n;++i) {
        int cur = 0;
        for(int j=i;j<n;++j) {
            cur ^= a[j];
            if(cur > best) {
                best = cur;
                bi = i;
                bj = j;
            }
        }
    }
    cout << best << '\n';
    cout << (bi+1) << ' ' << (bj+1) << '\n';
    return 0;
}
