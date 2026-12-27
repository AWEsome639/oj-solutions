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
    vector<char> isComp(mx+1, 0);
    vector<int> pi(mx+1, 0);
    if(mx>=0) isComp[0]=1;
    if(mx>=1) isComp[1]=1;
    for(int i=2; (long long)i*i<=mx; i++){
        if(!isComp[i]){
            for(long long j=(long long)i*i; j<=mx; j+=i) isComp[(int)j]=1;
        }
    }
    for(int i=1;i<=mx;i++){
        pi[i]=pi[i-1] + (i>=2 && !isComp[i] ? 1 : 0);
    }
    string out; out.reserve((size_t)T*8);
    for(int i=0;i<T;i++){
        int n=q[i];
        int ans = pi[n] - pi[n/2];
        out += to_string(ans); out += '\n';
    }
    fwrite(out.data(),1,out.size(),stdout);
    return 0;
}
