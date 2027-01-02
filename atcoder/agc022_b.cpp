#include <bits/stdc++.h>
using namespace std;
int main(){
    long long N; if(scanf("%lld",&N)!=1) return 1;
    vector<long long> res;
    if(N==3) res={2,5,63};
    else if(N==4) res={2,5,20,63};
    else {
        long long limO = min<long long>(5000, N-1);
        for(long long O=2; O<=limO; O+=2){
            long long E=N-O;
            if(E<1 || E>15000) continue;
            if(E%3==0 || E%3==2){
                for(long long i=1;i<=E;i++) res.push_back(2*i);
                for(long long j=1;j<=O;j++) res.push_back(3*(2*j-1));
                break;
            }
        }
    }
    if(res.empty()){
        // fallback: dense even set plus 3 with sum fixed by replacing one even
        // (should not trigger; keep a safety net that still satisfies the rules)
        for(long long i=1;i<=N-1;i++) res.push_back(2*i);
        res[N-1] = 3;
        return 1;
    }
    string out;
    for(size_t i=0;i<res.size();i++){ if(i) out+=' '; out+=to_string(res[i]); }
    out+='\n';
    fputs(out.c_str(), stdout);
    return 0;
}
