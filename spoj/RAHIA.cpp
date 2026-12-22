#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<long long> a(n), b(n);
    for(int i = 0; i < n; ++i) cin >> a[i];
    b[n-1] = a[n-1];
    for(int i = n-2; i >= 0; --i) {
        b[i] = min(a[i], b[i+1]-1);
    }
    for(int i = 0; i < n; ++i) {
        if(b[i] < 0) {
            cout << "NO\n";
            return 0;
        }
    }
    cout << "YES\n";
    return 0;
}