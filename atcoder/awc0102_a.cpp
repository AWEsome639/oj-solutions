#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int N; cin >> N;
    for (int i=0;i<N;i++){
        long long H, M; cin >> H >> M;
        long long tot = 60LL*H + M;
        long long m = tot % 60;
        long long h = (tot / 60) % 24;
        long long d = tot / 1440;
        cout << d << " " << h << " " << m << "\n";
    }
    return 0;
}
