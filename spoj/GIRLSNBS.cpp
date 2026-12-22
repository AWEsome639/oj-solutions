#include <bits/stdc++.h>
using namespace std;
int main(){int G,B;while(scanf("%d %d",&G,&B)==2){if(G==-1&&B==-1)break;int ans;if(G==0&&B==0)ans=0;else if(G==0)ans=B;else if(B==0)ans=G;else {int a=(G+(B+1)-1)/(B+1);int b=(B+(G+1)-1)/(G+1);ans=max(a,b);}printf("%d\n",ans);}return 0;}
