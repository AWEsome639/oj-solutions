#include <bits/stdc++.h>
using namespace std;
int main(){
    int M; long long K;
    if(!(cin>>M>>K)) return 0;
    long long P=1LL<<M;
    if(K>=P || (M==1&&K==1)){ cout<<-1<<"\n"; return 0; }
    vector<long long> a;
    if(K==0){
        for(long long v=0;v<P;v++) a.push_back(v);
        for(long long v=P-1;v>=0;v--) a.push_back(v);
    } else {
        for(long long v=0;v<P;v++) if(v!=K) a.push_back(v);
        a.push_back(K);
        for(long long v=P-1;v>=0;v--) if(v!=K) a.push_back(v);
        a.push_back(K);
    }
    for(size_t i=0;i<a.size();i++){ if(i) cout<<" "; cout<<a[i]; }
    cout<<"\n";
    return 0;
}
