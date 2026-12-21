#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
struct Rect{ll x1,x2,y1,y2;};
int par[1<<15];
int find(int a){while(par[a]!=a){par[a]=par[par[a]];a=par[a];}return a;}
void uni(int a,int b){a=find(a);b=find(b);if(a!=b)par[a]=b;}
int main(){int N;ll X,Y;if(scanf("%d %lld %lld",&N,&X,&Y)!=3)return 0;
 char C[20];ll A[20],B[20];for(int i=0;i<N;i++){char buf[4];scanf("%s %lld %lld",buf,&A[i],&B[i]);C[i]=buf[0];}
 vector<Rect> rs;rs.push_back({0,X,0,Y});
 for(int i=0;i<N;i++){vector<Rect> nr;nr.reserve(rs.size()*2);
  for(auto&r:rs){
   if(C[i]=='X'){ll cut=A[i],b=B[i];
     // part x<cut: x in [x1, min(x2,cut)), y shifted -b
     ll nx2=min(r.x2,cut); if(r.x1<nx2) nr.push_back({r.x1,nx2,r.y1-b,r.y2-b});
     ll nx1=max(r.x1,cut); if(nx1<r.x2) nr.push_back({nx1,r.x2,r.y1+b,r.y2+b});
   } else {ll cut=A[i],b=B[i];
     ll ny2=min(r.y2,cut); if(r.y1<ny2) nr.push_back({r.x1-b,r.x2-b,r.y1,ny2});
     ll ny1=max(r.y1,cut); if(ny1<r.y2) nr.push_back({r.x1+b,r.x2+b,ny1,r.y2});
   }
  }
  rs.swap(nr);
 }
 int R=rs.size();for(int i=0;i<R;i++)par[i]=i;
 // horizontal adjacency: x2 == x1'
 map<ll,vector<int>> endX,startX,endY,startY;
 for(int i=0;i<R;i++){endX[rs[i].x2].push_back(i);startX[rs[i].x1].push_back(i);endY[rs[i].y2].push_back(i);startY[rs[i].y1].push_back(i);}
 for(auto&kv:endX){auto it=startX.find(kv.first);if(it==startX.end())continue;
   auto&va=kv.second;auto&vb=it->second;
   // two-pointer over y intervals
   vector<pair<ll,ll>> a,b;for(int id:va)a.push_back({rs[id].y1,rs[id].y2});for(int id:vb)b.push_back({rs[id].y1,rs[id].y2});
   vector<int> ida=va,idb=vb;
   sort(ida.begin(),ida.end(),[&](int p,int q){return rs[p].y1<rs[q].y1;});
   sort(idb.begin(),idb.end(),[&](int p,int q){return rs[p].y1<rs[q].y1;});
   size_t j=0;
   for(int i2=0;i2<(int)ida.size();i2++){int p=ida[i2];while(j<idb.size()&&rs[idb[j]].y2<=rs[p].y1)j++;size_t k=j;while(k<idb.size()&&rs[idb[k]].y1<rs[p].y2){uni(p,idb[k]);k++;}}
 }
 for(auto&kv:endY){auto it=startY.find(kv.first);if(it==startY.end())continue;
   auto&va=kv.second;auto&vb=it->second;
   sort(va.begin(),va.end(),[&](int p,int q){return rs[p].x1<rs[q].x1;});
   sort(vb.begin(),vb.end(),[&](int p,int q){return rs[p].x1<rs[q].x1;});
   size_t j=0;
   for(int p:va){while(j<vb.size()&&rs[vb[j]].x2<=rs[p].x1)j++;size_t k=j;while(k<vb.size()&&rs[vb[k]].x1<rs[p].x2){uni(p,vb[k]);k++;}}
 }
 map<int,ll> comp;for(int i=0;i<R;i++){comp[find(i)]+= (rs[i].x2-rs[i].x1)*(rs[i].y2-rs[i].y1);}
 vector<ll> sz;for(auto&kv:comp)sz.push_back(kv.second);sort(sz.begin(),sz.end());
 printf("%d\n",(int)sz.size());for(size_t i=0;i<sz.size();i++)printf("%lld%c",sz[i],i+1==sz.size()?'\n':' ');
 return 0;}
