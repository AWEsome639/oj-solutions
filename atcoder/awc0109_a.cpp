#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int N; long long S, K; cin >> N >> S >> K;
    long long sum = 0;
    for (int i=0;i<N;i++){ long long d; cin >> d; sum += d; }
    long long ans = S + K + sum + (long long)(N-1)*K;
    cout << ans << "\n";
    return 0;
}
