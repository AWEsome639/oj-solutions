#include <bits/stdc++.h>
using namespace std;
int N;
vector<long long> A;
vector<int> par;
int find(int x){ while(par[x]!=x){ par[x]=par[par[x]]; x=par[x]; } return x; }
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 if(!(cin>>N)) return 0;
 A.assign(N+2,0); par.resize(N+3);
 for(int i=1;i<=N;i++) cin>>A[i];
 for(int i=1;i<=N+1;i++) par[i]=i;
 vector<int> cause(N+1,0);
 for(int i=1;i<=N;i++){
   if(find(i)!=i) continue;
   cause[i]=0;
   par[i]=find(i+1);
   int curIdx=i;
   while(true){
     int j=find(curIdx+1);
     if(j>N) break;
     if(A[j]>=A[curIdx]) break;
     cause[j]=curIdx;
     par[j]=find(j+1);
     curIdx=j;
   }
 }
 for(int i=1;i<=N;i++){ if(i>1) cout<<" "; cout<<cause[i]; }
 cout<<"\n"; return 0;}
