#include <bits/stdc++.h>
using namespace std;
int main(){int n;long long k;scanf("%d %lld",&n,&k);vector<int> a(n+1);for(int i=1;i<=n;i++)scanf("%d",&a[i]);vector<long long> seen(n+1,-1);vector<int> seq;int cur=1;long long step=0;while(seen[cur]<0){seen[cur]=step;seq.push_back(cur);cur=a[cur];step++;}long long start=seen[cur],len=step-start;if(k<step)printf("%d\n",seq[(size_t)k]);else{long long idx=start+(k-start)%len;printf("%d\n",seq[(size_t)idx]);}}
