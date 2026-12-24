#include <bits/stdc++.h>
using namespace std;

int main() {
    long long N;
    cin >> N;
    const long long LOW = -(1LL << 31);
    const long long HIGH = (1LL << 31) - 1;
    if (N >= LOW && N <= HIGH) {
        cout << "Yes\n";
    } else {
        cout << "No\n";
    }
    return 0;
}
