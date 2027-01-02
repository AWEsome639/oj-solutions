#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; long long L;
    if(!(cin>>N>>L)) return 0;
    vector<long long> a(N+1);
    for(int i=1;i<=N;++i) cin>>a[i];
    // The pair (i,i+1) with a[i]+a[i+1]>=L is untied last; peel the rest from the outside in.
    int k=-1; long long best=-1;
    for(int i=1;i<N;++i){
        if(a[i]+a[i+1]>=L && a[i]+a[i+1]>best){ best=a[i]+a[i+1]; k=i; }
    }
    if(k<0){ cout << "Impossible\n"; return 0; }
    vector<int> ord;
    for(int i=1;i<=k-1;++i) ord.push_back(i);
    for(int i=N-1;i>=k+1;--i) ord.push_back(i);
    ord.push_back(k);
    cout << "Possible\n";
    for(int x:ord) cout << x << "\n";
    return 0;
}
