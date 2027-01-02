
#include <bits/stdc++.h>
using namespace std;
int main(){int N;if(scanf("%d",&N)!=1)return 0;vector<int>A(N);for(int i=0;i<N;i++)scanf("%d",&A[i]);
vector<int> cur=A;
for(int L=1;L<=N-1;L++){vector<int> nx(N-L);
 int taro=(((N-1)-L)%2==0);
 for(int i=0;i<N-L;i++){if(taro)nx[i]=max(cur[i],cur[i+1]);else nx[i]=min(cur[i],cur[i+1]);}
 cur=nx;}
printf("%d\n",cur[0]);return 0;}
