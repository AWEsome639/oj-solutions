#include <bits/stdc++.h>
using namespace std;
int main(){int N;scanf("%d",&N);vector<int>A(N+1);for(int i=1;i<=N;i++)scanf("%d",&A[i]);for(int i=1;i<=N;i++){int ans=-1;for(int j=i-1;j>=1;j--){if(A[j]>A[i]){ans=j;break;}}printf("%d\n",ans);}return 0;}
