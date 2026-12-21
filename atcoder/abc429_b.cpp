#include <bits/stdc++.h>
using namespace std;
int main(){int N,M;scanf("%d %d",&N,&M);vector<int>A(N);int S=0;for(int i=0;i<N;i++){scanf("%d",&A[i]);S+=A[i];}bool ok=false;for(int i=0;i<N;i++)if(S-A[i]==M)ok=true;printf("%s\n",ok?"Yes":"No");return 0;}
