#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int N,R;if(scanf("%d %d",&N,&R)!=2)return 0;vector<int>L(N+1);int open=0,firstOpen=N+1,lastOpen=0;
 for(int i=1;i<=N;i++){scanf("%d",&L[i]);if(L[i]==0){open++;if(firstOpen>N)firstOpen=i;lastOpen=i;}}
 if(open==0){printf("0\n");return 0;}
 int Dl=0;for(int i=R;i>=1;i--)if(L[i]==1){Dl=i;break;}
 int Dr=N+1;for(int i=R+1;i<=N;i++)if(L[i]==1){Dr=i;break;}
 ll cross=0;
 if(firstOpen<Dl){for(int i=firstOpen;i<=Dl;i++)if(L[i]==1)cross++;}
 if(lastOpen>=Dr){for(int i=Dr;i<=lastOpen;i++)if(L[i]==1)cross++;}
 printf("%lld\n",(ll)open+2*cross);return 0;}
