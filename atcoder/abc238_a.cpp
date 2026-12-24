#include <bits/stdc++.h>
using namespace std;
int main() {
    long long n;
    cin >> n;
    // n=1: 2^1=2 > 1 -> Yes. n=2:4=4, n=3:8<9, n=4:16=16 -> No.
    // n>=5: 2^n > n^2 (true at 5: 32>25; induction: 2n^2 >= (n+1)^2 for n>=3).
    if (n == 1 || n >= 5) cout << "Yes\n";
    else cout << "No\n";
    return 0;
}
