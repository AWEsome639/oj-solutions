#include <bits/stdc++.h>
using namespace std;
int main(){int H,W,Q;if(scanf("%d %d %d",&H,&W,&Q)!=3)return 0;while(Q--){int t,x;scanf("%d %d",&t,&x);if(t==1){printf("%d\n",x*W);H-=x;}else{printf("%d\n",x*H);W-=x;}}return 0;}
