#include <bits/stdc++.h>
using namespace std;
int main(){double v[6];while(true){for(int i=0;i<6;i++){if(scanf("%lf",&v[i])!=1)return 0;}if(v[0]==0&&v[1]==0&&v[2]==0&&v[3]==0&&v[4]==0&&v[5]==0)break;sort(v,v+6);double s=v[1]+v[2]+v[3]+v[4];printf("%g\n",s/4.0);}return 0;}
