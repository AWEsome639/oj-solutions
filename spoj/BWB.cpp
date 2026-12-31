#include <bits/stdc++.h>
using namespace std;
static const int MOD=1000000007;
static const int MAXN=10000, MAXK=100;
static int tbl[MAXK+1][MAXN+1];
static int prefx[MAXN+1]; /* prefx[i] = sum_{j<=i} a[j] (mod MOD) */
static char ibuf[1<<24], *ip=ibuf, *iend=ibuf;
static inline int rdint(){
    int x=0;
    while(ip<iend && (*ip<'0'||*ip>'9')) ++ip;
    while(ip<iend && *ip>='0'&&*ip<='9'){ x=x*10+(*ip-'0'); ++ip; }
    return x;
}
int main(){
    size_t n=fread(ibuf,1,sizeof(ibuf),stdin); iend=ibuf+n; ip=ibuf;
    for(int K=1;K<=MAXK;K++){
        int *a=tbl[K];
        a[0]=1; prefx[0]=1;
        for(int m=1;m<MAXN;m++){
            long long s=prefx[m-1];
            if(m-K-1>=0) s-=prefx[m-K-1];
            if(m<K) s+=1;
            s%=MOD; if(s<0) s+=MOD;
            a[m]=(int)s;
            prefx[m]=(int)((prefx[m-1]+s)%MOD);
        }
    }
    int T=rdint();
    static char out[1<<24]; size_t o=0;
    for(int t=0;t<T;t++){
        int N=rdint(), KK=rdint();
        int v=tbl[KK][N-1];
        char digs[12]; int dn=0;
        if(v==0) digs[dn++]='0';
        while(v>0){ digs[dn++]=(char)('0'+v%10); v/=10; }
        while(dn>0) out[o++]=digs[--dn];
        out[o++]='\n';
    }
    fwrite(out,1,o,stdout);
    return 0;
}
