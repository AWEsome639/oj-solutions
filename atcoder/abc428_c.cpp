#include <bits/stdc++.h>
using namespace std;
int main(){int Q;if(scanf("%d",&Q)!=1)return 0;vector<int> bal(Q+2,0),mn(Q+2,0);int n=0;string out;out.reserve(Q*4);
 while(Q--){int t;scanf("%d",&t);if(t==1){char c[4];scanf("%s",c);int d=(c[0]=='(')?1:-1;n++;bal[n]=bal[n-1]+d;mn[n]=min(mn[n-1],bal[n]);}else{n--;}
  bool ok=(bal[n]==0&&mn[n]>=0);out+=ok?"Yes\n":"No\n";}
 fputs(out.c_str(),stdout);return 0;}
