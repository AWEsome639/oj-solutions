#include <bits/stdc++.h>
using namespace std;
int main(){int N,M;scanf("%d %d",&N,&M);vector<int> diff(N+3,0);for(int i=0;i<M;i++){int l,r;scanf("%d %d",&l,&r);diff[l]++;diff[r+1]--;}int cur=0,mn=INT_MAX;for(int i=1;i<=N;i++){cur+=diff[i];if(cur<mn)mn=cur;}printf("%d\n",mn);return 0;}
