#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
typedef long long ll;
static const ll MOD1=1000000007LL, MOD2=1000000009LL, BASE=911382323LL;
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    string out;
    while(T--){
        int N,K; scanf("%d %d",&N,&K);
        static char buf[100005];
        scanf("%s",buf);
        string s(buf);
        vector<ll> p1(N+1),p2(N+1),h1(N+1),h2(N+1);
        p1[0]=p2[0]=1;
        for(int i=1;i<=N;i++){
            p1[i]=(ll)((__int128)p1[i-1]*BASE%MOD1);
            p2[i]=(ll)((__int128)p2[i-1]*BASE%MOD2);
        }
        for(int i=0;i<N;i++){
            ll c=(unsigned char)s[i];
            h1[i+1]=(h1[i]*BASE + c)%MOD1;
            h2[i+1]=(h2[i]*BASE + c)%MOD2;
        }
        vector<ull> vals; vals.reserve(N-K+1);
        for(int i=0;i+K<=N;i++){
            ll a=(h1[i+K] - (ll)((__int128)h1[i]*p1[K]%MOD1))%MOD1; if(a<0) a+=MOD1;
            ll b=(h2[i+K] - (ll)((__int128)h2[i]*p2[K]%MOD2))%MOD2; if(b<0) b+=MOD2;
            vals.push_back((ull)a<<32 | (ull)b);
        }
        sort(vals.begin(), vals.end());
        vals.erase(unique(vals.begin(), vals.end()), vals.end());
        out += to_string((int)vals.size()); out += '\n';
    }
    fwrite(out.data(),1,out.size(),stdout);
    return 0;
}
