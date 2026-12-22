#include <bits/stdc++.h>
using namespace std;
static const int SZ=1<<25;
static char ib[SZ]; static size_t ipos=0, ilen=0;
static inline int rd(){ int c; for(;;){ if(ipos>=ilen){ ilen=fread(ib,1,SZ,stdin); ipos=0; if(!ilen) return -1; } c=(unsigned char)ib[ipos++]; if(c>' ') break; } int x=0; for(;;){ x=x*10+(c-'0'); if(ipos>=ilen){ ilen=fread(ib,1,SZ,stdin); ipos=0; if(!ilen) break; } c=(unsigned char)ib[ipos]; if(c<=' '||c>'9') break; ipos++; } ipos++; return x; }
static int par[800005], sz[800005];
static int findp(int x){ while(par[x]!=x){ par[x]=par[par[x]]; x=par[x]; } return x; }
int main(){ int n=rd(); if(n<=0) return 0; int m=rd(); for(int i=0;i<n;i++){ par[i]=i; sz[i]=1; } int comp=n; for(int e=0;e<m;e++){ int a=rd(), b=rd(); if(a<0||b<0) break; int ra=findp(a), rb=findp(b); if(ra!=rb){ if(sz[ra]<sz[rb]) swap(ra,rb); par[rb]=ra; sz[ra]+=sz[rb]; comp--; } } printf("%d\n", comp-1); return 0; }
