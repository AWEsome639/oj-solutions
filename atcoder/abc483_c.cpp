#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
int cntv[200005];
int main(){int n,m;if(scanf("%d %d",&n,&m)!=2)return 0;
vector<vector<int> > g(n+1);
for(int i=0;i<m;i++){int a,b;scanf("%d %d",&a,&b);cntv[a]++;g[a].push_back(b);}
vector<int> ord(n);for(int i=0;i<n;i++)ord[i]=i+1;
sort(ord.begin(),ord.end(),[&](int x,int y){if(cntv[x]!=cntv[y])return cntv[x]>cntv[y];return x<y;});
vector<int> boostv(n+1,0);vector<int> touched;
for(int k=1;k<=n;k++){
 int bi=-1;long long bv=-1;
 for(int t=0;t<n;t++){int c=ord[t];if(c==k)continue;bi=c;bv=cntv[c];break;}
 touched.clear();
 for(size_t i=0;i<g[k].size();i++){int c=g[k][i];if(boostv[c]==0)touched.push_back(c);boostv[c]++;}
 for(size_t i=0;i<touched.size();i++){int c=touched[i];long long v=(long long)cntv[c]+boostv[c];if(v>bv||(v==bv&&bi==-1)||(v==bv&&c<bi)){bv=v;bi=c;}}
 for(size_t i=0;i<touched.size();i++)boostv[touched[i]]=0;
 printf("%d\n",bi);
}
return 0;}
