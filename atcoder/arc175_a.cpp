#include <bits/stdc++.h>
using namespace std;
const long long MOD=998244353;
int main(){
    int N;
    if(!(cin>>N)) return 0;
    vector<int> P(N+1), pos(N+1,0);
    for(int i=1;i<=N;i++){ cin>>P[i]; pos[P[i]]=i; }
    string S; cin>>S;
    long long ans=0;
    for(int sc=0;sc<2;sc++){
        char need = (sc==0?'L':'R');
        long long prod=1; bool ok=true;
        for(int i=1;i<=N;i++){
            int j = (sc==0) ? (i%N+1) : ((i-2+N)%N+1);
            bool both = pos[j] > pos[i];
            char c = S[i-1];
            if(both){
                if(c!='?' && c!=need){ ok=false; break; }
            } else {
                if(c=='?') prod = prod*2%MOD;
            }
        }
        if(ok) ans=(ans+prod)%MOD;
    }
    printf("%lld\n", ans%MOD);
    return 0;
}
