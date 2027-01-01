#include <bits/stdc++.h>
using namespace std;
int main(){long long N,M;if(scanf("%lld %lld",&N,&M)!=2)return 0;
if(N==1){if(M==0)printf("1 2\n");else printf("-1\n");return 0;}
if(M<0||M>N-2){printf("-1\n");return 0;}vector<pair<long long,long long>> v;
if(M==0){for(long long i=0;i<N;i++)v.push_back({2*i+1,2*i+2});}
else{long long cur=2;for(long long i=0;i<M+1;i++){v.push_back({cur,cur+1});cur+=2;}long long L=1,R=cur+1;v.push_back({L,R});long long nxt=R+1;for(long long i=0;i<N-M-2;i++){v.push_back({nxt,nxt+1});nxt+=2;}}
for(auto&p:v)printf("%lld %lld\n",p.first,p.second);return 0;}
