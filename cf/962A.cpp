#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    vector<int> a(n);
    long long total = 0;
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
        total += a[i];
    }
    long long need = (total + 1) / 2;
    long long sum = 0;
    for (int i = 0; i < n; ++i) {
        sum += a[i];
        if (sum >= need) {
            cout << i + 1 << endl;
            break;
        }
    }
    return 0;
}