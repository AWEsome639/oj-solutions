#include <cstdio>
#include <vector>
#include <string>
#include <algorithm>
#include <iostream>
using namespace std;
int rankof[10];
struct Item{long long v;string s;};
bool cmp(const Item&a,const Item&b){
 if(a.s.size()!=b.s.size())return a.s.size()<b.s.size();
 for(size_t i=0;i<a.s.size();i++){if(a.s[i]!=b.s[i])return a.s[i]<b.s[i];}
 return false;}
int main(){for(int i=0;i<10;i++){int b;scanf("%d",&b);rankof[b]=i;}
int n;if(scanf("%d",&n)!=1)return 0;
vector<Item> it(n);
for(int i=0;i<n;i++){long long v;scanf("%lld",&v);it[i].v=v;
 string t;long long x=v;while(x){t+=(char)('0'+rankof[x%10]);x/=10;}
 reverse(t.begin(),t.end());it[i].s=t;}
stable_sort(it.begin(),it.end(),cmp);
for(int i=0;i<n;i++)printf("%lld\n",it[i].v);
return 0;}
