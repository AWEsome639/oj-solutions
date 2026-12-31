#include <bits/stdc++.h>
using namespace std;
typedef unsigned int u32;
typedef unsigned long long u64;
static const u32 MOD = 1000000007u;

static char ibuf[1<<16];
static int ipos=0, ilen=0;
static inline int gc(){ if(ipos==ilen){ ilen=(int)fread(ibuf,1,sizeof(ibuf),stdin); ipos=0; if(ilen<=0) return -1;} return (int)(unsigned char)ibuf[ipos++]; }
static inline bool readInt(u64 &v){ int c=gc(); while(c!=-1 && (c<'0'||c>'9')) c=gc(); if(c==-1) return false; v=0; while(c>='0'&&c<='9'){ v=v*10+(unsigned)(c-'0'); c=gc(); } return true; }

int main(){
    u64 T;
    if(!readInt(T)) return 0;
    string out; out.reserve(1<<20);
    static u32 lo[200005], hi[200005];
    char numbuf[24];
    while(T--){
        u64 a,b,c,n; readInt(a); readInt(b); readInt(c); readInt(n);
        u32 am=(u32)(a%MOD), bm=(u32)(b%MOD), cm=(u32)(c%MOD);
        int ls=0, hs=0;
        lo[0]=1; ls=1;
        unsigned long long sum=1;
        for(u32 i=2;i<=(u32)n;i++){
            u32 m = lo[0];
            u32 f = (u32)(((u64)am*m + (u64)bm*i + cm) % MOD);
            sum += f;
            if(f <= lo[0]){
                // push max-heap into lo
                int k=ls++; lo[k]=f;
                while(k>0){ int p=(k-1)>>1; if(lo[p]<lo[k]){ u32 t=lo[p]; lo[p]=lo[k]; lo[k]=t; k=p; } else break; }
            } else {
                int k=hs++; hi[k]=f;
                while(k>0){ int p=(k-1)>>1; if(hi[p]>hi[k]){ u32 t=hi[p]; hi[p]=hi[k]; hi[k]=t; k=p; } else break; }
            }
            int need=(int)((i+1)>>1);
            while(ls>need){
                u32 v=lo[0]; lo[0]=lo[--ls];
                int k=0; for(;;){ int l=2*k+1; if(l>=ls) break; int r=l+1; int b=(r<ls && lo[r]>lo[l])?r:l; if(lo[b]>lo[k]){ u32 t=lo[b]; lo[b]=lo[k]; lo[k]=t; k=b; } else break; }
                int j=hs++; hi[j]=v;
                while(j>0){ int p=(j-1)>>1; if(hi[p]>hi[j]){ u32 t=hi[p]; hi[p]=hi[j]; hi[j]=t; j=p; } else break; }
            }
            while(ls<need){
                u32 v=hi[0]; hi[0]=hi[--hs];
                int k=0; for(;;){ int l=2*k+1; if(l>=hs) break; int r=l+1; int b=(r<hs && hi[r]<hi[l])?r:l; if(hi[b]<hi[k]){ u32 t=hi[b]; hi[b]=hi[k]; hi[k]=t; k=b; } else break; }
                int j=ls++; lo[j]=v;
                while(j>0){ int p=(j-1)>>1; if(lo[p]<lo[j]){ u32 t=lo[p]; lo[p]=lo[j]; lo[j]=t; j=p; } else break; }
            }
        }
        int k=snprintf(numbuf,sizeof(numbuf),"%llu\n",sum);
        out.append(numbuf,k);
    }
    fwrite(out.data(),1,out.size(),stdout);
    return 0;
}
