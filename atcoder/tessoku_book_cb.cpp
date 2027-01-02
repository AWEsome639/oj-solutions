#include <bits/stdc++.h>
int main(){int N;if(scanf("%d",&N)!=1)return 0;std::vector<int> A(N);for(int i=0;i<N;i++)scanf("%d",&A[i]);
for(int i=0;i<N;i++)for(int j=i+1;j<N;j++)for(int k=j+1;k<N;k++)if(A[i]+A[j]+A[k]==1000){printf("Yes\n");return 0;}
printf("No\n");return 0;}
