
#include <bits/stdc++.h>
using namespace std;
int main(){int N;if(scanf("%d",&N)!=1)return 0;vector<int> a(N);
for(int i=0;i<N;i++)scanf("%d",&a[i]);
vector<int> t;for(int i=0;i<N;i++){auto it=lower_bound(t.begin(),t.end(),a[i]);if(it==t.end())t.push_back(a[i]);else *it=a[i];}
printf("%d\n",(int)t.size());return 0;}
