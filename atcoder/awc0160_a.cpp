#include <bits/stdc++.h>
using namespace std;
int main(){int N,M; if(scanf("%d %d",&N,&M)!=2)return 0;
 vector<int> s(M); long long best=-1; int bi=1;
 for(int i=1;i<=N;i++){ for(int j=0;j<M;j++) scanf("%d",&s[j]);
  sort(s.begin(),s.end()); long long sum=0;
  for(int j=1;j<M-1;j++) sum+=s[j];
  if(sum>best){best=sum;bi=i;} }
 printf("%d\n",bi); return 0;}
