#include <bits/stdc++.h>
using namespace std;
int main(){int N;scanf("%d",&N);vector<int>A(N+1),B(N+1);vector<vector<int>> g(N+1);
 for(int i=1;i<=N;i++){scanf("%d %d",&A[i],&B[i]);if(A[i])g[A[i]].push_back(i);if(B[i])g[B[i]].push_back(i);}
 vector<char> vis(N+1,0);vector<int> st;for(int i=1;i<=N;i++)if(A[i]==0&&B[i]==0){vis[i]=1;st.push_back(i);}
 while(!st.empty()){int u=st.back();st.pop_back();for(size_t k=0;k<g[u].size();k++){int v=g[u][k];if(!vis[v]){vis[v]=1;st.push_back(v);}}}
 int c=0;for(int i=1;i<=N;i++)c+=vis[i];printf("%d\n",c);return 0;}
