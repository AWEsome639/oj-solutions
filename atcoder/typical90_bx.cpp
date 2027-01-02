#include <bits/stdc++.h>
using namespace std;
int main(){int N;if(scanf("%d",&N)!=1)return 0;
 vector<long long>a(N);long long tot=0;for(int i=0;i<N;i++){scanf("%lld",&a[i]);tot+=a[i];}
 if(tot%10){printf("No\n");return 0;}
 long long tg=tot/10;
 vector<long long>pre(2*N+1,0);
 for(int i=0;i<2*N;i++)pre[i+1]=pre[i]+a[i%N];
 unordered_map<long long,int>cnt;
 for(int r=1;r<=2*N;r++){
   cnt[pre[r-1]]++;
   if(r-N-1>=0){auto it=cnt.find(pre[r-N-1]);if(it!=cnt.end()){if(--(it->second)==0)cnt.erase(it);}}
   auto it=cnt.find(pre[r]-tg);
   if(it!=cnt.end()){printf("Yes\n");return 0;}
 }
 printf("No\n");return 0;}
