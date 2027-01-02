#include <bits/stdc++.h>
using namespace std;
const long long M1=1000000007LL,M2=1000000009LL,B=131;
static long long H1[100005],H2[100005],R1[100005],R2[100005],P1[100005],P2[100005];
int main(){int N,Q;if(scanf("%d %d",&N,&Q)!=2)return 0;string S;cin>>S;
P1[0]=P2[0]=1;for(int i=1;i<=N;i++){P1[i]=P1[i-1]*B%M1;P2[i]=P2[i-1]*B%M2;}
for(int i=0;i<N;i++){H1[i+1]=(H1[i]*B+S[i])%M1;H2[i+1]=(H2[i]*B+S[i])%M2;}
for(int i=0;i<N;i++){char c=S[N-1-i];R1[i+1]=(R1[i]*B+c)%M1;R2[i+1]=(R2[i]*B+c)%M2;}
while(Q--){int l,r;scanf("%d %d",&l,&r);--l;--r;
auto getf=[&](int a,int b){long long x1=(H1[b+1]-H1[a]*P1[b-a+1])%M1;if(x1<0)x1+=M1;long long x2=(H2[b+1]-H2[a]*P2[b-a+1])%M2;if(x2<0)x2+=M2;return make_pair(x1,x2);};
int a=N-1-r,b=N-1-l;
auto getr=[&](int p,int q){long long x1=(R1[q+1]-R1[p]*P1[q-p+1])%M1;if(x1<0)x1+=M1;long long x2=(R2[q+1]-R2[p]*P2[q-p+1])%M2;if(x2<0)x2+=M2;return make_pair(x1,x2);};
auto f=getf(l,r);auto g=getr(a,b);
printf("%s\n",(f.first==g.first&&f.second==g.second)?"Yes":"No");}
return 0;}
