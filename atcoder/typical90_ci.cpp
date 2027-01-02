#include <bits/stdc++.h>
using namespace std;
int N;long long P;int K;
vector<vector<long long>> A;
int countPairs(long long X){
 const long long INF=LLONG_MAX/4;
 vector<vector<long long>> d(N,vector<long long>(N,INF));
 for(int i=0;i<N;i++)for(int j=0;j<N;j++){ if(i==j)d[i][j]=0; else d[i][j]=(A[i][j]==-1)?X:A[i][j]; }
 for(int k=0;k<N;k++)for(int i=0;i<N;i++){ if(d[i][k]>=INF)continue; for(int j=0;j<N;j++){ long long nd=d[i][k]+d[k][j]; if(nd<d[i][j])d[i][j]=nd; } }
 int c=0;for(int i=0;i<N;i++)for(int j=i+1;j<N;j++)if(d[i][j]<=P)c++;
 return c;}
int main(){scanf("%d %lld %d",&N,&P,&K);
 A.assign(N,vector<long long>(N));
 for(int i=0;i<N;i++)for(int j=0;j<N;j++)scanf("%lld",&A[i][j]);
 long long HI=P+1;
 if(countPairs(HI)==K){printf("Infinity\n");return 0;}
 if(countPairs(1)<K){printf("0\n");return 0;}
 // L = min X with f(X) <= K
 long long lo=1,hi=HI;
 while(lo<hi){long long mid=(lo+hi)/2;if(countPairs(mid)<=K)hi=mid;else lo=mid+1;}
 long long L=lo;
 // R = max X with f(X) >= K
 lo=1;hi=HI;
 while(lo<hi){long long mid=(lo+hi+1)/2;if(countPairs(mid)>=K)lo=mid;else hi=mid-1;}
 long long R=lo;
 if(countPairs(L)!=K){printf("0\n");return 0;}
 printf("%lld\n",R-L+1);return 0;}
