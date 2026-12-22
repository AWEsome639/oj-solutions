#include <bits/stdc++.h>
using namespace std;
int main(){int N,K;if(scanf("%d %d",&N,&K)!=2)return 0;int cnt=0;for(int n=1;n<=N;n++){int s=0,x=n;while(x){s+=x%10;x/=10;}if(s==K)cnt++;}printf("%d\n",cnt);return 0;}
