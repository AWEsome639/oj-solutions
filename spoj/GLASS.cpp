#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;

struct Trip { int k, a, b, c; };
static Trip tr[400000];
static int usedMask;

static int chosen[4][3];
static int usedNums[16];
static int nu;
static long long effort;
static long long effortCap;

static bool hasNum(int v){
    for(int i=0;i<nu;i++) if(usedNums[i]==v) return 1;
    return 0;
}

// backtrack over [lo,hi) picking 4 disjoint triples
static bool rec(int lo, int hi, int depth){
    if(depth==4) return true;
    if(hi-lo < 4-depth) return false;
    if(++effort > effortCap) return false;
    for(int i=lo;i<=hi-(4-depth);i++){
        int a=tr[i].a, b=tr[i].b, c=tr[i].c;
        if(hasNum(a)||hasNum(b)||hasNum(c)) continue;
        usedNums[nu++]=a; usedNums[nu++]=b; usedNums[nu++]=c;
        chosen[depth][0]=a; chosen[depth][1]=b; chosen[depth][2]=c;
        if(rec(i+1,hi,depth+1)) return true;
        nu-=3;
    }
    return false;
}

int main(){
    int N;
    if(scanf("%d",&N)!=1) return 0;
    int m=0;
    for(int a=1;a<=N;a++){
        for(int b=a+1;b<=N;b++){
            int c=N-a-b;
            if(c<=b || c>N) continue;
            tr[m].k = a*a+b*b+c*c;
            tr[m].a=a; tr[m].b=b; tr[m].c=c;
            m++;
        }
    }
    sort(tr, tr+m, [](const Trip&x, const Trip&y){ return x.k < y.k; });
    effortCap = 3000000;
    for(int i=0;i<m;){
        int j=i;
        while(j<m && tr[j].k==tr[i].k) j++;
        if(j-i>=4){
            nu=0; effort=0;
            if(rec(i,j,0)){
                for(int d=0;d<4;d++) printf("%d %d %d\n", chosen[d][0], chosen[d][1], chosen[d][2]);
                return 0;
            }
        }
        i=j;
    }
    printf("-1\n");
    return 0;
}
