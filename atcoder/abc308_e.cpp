#include <bits/stdc++.h>
using namespace std;
char S[200005];
int main(){int N;scanf("%d",&N);vector<int>A(N);for(int i=0;i<N;i++)scanf("%d",&A[i]);scanf("%s",S);
long long pre[3][3]={},suf[3][3]={};
for(int i=0;i<N;i++){int li=(S[i]=='M'?0:(S[i]=='E'?1:2));suf[li][A[i]]++;}
long long ans=0;
for(int j=0;j<N;j++){int li=(S[j]=='M'?0:(S[j]=='E'?1:2));suf[li][A[j]]--;
 if(li==1){for(int vm=0;vm<3;vm++)for(int vx=0;vx<3;vx++){long long c=pre[0][vm]*suf[2][vx];if(!c)continue;bool seen[4]={0,0,0,0};seen[vm]=seen[vx]=seen[A[j]]=true;int m=0;while(seen[m])m++;ans+=c*m;}}
 pre[li][A[j]]++;}
printf("%lld\n",ans);return 0;}
