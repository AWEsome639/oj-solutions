#include <bits/stdc++.h>
using namespace std;
int find(vector<int>&par,int x){while(par[x]!=x){par[x]=par[par[x]];x=par[x];}return x;}
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N,M;cin>>N>>M;vector<int> par(N+1);for(int i=1;i<=N;i++)par[i]=i;
vector<long long> col(N+1,0);vector<char> has(N+1,0);
for(int i=0;i<M;i++){int u,v;long long c;cin>>u>>v>>c;int ru=find(par,u),rv=find(par,v);
 if(ru!=rv)par[rv]=ru;int r=find(par,ru);col[r]=c;has[r]=1;}
unordered_set<long long> st;
for(int i=1;i<=N;i++){int r=find(par,i);if(has[r])st.insert(col[r]);}
cout<<st.size()<<"\n";return 0;}
