#include <bits/stdc++.h>
using namespace std;
int main(){int N;scanf("%d",&N);vector<int>A(N);for(int i=0;i<N;i++)scanf("%d",&A[i]);vector<int> used(N+1,0);bool ok=true;
 for(int i=0;i<N;i++)if(A[i]!=-1){if(used[A[i]])ok=false;used[A[i]]=1;}
 if(!ok){printf("No\n");return 0;}
 vector<int> rest;for(int v=1;v<=N;v++)if(!used[v])rest.push_back(v);
 int k=0;vector<int>P(N);for(int i=0;i<N;i++){if(A[i]!=-1)P[i]=A[i];else P[i]=rest[k++];}
 printf("Yes\n");for(int i=0;i<N;i++)printf("%d%c",P[i],i==N-1?'\n':' ');return 0;}
