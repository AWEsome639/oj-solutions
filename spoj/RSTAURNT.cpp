#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
ll SC[9]={1,2,5,20,100,200,400,1000,2000};

bool packBFD(vector<ll> caps, array<ll,9> cnt){
    for(int idx=8; idx>=1; --idx){
        ll x=SC[idx], c=cnt[idx];
        if(c==0) continue;
        sort(caps.begin(), caps.end());
        for(size_t i=0;i<caps.size() && c>0;i++){
            if(caps[i] < x) continue;
            ll t = caps[i]/x;
            if(t>c) t=c;
            caps[i] -= t*x;
            c -= t;
        }
        if(c>0) return false;
    }
    return true;
}
bool packBinByBin(vector<ll> caps, array<ll,9> cnt, bool descending){
    sort(caps.begin(), caps.end(), [&](ll a,ll b){ return descending? a>b : a<b; });
    for(ll cap: caps){
        ll rem=cap;
        for(int idx=8; idx>=1; --idx){
            if(cnt[idx]==0) continue;
            if(rem < SC[idx]) continue;
            ll t = rem / SC[idx];
            if(t > cnt[idx]) t = cnt[idx];
            rem -= t*SC[idx];
            cnt[idx] -= t;
        }
        if(rem<SC[1]) { /* possible no more fit */ }
    }
    for(int idx=1; idx<9; idx++) if(cnt[idx]>0) return false;
    return true;
}
// first-fit / worst-fit style batch variants
bool packFirstFit(vector<ll> caps, array<ll,9> cnt, bool worst){
    for(int idx=8; idx>=1; --idx){
        ll x=SC[idx], c=cnt[idx];
        if(c==0) continue;
        if(worst){
            // repeatedly take from bin with largest remaining capacity (batch approximation)
            sort(caps.begin(), caps.end());
            for(int i=(int)caps.size()-1; i>=0 && c>0; i--){
                if(caps[i]<x) continue;
                ll t=caps[i]/x; if(t>c)t=c;
                caps[i]-=t*x; c-=t;
            }
        } else {
            // first fit in current order
            for(size_t i=0;i<caps.size() && c>0;i++){
                if(caps[i]<x) continue;
                ll t=caps[i]/x; if(t>c)t=c;
                caps[i]-=t*x; c-=t;
            }
        }
        if(c>0) return false;
    }
    return true;
}

int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int cas=1;
    while(true){
        int N; if(!(cin>>N)) break;
        if(N==0) break;
        vector<int> x(N);
        vector<array<ll,10>> c(N);
        ll totalMoney=0;
        array<ll,10> tot{}; tot.fill(0);
        for(int i=0;i<N;i++){
            cin>>x[i];
            for(int j=0;j<10;j++){ cin>>c[i][j]; tot[j]+=c[i][j]; }
            ll val=0; ll den=1;
            // compute initial_i = 1*c1+5*c5+...
            ll denom[10]={1,5,10,25,100,500,1000,2000,5000,10000};
            for(int j=0;j<10;j++) val += c[i][j]*denom[j];
            totalMoney += val;
        }
        ll Tsum=0; for(int v:x) Tsum+=v;
        vector<ll> bins; bins.reserve(N+1);
        for(int i=0;i<N;i++){
            ll val=0; ll denom[10]={1,5,10,25,100,500,1000,2000,5000,10000};
            for(int j=0;j<10;j++) val += c[i][j]*denom[j];
            bins.push_back(val - x[i]);
        }
        bins.push_back(Tsum);
        // pennies residues
        ll P=tot[0], sumr=0;
        for(ll b: bins) sumr += b%5;
        bool ok=false;
        if(P>=sumr && (P-sumr)%5==0){
            ll E=(P-sumr)/5;
            vector<ll> caps; caps.reserve(bins.size());
            for(ll b: bins) caps.push_back((b - (b%5))/5);
            array<ll,9> sc{}; sc.fill(0);
            sc[0] = tot[1] + E;
            int mapIdx[8]={2,5,20,100,200,400,1000,2000};
            // tot indices 2..9 correspond denom 10,25,100,500,1000,2000,5000,10000 -> scaled sizes 2,5,20,100,200,400,1000,2000
            for(int j=2;j<10;j++) sc[j-1] += tot[j];
            ll sumSc=0; for(int j=0;j<9;j++) sumSc += sc[j]*SC[j];
            ll sumCap=0; for(ll c:caps) sumCap+=c;
            if(sumSc==sumCap){
                if(sc[0]>0){
                    ok = packBFD(caps, sc);
                } else {
                    ok = packBFD(caps, sc);
                    if(!ok) ok = packBinByBin(caps, sc, false);
                    if(!ok) ok = packBinByBin(caps, sc, true);
                    if(!ok) ok = packFirstFit(caps, sc, false);
                    if(!ok) ok = packFirstFit(caps, sc, true);
                }
            }
        }
        cout<<"Case "<<cas<<": "<<(ok?"YES":"NO")<<"\n";
        cas++;
    }
    return 0;
}
