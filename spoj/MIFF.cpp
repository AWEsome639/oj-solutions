#include <cstdio>
typedef long long ll;
static ll a[105][210];
int main(){
    ll n,p;
    while(scanf("%lld %lld",&n,&p)==2){
        if(n==0&&p==0) break;
        for(ll i=0;i<n;i++) for(ll j=0;j<2*n;j++) a[i][j]=0;
        for(ll i=0;i<n;i++) for(ll j=0;j<n;j++){ scanf("%lld",&a[i][j]); a[i][j]%=p; }
        for(ll i=0;i<n;i++) a[i][n+i]= (i?0:0)+1%p;
        bool sing=false;
        for(ll c=0;c<n;c++){
            ll piv=-1;
            for(ll r=c;r<n;r++) if(a[r][c]%p){ piv=r; break; }
            if(piv<0){ sing=true; break; }
            for(ll j=0;j<2*n;j++){ ll t=a[c][j]; a[c][j]=a[piv][j]; a[piv][j]=t; }
            // inverse of a[c][c] mod p
            ll inv=1, base=a[c][c]%p, e=p-2;
            while(e>0){ if(e&1) inv=(__int128)inv*base%p; base=(__int128)base*base%p; e>>=1; }
            for(ll j=0;j<2*n;j++) a[c][j]=(__int128)a[c][j]*inv%p;
            for(ll r=0;r<n;r++){
                if(r==c) continue;
                ll f=a[r][c]%p;
                if(!f) continue;
                for(ll j=0;j<2*n;j++) a[r][j]=((a[r][j]-(__int128)f*a[c][j])%p+p)%p;
            }
        }
        if(sing) printf("singular\n");
        else{
            for(ll i=0;i<n;i++){
                for(ll j=0;j<n;j++) printf("%lld%c", a[i][n+j], j+1<n?' ':'\n');
            }
        }
    }
    return 0;
}
