#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int N; long long T; cin >> N >> T;
    long long best = LLONG_MAX;
    for (int i=0;i<N;i++){
        long long A; cin >> A;
        long long k = (T + A - 1) / A;
        long long t = k * A;
        if (t < best) best = t;
    }
    cout << best << "\n";
    return 0;
}
