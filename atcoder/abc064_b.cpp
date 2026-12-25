#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Read number of houses
    int N;
    cin >> N;
    vector<int> a(N);
    for(int i = 0; i < N; ++i) {
        cin >> a[i];
    }
    // Find minimum and maximum coordinates
    int mn = *min_element(a.begin(), a.end());
    int mx = *max_element(a.begin(), a.end());
    // The minimal distance is the difference between max and min
    cout << (mx - mn) << endl;
    return 0;
}
