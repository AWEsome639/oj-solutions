#include <bits/stdc++.h>
using namespace std;
static char ibuf[1<<22]; static int ipos=0, ilen=0;
static inline int gc(){ if(ipos>=ilen){ ilen=(int)fread(ibuf,1,sizeof(ibuf),stdin); ipos=0; if(ilen<=0) return -1;} return ibuf[ipos++]; }
static inline int ri(){ int c=gc(); while(c!='-'&&(c<'0'||c>'9')){ if(c<0) return 0; c=gc(); } int s=0; while(c>='0'&&c<='9'){ s=s*10+(c-'0'); c=gc(); } return s; }
int main(){
    int H=ri(),W=ri();
    vector<int> idx(H*W);
    for(int i=0;i<H*W;i++){ int c=gc(); while(c<'a'||c>'z') c=gc(); idx[i]=c; }
    int Q=ri();
    long long s=0; int ep=1;
    long long sc=0; int ec=1;
    for(int q=0;q<Q;q++){
        int a=ri(), b=ri();
        if(ep==1){ s += a+1; s %= H; ep=-1; } else { s += H - ((a+1)%H); s %= H; ep=1; }
        if(ec==1){ sc += b+1; sc %= W; ec=-1; } else { sc += W - ((b+1)%W); sc %= W; ec=1; }
    }
    string out; out.resize((size_t)H*(W+1));
    size_t p=0;
    for(int i=1;i<=H;i++){
        long long v = (s + (long long)ep*i) % H; if(v<0) v+=H;
        int r = (int)(v==0?H:v) - 1;
        const int* row = &idx[(size_t)r*W];
        for(int j=1;j<=W;j++){
            long long w = (sc + (long long)ec*j) % W; if(w<0) w+=W;
            int cc = (int)(w==0?W:w) - 1;
            out[p++] = (char)row[cc];
        }
        out[p++]='\n';
    }
    fwrite(out.data(),1,p,stdout);
    return 0;
}
