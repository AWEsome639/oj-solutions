#include <bits/stdc++.h>
int main(){int N;if(scanf("%d",&N)!=1)return 0;std::vector<int> A(N);for(int i=0;i<N;i++)scanf("%d",&A[i]);
std::sort(A.begin(),A.end());
int Q;if(scanf("%d",&Q)!=1)return 0;
while(Q--){int x;scanf("%d",&x);printf("%d\n",(int)(std::lower_bound(A.begin(),A.end(),x)-A.begin()));}
return 0;}
