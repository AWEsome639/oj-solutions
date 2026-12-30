#include <cstdio>
#include <cstdlib>
#include <cstring>
typedef long long ll;
const ll MOD = 1000000007LL;
int n, M = 0;
int *b;
inline int& at(int i, int j){ return b[(size_t)i*n + j]; }
ll pw(ll a, ll e){ ll r=1; a%=MOD; while(e){ if(e&1) r=r*a%MOD; a=a*a%MOD; e>>=1;} return r; }
int main(){
    b = (int*)malloc(sizeof(int)*501*501);
    while (scanf("%d", &n) == 1){
        int width = 0;
        for (int i=0;i<n;i++) for (int j=0;j<n;j++) { int v; scanf("%d", &v); at(i,j)=v; }
        // detect band: max |i-j| with nonzero
        for (int i=0;i<n;i++) for (int j=0;j<n;j++) { if (at(i,j)!=0) { int d = i>j? i-j : j-i; if (d>width) width=d; } }
        int det = 1;
        for (int i=0;i<n;i++){
            int piv = i, hi = i + 2*width + 1; if (hi >= n) hi = n-1;
            if (at(i,i) % MOD == 0){
                for (int r=i+1;r<=hi;r++){ if (at(r,i) % MOD != 0){ piv = r; break; } }
                if (piv != i){
                    for (int j=i;j<=hi;j++){ int t = at(i,j); at(i,j) = at(piv,j); at(piv,j) = t; }
                    det = (MOD - det) % MOD;
                }
            }
            if (at(i,i) % MOD == 0){ det = 0; break; }
            ll inv = pw((at(i,i)%MOD+MOD)%MOD, MOD-2);
            for (int r=i+1;r<=hi;r++){
                int v = at(r,i);
                if (v % MOD == 0) continue;
                ll f = (ll)((v%MOD+MOD)%MOD) * inv % MOD;
                for (int j=i;j<=hi;j++){
                    ll x = (at(r,j)%MOD+MOD)%MOD - f*((at(i,j)%MOD+MOD)%MOD) % MOD;
                    x %= MOD; if (x<0) x+=MOD;
                    at(r,j) = (int)x;
                }
            }
            det = (ll)det * ((at(i,i)%MOD+MOD)%MOD) % MOD;
        }
        printf("%d\n", det);
    }
    return 0;
}
