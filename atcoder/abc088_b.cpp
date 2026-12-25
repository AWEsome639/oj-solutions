#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N;
    cin >> N;
    vector<int> a(N);
    for(int i = 0; i < N; ++i) cin >> a[i];

    // Sort in descending order
    sort(a.rbegin(), a.rend());

    int alice = 0, bob = 0;
    for(int i = 0; i < N; ++i) {
        if(i % 2 == 0) alice += a[i];
        else bob += a[i];
    }
    cout << (alice - bob) << endl;
    return 0;
}
