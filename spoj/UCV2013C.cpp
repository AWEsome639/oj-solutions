#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long D, F, B, M;
    while (cin >> D >> F >> B >> M) {
        if (D == 0 && F == 0 && B == 0 && M == 0) break;
        long long P = F * (F + 1) / 2 + 1;
        long long cost = P * B;
        if (cost + M > D) {
            cout << "The firm is trying to bankrupt Farmer Cream by " << (cost + M - D) << " Bsf.\n";
        } else {
            cout << "Farmer Cream will have " << (D - cost) << " Bsf to spend.\n";
        }
    }
    return 0;
}
