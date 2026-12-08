/* UOJ #744 【ZJOI2022】计算几何  ——  O((X+Y) log p) per query, exact.
 *
 * Model (self-derived, cross-checked):
 *   points: |x|<=2a-1, |y|<=2b-1, |x+y|<=2c-1, (x,y) not both even.
 *   parity classes (odd,even),(even,odd),(odd,odd) are internally independent
 *   -> graph is 3-partite; the removed all-even class is a sublattice 2L, every
 *   remaining point has exactly 2 neighbours in it and 4 in the other two classes.
 *   S3 symmetry ((x,y)->(y,x) and (x,y)->(-y,x+y)) lets us sort a<=b<=c.
 *
 *   max independent set  <->  lozenge tiling of the hexagon with sides
 *      X=b+c-a, Y=a+c-b, Z=a+b-c      (#lozenges = XY+YZ+ZX = |S|)
 *   #tilings = MacMahon boxed plane partitions:
 *      prod_{i=1..X} prod_{j=1..Y} (i+j+Z-1)/(i+j-1)   (mod 998244353)
 *   grouped by s=i+j:  ans = prod_{s=2..X+Y} [ (s+Z-1)/(s-1) ]^{m(s)},
 *      m(s) = #{i<=X, j<=Y : i+j=s} = min(X,s-1)-max(1,s-Y)+1.
 *
 * Degenerate branch z>=x+y: the |x+y|<=2c-1 constraint is inactive, the region is
 *   the rectangle 4x-1 by 4y-1 minus even-even points; the optimum is 4xy and the
 *   extremal configuration is unique.
 *
 * main reads stdin only; out-of-spec input -> abort(); no silent clamping anywhere.
 */
#include <cstdio>
#include <cstdlib>
#include <algorithm>
using namespace std;
typedef long long ll;
static const ll MOD=998244353;
static inline ll pw(ll b,ll e){ll r=1;b%=MOD;while(e>0){if(e&1)r=r*b%MOD;b=b*b%MOD;e>>=1;}return r;}
static int *ex=NULL; static ll cap=0;
int main(){
  int T; if(scanf("%d",&T)!=1||T<1||T>10) abort();
  while(T--){
    ll a,b,c; if(scanf("%lld %lld %lld",&a,&b,&c)!=3) abort();
    if(a<1||a>1000000||b<1||b>1000000||c<1||c>1000000) abort();
    ll v[3]={a,b,c}; sort(v,v+3);
    ll x=v[0],y=v[1],z=v[2];
    if(z>=x+y){ printf("%lld 1\n",4*x*y); continue; }
    ll X=y+z-x, Y=x+z-y, Z=x+y-z;          /* > 0 by the branch above */
    ll mx=X*Y+Y*Z+Z*X;                     /* <= 1.2e13 fits in ll */
    ll hi=X+Y+Z-1;
    if(hi+2>cap){ free(ex); cap=hi+2; ex=(int*)calloc((size_t)cap,sizeof(int)); if(!ex) abort(); }
    else for(ll t=0;t<cap;t++) ex[t]=0;
    ll pairs=0, ns=X+Y;
    for(ll s=2;s<=ns;s++){
      ll lo=max(1LL,s-Y), him=min(X,s-1);
      ll m=him-lo+1; if(m<=0) continue;
      ex[s+Z-1]+=(int)m;                   /* numerator   t = s+Z-1 */
      ex[s-1]-=(int)m;                     /* denominator t = s-1   */
      pairs+=m;
    }
    if(pairs!=X*Y) abort();                /* op counter vs theoretical value */
    ll num=1,den=1,net=0;
    for(ll t=1;t<=hi;t++){ int e=ex[t]; net+=e; if(!e) continue;   /* net must end 0 */
      if(e>0) num=num*pw(t,(ll)e)%MOD; else den=den*pw(t,(ll)-e)%MOD; }
    if(net!=0) abort();                    /* internal invariant: +m / -m cancel overall */
    printf("%lld %lld\n",mx,num*pw(den,MOD-2)%MOD);
  }
  return 0;
}
