#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int N, K; cin >> N >> K;
    long long x = 0;
    for (int i=1;i<=N;i++){ long long v; cin >> v; if (i == K) x = v; }
    cout << (x - 1) << "\n";
    return 0;
}
