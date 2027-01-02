#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int N; cin >> N;
    vector<long long> a(N);
    for (int i=0;i<N;i++) cin >> a[i];
    long long mx = *max_element(a.begin(), a.end());
    int idx = -1, cnt = 0;
    for (int i=0;i<N;i++) if (a[i] == mx){ cnt++; idx = i+1; }
    cout << (cnt == 1 ? idx : -1) << "\n";
    return 0;
}
