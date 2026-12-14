#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
// POI2010 Sheep: convex polygon triangulation where every triangle contains an
// even number of sheep; count mod m (m not prime, only +,* used).
// Old code computed wedge parities with atan2 + wrap heuristics (fragile near
// angle wrap / collinear) and ignored diagonals passing through a sheep.
// Use rotating calipers with exact cross products: for each sheep and vertex x,
// find y such that cross(p[x],p[y],o) <= 0; toggle parity of fan triangle
// (x, y-1, y). A chord collinear with a sheep is marked forbidden.
// Total sheep is even (2|k), so parity of triangle (i,l,j) equals
// S[i][l]^S[l][j]^S[j][i] where S[x][y] is parity of the cap x->y along CCW
// boundary. Interval DP over circular arcs counts valid triangulations.
struct Pt { ll x, y; };
static inline ll cross(const Pt &a, const Pt &b, const Pt &c){
    return (b.x-a.x)*(c.y-a.y) - (b.y-a.y)*(c.x-a.x);
}
int main(){
    int n,k,m;
    if(scanf("%d %d %d",&n,&k,&m)!=3) return 0;
    vector<Pt> p(n);
    for(int i=0;i<n;i++) scanf("%lld %lld",&p[i].x,&p[i].y);
    vector<Pt> sheep(k);
    for(int i=0;i<k;i++) scanf("%lld %lld",&sheep[i].x,&sheep[i].y);
    // statement gives vertices clockwise; reverse to CCW
    reverse(p.begin(),p.end());
    vector<char> bad((size_t)n*n, 0), tri((size_t)n*n, 0);
    for(int si=0; si<k; ++si){
        const Pt &o=sheep[si];
        int y=1;
        for(int x=0;x<n;x++){
            int guard=0;
            while(cross(p[x],p[y],o)>0 && guard<n){ y++; if(y==n) y=0; guard++; }
            if(cross(p[x],p[y],o)==0){
                bad[(size_t)x*n+y]=1; bad[(size_t)y*n+x]=1;
            }
            tri[(size_t)x*n+y]^=1;
        }
    }
    vector<char> S((size_t)n*n, 0);
    for(int d=2; d<n; d++){
        for(int x=0;x<n;x++){
            int prev=x+d-1; if(prev>=n) prev-=n;
            int y=prev+1; if(y>=n) y-=n;
            S[(size_t)x*n+y] = S[(size_t)x*n+prev] ^ tri[(size_t)x*n+y];
        }
    }
    vector<vector<int>> dp(n, vector<int>(n,0));
    for(int i=0;i+1<n;i++) dp[i][i+1]=1%m;
    for(int d=2; d<n; d++){
        for(int i=0; i+d<n; i++){
            int j=i+d;
            if(bad[(size_t)i*n+j]) continue;
            long long sum=0;
            const char *Si = &S[(size_t)i*n];
            for(int s=1;s<d;s++){
                int l=i+s;
                if(s>1 && bad[(size_t)i*n+l]) continue;
                if(d-s>1 && bad[(size_t)l*n+j]) continue;
                int cnt = (int)(Si[l] ^ S[(size_t)l*n+j] ^ S[(size_t)j*n+i]);
                if(cnt==0){
                    sum += (long long)dp[i][l]*dp[l][j] % m;
                    if(sum >= (1LL<<62)) sum %= m;
                }
            }
            dp[i][j]=(int)(sum % m);
        }
    }
    printf("%d\n", dp[0][n-1] % m);
    return 0;
}
