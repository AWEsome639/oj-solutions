#include <bits/stdc++.h>
using namespace std;
struct T{long long h,m,s;};
int main(){int N;if(scanf("%d",&N)!=1)return 0;vector<T> v(N);for(int i=0;i<N;i++)scanf("%lld %lld %lld",&v[i].h,&v[i].m,&v[i].s);sort(v.begin(),v.end(),[](const T&a,const T&b){if(a.h!=b.h)return a.h<b.h;if(a.m!=b.m)return a.m<b.m;return a.s<b.s;});for(int i=0;i<N;i++)printf("%lld %lld %lld\n",v[i].h,v[i].m,v[i].s);return 0;}
