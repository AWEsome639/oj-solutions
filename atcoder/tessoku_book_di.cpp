#include <bits/stdc++.h>
using namespace std;
int main(){int N,K;if(scanf("%d %d",&N,&K)!=2)return 0;string S;cin>>S;int c=0;for(char ch:S)if(ch=='1')c++;
bool ok;if(N==2){ok=(K==c);}else{ok=((K%2)==(c%2))&&K>=0&&K<=N;}
printf("%s\n",ok?"Yes":"No");return 0;}
