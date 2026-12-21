#include <bits/stdc++.h>
using namespace std;
static char buf[1<<20]; static int idx_=0,size_=0;
static inline int gc(){ if(idx_>=size_){ size_=fread(buf,1,1<<20,stdin); idx_=0; if(size_==0) return -1; } return buf[idx_++]; }
int main(){ int c; do{ c=gc(); }while(c<=' '&&c!=-1); int n=0; while(c>' '){ n=n*10+(c-'0'); c=gc(); } int k=0; do{ c=gc(); }while(c<=' '&&c!=-1); while(c>' '){ k=k*10+(c-'0'); c=gc(); } int cnt=0; for(int i=0;i<n;i++){ int t=0; do{ c=gc(); }while(c<=' '&&c!=-1); while(c>' '){ t=t*10+(c-'0'); c=gc(); } if(t%k==0) cnt++; } printf("%d\n",cnt); return 0; }
