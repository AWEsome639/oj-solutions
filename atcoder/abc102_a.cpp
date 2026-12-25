#include <bits/stdc++.h>
using namespace std;

int main() {
    long long N;
    cin >> N;
    long long ans = (N % 2 == 0) ? N : 2LL * N;
    cout << ans << '\n';
    return 0;
}
