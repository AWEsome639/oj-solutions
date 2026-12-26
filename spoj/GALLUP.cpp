#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static ll parseScaled(const string& s, int d){
    ll v=0;
    for(char c: s) if(c!='.') v=v*10+(c-'0');
    return v;
}
int main(){
    int n; int tc=0;
    while(cin>>n){
        if(n==0) break;
        tc++;
        vector<string> toks(n);
        for(int i=0;i<n;i++) cin>>toks[i];
        int d=0;
        size_t dot=toks[0].find('.');
        if(dot!=string::npos) d=(int)(toks[0].size()-dot-1);
        ll ten=1; for(int i=0;i<d;i++) ten*=10;
        ll A=100LL*ten;
        ll den=2*A;
        vector<ll> P(n);
        for(int i=0;i<n;i++) P[i]=parseScaled(toks[i], d);
        int ans=-1;
        for(int N=1; N<=9999; N++){
            ll sumLo=0, sumHi=0;
            bool ok=true;
            for(int i=0;i<n;i++){
                ll numLo=(2*P[i]-1)*(ll)N;
                ll lo;
                if(numLo<=0) lo=0;
                else lo=(numLo+den-1)/den;
                ll numHi=(2*P[i]+1)*(ll)N - 1;
                if(numHi<0){ ok=false; break; }
                ll hi=numHi/den;
                if(hi>N) hi=N;
                if(lo>hi){ ok=false; break; }
                sumLo+=lo; sumHi+=hi;
                if(sumLo>N){ ok=false; break; }
            }
            if(ok && sumLo<=N && N<=sumHi){ ans=N; break; }
        }
        if(ans<0) printf("Case %d: error\n", tc);
        else printf("Case %d: %d\n", tc, ans);
    }
    return 0;
}
