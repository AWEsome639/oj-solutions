#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int N; long long D, V; cin >> N >> D >> V;
    int cnt = 0;
    for (int i=0;i<N;i++){ long long s; cin >> s; if (s > V) cnt++; }
    cout << cnt << "\n";
    return 0;
}
