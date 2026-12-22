#include <bits/stdc++.h>
using namespace std;
int main(){int N;if(scanf("%d",&N)!=1)return 0;size_t NN=(size_t)N*N;vector<int> A(NN,0);
 for(int i=0;i<N;i++)for(int j=i+1;j<N;j++){int x;scanf("%d",&x);A[(size_t)i*N+j]=x;A[(size_t)j*N+i]=x;}
 vector<int> dep(N);for(int v=0;v<N;v++)dep[v]=A[v];
 vector<int> order(N-1);for(int i=0;i<N-1;i++)order[i]=i+1;
 sort(order.begin(),order.end(),[&](int a,int b){return dep[a]<dep[b];});
 vector<vector<pair<int,int>>> adj(N);vector<char> built(N,0);built[0]=1;
 for(size_t oi=0;oi<order.size();oi++){int v=order[oi];int best=-1;
   for(int q=0;q<N;q++){if(!built[q])continue;if(dep[q]>=dep[v])continue;if(A[(size_t)q*N+v]==dep[v]-dep[q]){if(best<0||dep[q]>dep[best])best=q;}}
   if(best<0){puts("No");return 0;}
   int w=dep[v]-dep[best];if(w<=0){puts("No");return 0;}
   adj[v].push_back(make_pair(best,w));adj[best].push_back(make_pair(v,w));built[v]=1;
 }
 // verify all distances
 vector<long long> dist(N);vector<int> par(N);
 for(int s=0;s<N;s++){
   for(int i=0;i<N;i++){dist[i]=-1;}dist[s]=0;
   vector<int> st;st.push_back(s);
   while(!st.empty()){int u=st.back();st.pop_back();for(size_t k=0;k<adj[u].size();k++){int to=adj[u][k].first;if(dist[to]!=-1)continue;dist[to]=dist[u]+adj[u][k].second;st.push_back(to);}}
   for(int v=0;v<N;v++){if(v==s)continue;if(dist[v]!=A[(size_t)s*N+v]){puts("No");return 0;}}
 }
 puts("Yes");return 0;}
