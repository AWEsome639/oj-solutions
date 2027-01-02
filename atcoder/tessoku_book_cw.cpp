#include <bits/stdc++.h>
using namespace std;
int main(){int N;if(scanf("%d",&N)!=1)return 0;vector<pair<int,int>>b(N);for(int i=0;i<N;i++)scanf("%d %d",&b[i].first,&b[i].second);
sort(b.begin(),b.end(),[](const pair<int,int>&a,const pair<int,int>&c){if(a.first!=c.first)return a.first<c.first;return a.second>c.second;});
vector<int>tails;
for(int i=0;i<N;i++){int y=b[i].second;auto it=lower_bound(tails.begin(),tails.end(),y);if(it==tails.end())tails.push_back(y);else *it=y;}
printf("%d\n",(int)tails.size());return 0;}
