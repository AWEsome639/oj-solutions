#include <bits/stdc++.h>
using namespace std;
int main(){int N;if(scanf("%d",&N)!=1)return 0;vector<pair<int,int>> v(N);for(int i=0;i<N;i++){int t;scanf("%d",&t);v[i]=make_pair(t,i+1);}sort(v.begin(),v.end());printf("%d %d %d\n",v[0].second,v[1].second,v[2].second);return 0;}
