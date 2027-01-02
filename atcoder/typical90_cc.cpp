#include <bits/stdc++.h>
using namespace std;
int main(){int N,K;scanf("%d %d",&N,&K);
 vector<pair<int,int>> pts(N);
 int MX=5005;
 vector<vector<int>> rows(MX);
 for(int i=0;i<N;i++){int a,b;scanf("%d %d",&a,&b);pts[i]={a,b};rows[a].push_back(b);}
 vector<int> cntB(MX,0);
 int best=0;
 for(int a=1;a<=K+1&&a<MX;a++)for(int b:rows[a])cntB[b]++;
 for(int a0=1;a0<MX;a0++){
   // window a in [a0, a0+K]
   int win=0;
   for(int b=1;b<=K+1&&b<MX;b++)win+=cntB[b];
   best=max(best,win);
   for(int b0=2;b0<MX;b0++){win-=cntB[b0-1];if(b0+K<MX)win+=cntB[b0+K];best=max(best,win);}
   for(int b:rows[a0])cntB[b]--;
   int add=a0+K+1;if(add<MX)for(int b:rows[add])cntB[b]++;
 }
 printf("%d\n",best);return 0;}
