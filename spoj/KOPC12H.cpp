#include <cstdio>
#include <cstring>
#include <string>
using namespace std;

char dig[16]; int L;
long long memo[14][200][2][2];

long long rec(int pos,int diff,int tight,int started){
    if(pos==L) return (started && diff>0)?1:0;
    long long &m = memo[pos][diff+95][tight][started];
    if(m!=-1) return m;
    int lim = tight ? (dig[pos]-'0') : 9;
    long long r = 0;
    for(int d=0; d<=lim; d++){
        int nt = (tight && d==lim) ? 1:0;
        int nstarted = started || (d!=0);
        int ndiff = diff;
        if(nstarted) ndiff += (d%2==0) ? d : -d;
        r += rec(pos+1, ndiff, nt, nstarted);
    }
    return m = r;
}

long long cnt(long long x){
    if(x<=0) return 0;
    sprintf(dig, "%lld", x);
    L = strlen(dig);
    memset(memo, -1, sizeof(memo));
    return rec(0,0,1,0);
}

int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){
        long long a,b; scanf("%lld %lld",&a,&b);
        printf("%lld\n", cnt(b)-cnt(a-1));
    }
    return 0;
}
