#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll INF=4e18;
int main(){int N,M;if(scanf("%d %d",&N,&M)!=2)return 0;vector<int> head(N+1,-1),nxt(2*M),to(2*M);int ec=0;auto add=[&](int u,int v){to[ec]=v;nxt[ec]=head[u];head[u]=ec++;};
 for(int i=0;i<M;i++){int u,v;scanf("%d %d",&u,&v);add(u,v);add(v,u);}
 static char S[200005];scanf("%s",S);
 vector<ll> d1(N+1,INF),d2(N+1,INF);vector<int> s1(N+1,-1),s2(N+1,-1);
 typedef tuple<ll,int,int> T3; priority_queue<T3,vector<T3>,greater<T3>> pq;
 auto inset=[&](int v,ll d,int s)->bool{
   if(s1[v]==s){ if(d<d1[v]){d1[v]=d;return true;} return false; }
   if(s2[v]==s){ if(d<d2[v]){ d2[v]=d; if(d2[v]<d1[v]){swap(d1[v],d2[v]);swap(s1[v],s2[v]);} return true;} return false; }
   if(d<d1[v]){ d2[v]=d1[v]; s2[v]=s1[v]; d1[v]=d; s1[v]=s; return true; }
   if(d<d2[v]){ d2[v]=d; s2[v]=s; return true; }
   return false;
 };
 for(int v=1;v<=N;v++) if(S[v-1]=='S'){ if(inset(v,0,v)) pq.push(make_tuple(0LL,v,v)); }
 while(!pq.empty()){ auto t=pq.top();pq.pop(); ll d=get<0>(t); int u=get<1>(t),s=get<2>(t);
   bool valid=(s==s1[u]&&d==d1[u])||(s==s2[u]&&d==d2[u]); if(!valid) continue;
   for(int e=head[u];e!=-1;e=nxt[e]){ int w=to[e]; if(inset(w,d+1,s)) pq.push(make_tuple(d+1,w,s)); }
 }
 string out; out.reserve(N*4);
 for(int v=1;v<=N;v++) if(S[v-1]=='D'){ out+=to_string(d1[v]+d2[v]); out+='\n'; }
 fwrite(out.data(),1,out.size(),stdout); return 0;}
