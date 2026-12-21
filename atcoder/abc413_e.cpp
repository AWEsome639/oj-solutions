#include <bits/stdc++.h>
using namespace std;
int N; vector<int> P;
vector<int> f(int l,int len){ if(len==1) return vector<int>(1,P[l]); int h=len/2; vector<int> L=f(l,h), R=f(l+h,h);
 vector<int> a; a.reserve(len); a.insert(a.end(),L.begin(),L.end()); a.insert(a.end(),R.begin(),R.end());
 vector<int> b; b.reserve(len); b.insert(b.end(),R.begin(),R.end()); b.insert(b.end(),L.begin(),L.end());
 return (b<a)? b : a; }
int main(){int T;scanf("%d",&T);while(T--){int n;scanf("%d",&n);N=n;int m=1<<n;P.resize(m);for(int i=0;i<m;i++)scanf("%d",&P[i]);vector<int> r=f(0,m);for(int i=0;i<m;i++)printf("%d%c",r[i],i==m-1?'\n':' ');}return 0;}
