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
int main(){
    int T=readInt();
    if(T<=0) return 0;
    vector<int> q(T); int mx=0;
    for(int i=0;i<T;i++){ q[i]=readInt(); if(q[i]>mx) mx=q[i]; }
    vector<int> ans(mx+1, 0);
    long double logfact = 0.0L;
    int a=2;
    for(int n=2; a<=mx; n++){
        logfact += logl((long double)n);
        long double h = logfact / (long double)n;
        while(a<=mx && h > logl((long double)a)){
            ans[a]=n;
            a++;
        }
    }
    string out; out.reserve((size_t)T*8);
    for(int i=0;i<T;i++){ out += to_string(ans[q[i]]); out += '\n'; }
    fwrite(out.data(),1,out.size(),stdout);
    return 0;
}
