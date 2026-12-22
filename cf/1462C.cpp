#include <bits/stdc++.h>
using namespace std;

int main() {
    int t; cin >> t;
    while(t--) {
        int x; cin >> x;
        vector<int> digits;
        int d = 9;
        int sum = x;
        while(sum > 0 && d > 0) {
            if(sum >= d) {
                digits.push_back(d);
                sum -= d;
            }
            d--;
        }
        if(sum > 0) {
            cout << -1 << "\n";
        } else {
            reverse(digits.begin(), digits.end());
            for(int num : digits) cout << num;
            cout << "\n";
        }
    }
    return 0;
}