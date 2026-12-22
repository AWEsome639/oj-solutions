#include <bits/stdc++.h>
using namespace std;
int main(){int Q;if(scanf("%d",&Q)!=1)return 0;int vol=0;bool play=false;string out;out.reserve(Q*4);
 for(int i=0;i<Q;i++){int a;scanf("%d",&a);if(a==1)vol++;else if(a==2){if(vol>0)vol--;}else play=!play;out+=(play&&vol>=3)?"Yes\n":"No\n";}
 fwrite(out.data(),1,out.size(),stdout);return 0;}
