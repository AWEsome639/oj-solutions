// ANARC08D - Adding up Triangles
// Triangular grid of side N: row r (1..N) has 2r-1 unit triangles,
// p odd = up-pointing, p even = down-pointing.
// Up triangle with apex (r,p) of side k covers band r+j, positions [p, p+2j].
// Down triangle with apex (r,p) (p even) of side k covers band r-j,
// positions [p-2j, p].
#include <bits/stdc++.h>
using namespace std;

static long long rowv[405][805];
static long long rowpf[405][805]; // prefix sums per row (1-based positions)
static long long acc[405][805];

int main(){
    int N; int tc=0;
    while(scanf("%d",&N)==1){
        if(N==0) break;
        for(int r=1;r<=N;r++){
            int w=2*r-1;
            rowpf[r][0]=0;
            for(int p=1;p<=w;p++){
                long long x; scanf("%lld",&x);
                rowv[r][p]=x;
                rowpf[r][p]=rowpf[r][p-1]+x;
            }
        }
        long long best=LLONG_MIN;
        // up triangles: accumulate by growing side k
        for(int r=1;r<=N;r++){
            int w=2*r-1;
            for(int p=1;p<=w;p+=2) acc[r][p]=rowv[r][p];
            if(r>=1){ for(int p=1;p<=w;p+=2) best=max(best,acc[r][p]); }
        }
        for(int k=2;k<=N;k++){
            for(int r=1;r+k-1<=N;r++){
                int w=2*r-1;
                int rr=r+k-1;
                for(int p=1;p<=w;p+=2){
                    int hi=p+2*(k-1);
                    long long seg=rowpf[rr][hi]-rowpf[rr][p-1];
                    acc[r][p]+=seg;
                    if(acc[r][p]>best) best=acc[r][p];
                }
            }
        }
        // down triangles
        for(int r=1;r<=N;r++){
            int w=2*r-1;
            for(int p=2;p<=w;p+=2) acc[r][p]=rowv[r][p];
            for(int p=2;p<=w;p+=2) best=max(best,acc[r][p]);
        }
        for(int k=2;k<=N;k++){
            for(int r=k;r<=N;r++){
                int lo=2*k, hi=2*r-2*k;
                for(int p=lo;p<=hi;p+=2){
                    int band=r-k+1;
                    int a=p-2*(k-1);
                    long long seg=rowpf[band][p]-rowpf[band][a-1];
                    acc[r][p]+=seg;
                    if(acc[r][p]>best) best=acc[r][p];
                }
            }
        }
        printf("%d. %lld\n",++tc,best);
    }
    return 0;
}
