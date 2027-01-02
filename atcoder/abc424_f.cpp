#include <bits/stdc++.h>
using namespace std;
int N,sz;
const int NEG=-1, BIG=1e9;
vector<int> mxR,mnL;
void init(int n){sz=1;while(sz<n)sz<<=1;mxR.assign(2*sz,NEG);mnL.assign(2*sz,BIG);}
void setR(int p,int v){p+=sz-1;mxR[p]=v;for(p>>=1;p;p>>=1)mxR[p]=max(mxR[2*p],mxR[2*p+1]);}
void setL(int p,int v){p+=sz-1;mnL[p]=v;for(p>>=1;p;p>>=1)mnL[p]=min(mnL[2*p],mnL[2*p+1]);}
int qmax(int l,int r){if(l>r)return NEG;int res=NEG;l+=sz-1;r+=sz;while(l<r){if(l&1)res=max(res,mxR[l++]);if(r&1)res=max(res,mxR[--r]);l>>=1;r>>=1;}return res;}
int qmin(int l,int r){if(l>r)return BIG;int res=BIG;l+=sz-1;r+=sz;while(l<r){if(l&1)res=min(res,mnL[l++]);if(r&1)res=min(res,mnL[--r]);l>>=1;r>>=1;}return res;}
int main(){int Q;scanf("%d %d",&N,&Q);init(N);
 while(Q--){int a,b;scanf("%d %d",&a,&b);if(a>b)swap(a,b);
   bool cross=false;
   if(qmax(a+1,b)>b)cross=true;
   if(qmin(a,b-1)<a)cross=true;
   if(cross)printf("No\n");else{printf("Yes\n");setR(a,b);setL(b,a);} }
 return 0;}
