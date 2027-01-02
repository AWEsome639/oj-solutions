#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int N, n1;
ll M;
vector<ll> A;
vector<ll> LA, LS, RA, RS;
void fL(int i, ll s, bool blocked){
    if(i==n1){ LA.push_back(s); if(blocked) LS.push_back(s); return; }
    fL(i+1, s, false);
    if(!blocked) fL(i+1, (s + A[i]) % M, true);
}
void fR(int i, ll s, bool blocked, bool firstSel){
    if(i==N){ RA.push_back(s); if(firstSel) RS.push_back(s); return; }
    fR(i+1, s, false, firstSel);
    if(!blocked) fR(i+1, (s + A[i]) % M, true, firstSel || (i==n1));
}
int main(){ ios::sync_with_stdio(false); cin.tie(nullptr);
    if(!(cin>>N>>M)) return 0;
    A.assign(N,0);
    for(int i=0;i<N;i++) cin>>A[i];
    n1 = N/2;
    fL(0,0,false);
    fR(n1,0,false,false);
    sort(LA.begin(),LA.end()); sort(RA.begin(),RA.end());
    sort(LS.begin(),LS.end()); sort(RS.begin(),RS.end());
    ll ans=0;
    for(ll x: LA){
        ll need = (M - x) % M;
        ans += (ll)(upper_bound(RA.begin(),RA.end(),need) - lower_bound(RA.begin(),RA.end(),need));
    }
    for(ll x: LS){
        ll need = (M - x) % M;
        ans -= (ll)(upper_bound(RS.begin(),RS.end(),need) - lower_bound(RS.begin(),RS.end(),need));
    }
    cout<<ans<<endl;
    return 0;
}
