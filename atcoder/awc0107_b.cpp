#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int N, M, K; cin >> N >> M >> K;
    vector<long long> a;
    a.reserve(N+M);
    for (int i=0;i<N;i++){ long long x; cin >> x; a.push_back(x); }
    for (int j=0;j<M;j++){ long long x; cin >> x; a.push_back(x); }
    sort(a.begin(), a.end(), greater<long long>());
    long long sum = 0;
    for (int i=0;i<K;i++) sum += a[i];
    cout << sum << "\n";
    return 0;
}
