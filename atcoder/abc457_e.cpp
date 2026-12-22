#include <bits/stdc++.h>
using namespace std;
int main(){int N,M;if(scanf("%d %d",&N,&M)!=2)return 0;vector<vector<int>> stR(N+1),enL(N+1);vector<pair<int,int>> sh(M);for(int i=0;i<M;i++){int l,r;scanf("%d %d",&l,&r);sh[i]=make_pair(l,r);stR[l].push_back(r);enL[r].push_back(l);}
 for(int i=1;i<=N;i++){sort(stR[i].begin(),stR[i].end());sort(enL[i].begin(),enL[i].end());}
 int Q;scanf("%d",&Q);vector<int>Sq(Q),Tq(Q);vector<unsigned char> ans(Q,0),pend(Q,0);vector<int> need;
 for(int qi=0;qi<Q;qi++){int S,T;scanf("%d %d",&S,&T);Sq[qi]=S;Tq[qi]=T;
   if(stR[S].empty()||enL[T].empty()){ans[qi]=0;continue;}
   vector<int>::iterator it=upper_bound(stR[S].begin(),stR[S].end(),T);
   if(it==stR[S].begin()){ans[qi]=0;continue;} --it;int f=*it;
   vector<int>::iterator jt=lower_bound(enL[T].begin(),enL[T].end(),S);
   if(jt==enL[T].end()){ans[qi]=0;continue;} int g=*jt;
   if(f==T&&g==S){pend[qi]=1;need.push_back(qi);}
   else if(g<=f+1)ans[qi]=1; else ans[qi]=0;
 }
 // offline dominance for pending: count sheets l>=S, r<=T
 vector<int> ord(need);sort(ord.begin(),ord.end(),[&](int a,int b){return Sq[a]>Sq[b];});
 vector<int> sidx(M);for(int i=0;i<M;i++)sidx[i]=i;sort(sidx.begin(),sidx.end(),[&](int a,int b){return sh[a].first>sh[b].first;});
 vector<int> bit(N+2,0);size_t p=0;
 for(size_t k=0;k<ord.size();k++){int qi=ord[k];int S=Sq[qi],T=Tq[qi];
   while(p<(size_t)M&&sh[sidx[p]].first>=S){int r=sh[sidx[p]].second;for(int x=r;x<=N;x+=x&-x)bit[x]++;p++;}
   int c=0;for(int x=T;x>0;x-=x&-x)c+=bit[x];ans[qi]=(c>=2)?1:0;
 }
 string out;out.reserve((size_t)Q*4);for(int qi=0;qi<Q;qi++)out+=ans[qi]?"Yes\n":"No\n";fputs(out.c_str(),stdout);return 0;}
