#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD = 1000000007;

ll N, B;
int pcnt;
vector<ll> prime;
vector<__int128> sp;

vector<ll> w;
vector<int> id1, id2;
vector<__int128> g0, g1;
vector<ll> gP;

int getId(ll x){
    if(x<=B) return id1[x];
    return id2[N/x];
}

void sieve(int lim){
    vector<bool> comp(lim+1,false);
    for(int i=2;i<=lim;i++){
        if(!comp[i]){
            prime.push_back(i);
            for(ll j=(ll)i*i;j<=lim;j+=i) comp[j]=true;
        }
    }
    pcnt=prime.size();
    sp.assign(pcnt+1,0);
    for(int i=0;i<pcnt;i++) sp[i+1]=sp[i]+prime[i];
}

ll primeSum(ll x){
    if(x<2) return 0;
    int i=getId(x);
    __int128 h1=g1[i], h0=g0[i];
    ll res=((ll)(h1%MOD)-(ll)(h0%MOD)+2)%MOD;
    return (res%MOD+MOD)%MOD;
}

vector<ll> f;

ll prefix(ll m){
    if(m<=1) return m%MOD;
    return (f[getId(m)]+1)%MOD;
}

int main(){
    ios::sync_with_stdio(false);
    cin>>N;
    B=(ll)sqrt((double)N);
    sieve((int)B+2);

    for(ll l=1;l<=N;){
        ll q=N/l, r=N/q;
        w.push_back(q);
        l=r+1;
    }
    int cnt=w.size();
    id1.assign(B+2,0);
    id2.assign(B+2,0);
    g0.assign(cnt,0);
    g1.assign(cnt,0);
    for(int i=0;i<cnt;i++){
        ll x=w[i];
        if(x<=B) id1[x]=i; else id2[N/x]=i;
        g0[i]=x-1;
        g1[i]=(__int128)x*(x+1)/2-1;
    }
    for(int i=1;i<=pcnt;i++){
        ll p=prime[i-1];
        for(int j=0;j<cnt && p*p<=w[j];j++){
            ll q=w[j]/p;
            int ix=getId(q);
            g0[j]-= g0[ix]-(i-1);
            g1[j]-= (__int128)p*(g1[ix]-sp[i-1]);
        }
    }
    gP.assign(cnt,0);
    for(int i=0;i<cnt;i++){
        ll h1=(ll)(g1[i]%MOD), h0=(ll)(g0[i]%MOD);
        gP[i]=((h1-h0+2)%MOD+MOD)%MOD;
    }

    f.assign(cnt,0);
    for(int i=0;i<cnt;i++) f[i]=gP[i];

    vector<ll> gpArr(pcnt);
    for(int j=0;j<pcnt;j++) gpArr[j]=gP[getId(prime[j])];

    for(int j=pcnt-1;j>=0;j--){
        ll p=prime[j];
        ll gp=gpArr[j];
        for(int i=0;i<cnt && p*p<=w[i];i++){
            ll x=w[i];
            ll pe=p;
            for(int e=1; pe<=x; e++){
                ll fe=(p^e)%MOD;
                ll y=x/pe;
                int kx=getId(y);
                ll inner = (y>p) ? f[kx]-gp : 0;
                if(inner<0) inner+=MOD;
                f[i]=(f[i]+fe*inner)%MOD;
                if(e>=2) f[i]+=fe;
                pe*=p;
            }
        }
    }

    vector<ll> vals;
    for(ll l=1;l<=N;){
        ll q=N/l, r=N/q;
        vals.push_back(prefix(q));
        l=r+1;
    }
    sort(vals.begin(),vals.end());
    vals.erase(unique(vals.begin(),vals.end()),vals.end());
    ll ans=0;
    for(ll v:vals) ans^=v;
    cout<<ans<<"\n";
    return 0;
}
