#include <bits/stdc++.h>
using namespace std;
static char ibuf[1<<20];
static int ipos=0, ilen=0;
static inline int readInt(){
    if(ipos>=ilen){ ilen=(int)fread(ibuf,1,sizeof(ibuf),stdin); ipos=0; if(ilen<=0) return 0; }
    while(ipos<ilen && (ibuf[ipos]<'0'||ibuf[ipos]>'9')){ ipos++; if(ipos>=ilen){ ilen=(int)fread(ibuf,1,sizeof(ibuf),stdin); ipos=0; if(ilen<=0) return 0; } }
    int x=0;
    while(true){
        while(ipos<ilen && ibuf[ipos]>='0' && ibuf[ipos]<='9'){ x=x*10+(ibuf[ipos]-'0'); ipos++; }
        if(ipos<ilen) break;
        ilen=(int)fread(ibuf,1,sizeof(ibuf),stdin); ipos=0;
        if(ilen<=0) break;
        if(ibuf[0]<'0'||ibuf[0]>'9') break;
    }
    return x;
}
static const int MAXC = 50005;
static int bit[MAXC];
static void add(int i,int v){ for(;i<=MAXC;i+=i&-i) bit[i]+=v; }
static int qsum(int i){ int s=0; for(;i>0;i-=i&-i) s+=bit[i]; return s; }
static int par[MAXC];
static int findp(int x){ int r=x; while(par[r]!=r) r=par[r]; while(par[x]!=x){ int nx=par[x]; par[x]=r; x=nx; } return r; }
int main(){
    int T=readInt();
    string out;
    while(T--){
        int n=readInt();
        vector<array<int,3>> iv(n);
        int maxb=0;
        for(int i=0;i<n;i++){
            int a=readInt(), b=readInt(), c=readInt();
            a++; b++;
            iv[i]={b,a,c};
            if(b>maxb) maxb=b;
        }
        sort(iv.begin(), iv.end());
        for(int i=0;i<=maxb+2;i++){ bit[i]=0; par[i]=i; }
        int ans=0;
        for(auto &it: iv){
            int b=it[0], a=it[1], c=it[2];
            int have = qsum(b) - qsum(a-1);
            int need = c - have;
            while(need>0){
                int p = findp(b);
                if(p < a) break;
                add(p,1);
                ans++;
                par[p] = findp(p-1);
                need--;
            }
        }
        out += to_string(ans); out += '\n';
    }
    fwrite(out.data(),1,out.size(),stdout);
    return 0;
}
