#include <bits/stdc++.h>
using namespace std;
int main(){int N;scanf("%d",&N);
 vector<vector<int>> g(N+1);
 for(int i=0;i<N-1;i++){int a,b;scanf("%d %d",&a,&b);g[a].push_back(b);g[b].push_back(a);}
 vector<int> col(N+1,-1);vector<int> st;st.push_back(1);col[1]=0;
 while(!st.empty()){int v=st.back();st.pop_back();for(int to:g[v])if(col[to]<0){col[to]=col[v]^1;st.push_back(to);}}
 vector<int> z,o;for(int i=1;i<=N;i++){if(col[i]==0)z.push_back(i);else o.push_back(i);}
 vector<int>&v=(z.size()>=o.size())?z:o;
 vector<int> res(v.begin(),v.begin()+N/2);
 for(size_t i=0;i<res.size();i++)printf("%d%c",res[i],i+1==res.size()?'\n':' ');
 return 0;}
