#include <bits/stdc++.h>
using namespace std;
int main() {
    long long V, T, S, D;
    cin >> V >> T >> S >> D;
    // Ball is at distance D at time D/V (may be non-integer); invisible iff T <= D/V <= S
    bool invisible = (T * V <= D && D <= S * V);
    cout << (invisible ? "No" : "Yes") << endl;
    return 0;
}
