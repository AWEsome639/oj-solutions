#include <bits/stdc++.h>
using namespace std;
int main(){int T;if(scanf("%d",&T)!=1)return 0;while(T--){int N;scanf("%d",&N);char buf[200005];for(int i=0;i<3;i++)scanf("%s",buf);string a(N,'0');string b(N,'1');printf("%s%s0\n",a.c_str(),b.c_str());}return 0;}
