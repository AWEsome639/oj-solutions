#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    int p = 2;
    while (n % p != 0) {
        ++p;
    }
    cout << n / p << "\n";
    return 0;
}
