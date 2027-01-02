#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; if(!(cin>>N)) return 0;
    vector<long long> a(N);
    for(int i=0;i<N;i++) cin>>a[i];
    sort(a.begin(), a.end());
    long long neg = a[0], pos = a[N-1];
    vector<pair<long long,long long>> ops;
    for(int i=1;i<=N-2;i++){
        if(a[i] >= 0){ ops.push_back({neg, a[i]}); neg -= a[i]; }
        else { ops.push_back({pos, a[i]}); pos -= a[i]; }
    }
    ops.push_back({pos, neg});
    long long M = pos - neg;
    cout << M << "\n";
    for(auto &pr : ops) cout << pr.first << " " << pr.second << "\n";
    return 0;
}
