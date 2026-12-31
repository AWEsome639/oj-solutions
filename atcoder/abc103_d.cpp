#include <bits/stdc++.h>
using namespace std;
int main(){int n,m;scanf("%d %d",&n,&m);vector<pair<int,int>> v(m);for(int i=0;i<m;i++){int a,b;scanf("%d %d",&a,&b);v[i]={b,a};}sort(v.begin(),v.end());int last=-1,cnt=0;for(auto&p:v){if(p.second>last){cnt++;last=p.first-1;}}printf("%d\n",cnt);}
