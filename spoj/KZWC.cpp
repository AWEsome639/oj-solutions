#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int T;
    cin >> T;
    while (T--) {
        int Y;
        string s;
        cin >> Y >> s;
        int sum = 0;
        for (char c : s) {
            int k = c - 'A';
            int enter = 2001 + k;
            int pass = 2005 + k;
            if (Y <= pass) {
                sum += (Y - enter) * (Y - enter);
            } else {
                sum += (Y - pass) * (Y - pass);
            }
        }
        cout << sum << endl;
    }
    return 0;
}
