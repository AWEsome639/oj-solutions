#include <bits/stdc++.h>
using namespace std;
int main(){int N,C;scanf("%d %d",&N,&C);
 vector<int> a(N);
 for(int i=0;i<N;i++)scanf("%d",&a[i]);
 vector<vector<int>> pos(C+1);
 for(int i=0;i<N;i++)pos[a[i]].push_back(i);
 long long total=(long long)N*(N+1)/2;
 for(int k=1;k<=C;k++){
   long long notc=0;int prev=-1;
   for(int p:pos[k]){ long long len=p-prev-1; notc+=len*(len+1)/2; prev=p; }
   long long len=N-prev-1; notc+=len*(len+1)/2;
   printf("%lld\n",total-notc);
 }
 return 0;}
