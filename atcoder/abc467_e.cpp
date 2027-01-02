#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){ ios::sync_with_stdio(false); cin.tie(nullptr);
    int N; ll M;
    if(!(cin>>N>>M)) return 0;
    vector<ll> A(N);
    for(int i=0;i<N;i++) cin>>A[i];
    vector<ll> B(N>1?N-1:0);
    for(int i=0;i<N-1;i++) cin>>B[i];
    // c_i = s_i*c_1 + t_i (mod M)
    vector<int> sgn(N); vector<ll> ts(N), dd(N);
    sgn[0]=1; ts[0]=0;
    for(int i=1;i<N;i++){ sgn[i]=-sgn[i-1]; ts[i]=((B[i-1]-ts[i-1])%M+M)%M; }
    for(int i=0;i<N;i++) dd[i]=((ts[i]-A[i])%M+M)%M;
    ll cntE=0,cntO=0, Sd=0;
    vector<ll> evO, evE;
    for(int i=0;i<N;i++){
        Sd+=dd[i];
        if(sgn[i]==1){ cntE++; evE.push_back(M-dd[i]); }   // cntE(c) counts M-d <= c
        else { evO.push_back(dd[i]+1); }                    // cntO(c) counts d+1 <= c
    }
    // start at c=0: cntO=0, cntE = #{M-d<=0} = 0 since d<=M-1
    cntO = 0; cntE = 0;
    sort(evO.begin(),evO.end());
    sort(evE.begin(),evE.end());
    ll slope = (ll)(count(sgn.begin(),sgn.end(),1)) - (ll)(count(sgn.begin(),sgn.end(),-1));
    vector<ll> cand; cand.push_back(0);
    for(ll v:evO) if(v>=0 && v<=M-1) cand.push_back(v);
    for(ll v:evE) if(v>=0 && v<=M-1) cand.push_back(v);
    sort(cand.begin(),cand.end()); cand.erase(unique(cand.begin(),cand.end()),cand.end());
    ll best=LLONG_MAX;
    size_t po=0,pe=0;
    for(ll c: cand){
        while(po<evO.size() && evO[po]<=c){ cntO++; po++; }
        while(pe<evE.size() && evE[pe]<=c){ cntE++; pe++; }
        ll cost = slope*c + Sd + M*cntO - M*cntE;
        if(cost<best) best=cost;
    }
    cout<<best<<endl;
    return 0;
}
