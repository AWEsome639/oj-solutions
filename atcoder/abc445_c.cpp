#include <bits/stdc++.h>
using namespace std;
int main(){int N;if(scanf("%d",&N)!=1)return 0;vector<int>A(N+1),ans(N+1);for(int i=1;i<=N;i++)scanf("%d",&A[i]);for(int i=N;i>=1;i--)ans[i]=(A[i]==i)?i:ans[A[i]];for(int i=1;i<=N;i++)printf("%d%c",ans[i],i==N?'\n':' ');return 0;}
