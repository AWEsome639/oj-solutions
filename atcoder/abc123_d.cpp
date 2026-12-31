#include <bits/stdc++.h>
using namespace std;
vector<long long> topk(vector<long long>&a,vector<long long>&b,int k){
 vector<long long>r;int n=a.size(),m=b.size();
 priority_queue<tuple<long long,int,int>>pq;pq.push(make_tuple(a[0]+b[0],0,0));
 vector<vector<char>> vis(n,vector<char>(m,0));vis[0][0]=1;
 while((int)r.size()<k&&!pq.empty()){long long v;int i,j;tie(v,i,j)=pq.top();pq.pop();r.push_back(v);
  if(i+1<n&&!vis[i+1][j]){vis[i+1][j]=1;pq.push(make_tuple(a[i+1]+b[j],i+1,j));}
  if(j+1<m&&!vis[i][j+1]){vis[i][j+1]=1;pq.push(make_tuple(a[i]+b[j+1],i,j+1));}}
 return r;}
int main(){int x,y,z,k;scanf("%d %d %d %d",&x,&y,&z,&k);
 vector<long long>a(x),b(y),c(z);
 for(auto&v:a)scanf("%lld",&v);for(auto&v:b)scanf("%lld",&v);for(auto&v:c)scanf("%lld",&v);
 sort(a.rbegin(),a.rend());sort(b.rbegin(),b.rend());sort(c.rbegin(),c.rend());
 if(x>(long long)k&&x>k)a.resize(k);if(y>k)b.resize(k);if(z>k)c.resize(k);
 vector<long long>ab=topk(a,b,k);vector<long long>r=topk(ab,c,k);
 for(long long v:r)printf("%lld\n",v);return 0;}
