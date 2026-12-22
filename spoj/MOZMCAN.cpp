#include <bits/stdc++.h>
using namespace std;
int main(){int T;if(scanf("%d",&T)!=1)return 0;while(T--){char s[100005];long long X;if(scanf("%s %lld",s,&X)!=2)break;int n=strlen(s);int bestLen=-1,bestL=-1,bestR=-1;
 for(int l=0;l<n;l++){long long cs=0,csm=0,cnt=0;for(int r=l;r<n;r++){char c=s[r];if(c=='s'){cnt+=csm;cs++;}else if(c=='m'){csm+=cs;}if(cnt==X){int len=r-l+1;if(len>bestLen){bestLen=len;bestL=l+1;bestR=r+1;}}}}
 if(bestLen<0)printf("-1\n");else printf("%d %d\n",bestL,bestR);}return 0;}
