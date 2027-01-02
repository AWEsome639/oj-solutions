#include <bits/stdc++.h>
using namespace std;
int ep[2000006];
int N,Q,M;
vector<pair<int,int>> chords;
int bit[2000006];
void add(int i,int v){for(i++;i<=2*N+2;i+=i&-i)bit[i]+=v;}
int sum(int i){int s=0;for(;i>0;i-=i&-i)s+=bit[i];return s;}
int main(){scanf("%d %d",&N,&M);
 for(int i=0;i<M;i++){int a,b;scanf("%d %d",&a,&b);chords.push_back({a,b});ep[a]++;ep[b]++;}
 for(int i=1;i<=2*N;i++)ep[i]+=ep[i-1];
 scanf("%d",&Q);
 vector<array<int,4>> qs; // A,B,idx
 for(int j=0;j<Q;j++){int c,d;scanf("%d %d",&c,&d);qs.push_back({c,d,j,0});}
 // sort chords by c desc, queries by A desc
 sort(chords.begin(),chords.end(),greater<pair<int,int>>());
 sort(qs.begin(),qs.end(),[&](const array<int,4>&a,const array<int,4>&b){return a[0]>b[0];});
 vector<int> ans(Q,0);
 int ptr=0;
 for(auto&q:qs){int A=q[0],B=q[1],idx=q[2];
   while(ptr<M&&chords[ptr].first>A){add(chords[ptr].second,1);ptr++;}
   int cntIn=ep[B-1]-ep[A]; // endpoints in (A,B)
   int inside=sum(B); // chords with c>A and d<B
   ans[idx]=cntIn-2*inside;
 }
 for(int i=0;i<Q;i++)printf("%d\n",ans[i]);
 return 0;}
