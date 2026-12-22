#include <bits/stdc++.h>
using namespace std;
int main(){int N;if(scanf("%d",&N)!=1)return 0;vector<int>A(N+1),B(N+1);for(int i=1;i<=N;i++)scanf("%d",&A[i]);for(int i=1;i<=N;i++)scanf("%d",&B[i]);bool ok=true;for(int i=1;i<=N;i++)if(B[A[i]]!=i)ok=false;puts(ok?"Yes":"No");return 0;}
