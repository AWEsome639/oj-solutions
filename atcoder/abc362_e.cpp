#include <bits/stdc++.h>
using namespace std;
const long long MOD=998244353;
long long A[85];
int main(){
    int N; scanf("%d",&N);
    for(int i=0;i<N;i++) scanf("%lld",&A[i]);
    vector<long long> res;
    res.push_back(N%MOD);
    res.push_back((long long)N*(N-1)/2%MOD);
    vector<map<long long,long long>> cur(N);
    for(int j=0;j<N;j++) for(int i=0;i<j;i++) cur[j][A[j]-A[i]]++;
    vector<map<long long,long long>> nxt(N);
    for(int k=3;k<=N;k++){
        for(int j=0;j<N;j++) nxt[j].clear();
        for(int j=0;j<N;j++) for(int i=0;i<j;i++){
            long long d=A[j]-A[i];
            auto it=cur[i].find(d);
            if(it!=cur[i].end()) nxt[j][d]=(nxt[j][d]+it->second)%MOD;
        }
        long long tot=0;
        for(int j=0;j<N;j++) for(auto &kv:nxt[j]) tot=(tot+kv.second)%MOD;
        res.push_back(tot);
        swap(cur,nxt);
    }
    for(int k=0;k<N;k++) printf("%lld%c",res[k],k==N-1?'\n':' ');
    return 0;
}
