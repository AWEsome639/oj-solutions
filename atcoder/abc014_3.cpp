#include <bits/stdc++.h>
using namespace std;
int main(){int n;if(scanf("%d",&n)!=1)return 0;vector<int> d(1000003,0);for(int i=0;i<n;i++){int a,b;scanf("%d %d",&a,&b);d[a]++;d[b+1]--;}int cur=0,best=0;for(int i=0;i<1000003;i++){cur+=d[i];if(cur>best)best=cur;}printf("%d\n",best);}
