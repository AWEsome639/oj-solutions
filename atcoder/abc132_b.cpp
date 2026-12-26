#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int n;
    cin >> n;
    vector<int> p(n);
    for(int i = 0; i < n; ++i) {
        cin >> p[i];
    }
    int ans = 0;
    // Check for each i (1 < i < n)
    for(int i = 1; i < n - 1; ++i) {
        // Collect the three numbers
        vector<int> a = {p[i-1], p[i], p[i+1]};
        sort(a.begin(), a.end());
        // If p[i] is the second smallest
        if(p[i] == a[1]) {
            ++ans;
        }
    }
    cout << ans << endl;
    return 0;
}
