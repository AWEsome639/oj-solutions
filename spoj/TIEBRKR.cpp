#include <bits/stdc++.h>
using namespace std;
int main(){int t;if(scanf("%d",&t)!=1)return 0;vector<long long> win;while(t--){long long n;char st[64];scanf("%lld %s",&n,st);if(strcmp(st,"WIN")==0)win.push_back(n);}sort(win.begin(),win.end());printf("%d\n",(int)win.size());for(size_t i=0;i<win.size();i++){if(i)putchar(' ');printf("%lld",win[i]);}printf("\n");return 0;}
