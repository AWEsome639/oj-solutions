#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int N; cin >> N;
    long long sa=0, sb=0;
    for (int i=0;i<N;i++){ long long a,b; cin >> a >> b; sa += a; sb += b; }
    cout << min(sa, sb) << "\n";
    return 0;
}
