#include <cstdio>
#include <vector>
#include <algorithm>
typedef long long ll;
const ll MOD = 998244353LL;
ll pw(ll b, ll e){ ll r=1%MOD; b%=MOD; while(e>0){ if(e&1) r=r*b%MOD; b=b*b%MOD; e>>=1; } return r; }
int main(){
    int H,W,K;
    if(scanf("%d %d %d",&H,&W,&K)!=3) return 0;
    std::vector<std::vector<std::pair<int,char> > > rows(H+1);
    for(int i=0;i<K;i++){
        int h,w; char buf[8]; scanf("%d %d %s",&h,&w,buf);
        rows[h].push_back(std::make_pair(w, buf[0]));
    }
    for(int h=1;h<=H;h++) std::sort(rows[h].begin(), rows[h].end());
    const ll INV3 = 332748118LL;
    const ll EMPTYW = (2*INV3)%MOD;
    std::vector<ll> cur(W+2,0), nxt(W+2,0);
    cur[1]=1;
    ll total=0;
    for(int i=1;i<=H;i++){
        for(int j=1;j<=W+1;j++) nxt[j]=0;
        size_t ptr=0;
        size_t npre = rows[i].size();
        for(int j=1;j<=W;j++){
            ll v = cur[j];
            while(ptr<npre && rows[i][ptr].first < j) ptr++;
            char c=0;
            if(ptr<npre && rows[i][ptr].first==j) c = rows[i][ptr].second;
            if(i==H && j==W){ total = v; cur[j]=0; break; }
            ll wR, wD;
            if(c==0){ wR=EMPTYW; wD=EMPTYW; }
            else if(c=='R'){ wR=1; wD=0; }
            else if(c=='D'){ wR=0; wD=1; }
            else { wR=1; wD=1; }
            if(v){
                if(j<W && wR) cur[j+1] = (cur[j+1] + v*wR) % MOD;
                if(i<H && wD) nxt[j] = (nxt[j] + v*wD) % MOD;
            }
            cur[j]=0;
        }
        cur = nxt;
    }
    ll cells = (ll)H*(ll)W - K;
    ll ans = total % MOD * pw(3, cells) % MOD;
    printf("%lld\n", ans);
    return 0;
}
