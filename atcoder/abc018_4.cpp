#include <bits/stdc++.h>
using namespace std;
int main(){
    int N,M,P,Q,R; if(!(cin>>N>>M>>P>>Q>>R)) return 0;
    vector<int> x(R),y(R); vector<long long> z(R);
    for(int i=0;i<R;i++){cin>>x[i]>>y[i]>>z[i]; --x[i]; --y[i];}
    long long best=0;
    int full=1<<N;
    for(int mask=0;mask<full;mask++){
        if(__builtin_popcount((unsigned)mask)!=P) continue;
        vector<long long> man(M,0);
        for(int i=0;i<R;i++) if(mask>>x[i]&1) man[y[i]]+=z[i];
        sort(man.begin(),man.end(),greater<long long>());
        long long s=0; for(int j=0;j<Q;j++) s+=man[j];
        if(s>best) best=s;
    }
    cout<<best<<"\n";
    return 0;
}
