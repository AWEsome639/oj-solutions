#include <bits/stdc++.h>
using namespace std;
int main(){int N,K;if(scanf("%d %d",&N,&K)!=2)return 0;vector<int>a(K);for(int i=0;i<K;i++)scanf("%d",&a[i]);
vector<char>win(N+1,0);
for(int i=1;i<=N;i++){for(int k=0;k<K;k++){if(a[k]<=i&&!win[i-a[k]]){win[i]=1;break;}}}
printf("%s\n",win[N]?"First":"Second");return 0;}
