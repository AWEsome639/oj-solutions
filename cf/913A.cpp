#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    long long m;
    cin >> n >> m;
    if (n >= 31) {
        cout << m << endl;
    } else {
        cout << m % (1LL << n) << endl;
    }
    return 0;
}