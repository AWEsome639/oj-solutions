#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int T;
    cin >> T;
    while(T--) {
        int N;
        cin >> N;
        long long sum = 0, x;
        for(int i = 0; i < N; ++i) {
            cin >> x;
            sum += x;
        }
        cout << (sum % N == 0 ? N : N-1) << '\n';
    }
    return 0;
}