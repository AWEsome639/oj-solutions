#include <bits/stdc++.h>
using namespace std;
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int m,n; long long k;
        scanf("%d %d %lld",&m,&n,&k);
        long long mod=k+1;
        static long long bitcnt[16];
        memset(bitcnt,0,sizeof(bitcnt));
        int maxb=0;
        while((1LL<<maxb)<=max(m,n)) maxb++;
        for(int i=0;i<m;i++){
            for(int j=0;j<n;j++){
                static char s[256];
                scanf("%255s",s);
                long long r=0;
                for(char *p=s;*p;p++) r=(r*10+(*p-'0'))%mod;
                if(r==0) continue;
                int vi=i, vj=j;
                for(int b=0;b<maxb;b++){
                    int c=((vi>>b)&1)+((vj>>b)&1);
                    if(c) bitcnt[b]=(bitcnt[b]+r*c)%mod;
                }
            }
        }
        bool zero=true;
        while(maxb>0 && bitcnt[maxb-1]==0) maxb--;
        for(int b=0;b<16;b++) if(bitcnt[b]) {zero=false;break;}
        puts(zero?"SmartFrog Wins!.":"SensibleFrog Wins!.");
    }
    return 0;
}
