#include <bits/stdc++.h>
using namespace std;
int main(){int T;if(scanf("%d",&T)!=1)return 0;while(T--){int h,m;if(scanf("%d:%d",&h,&m)!=2)break;double hd=22.5*h+0.28125*m;double md=4.5*m;double d=fabs(hd-md);d=fmod(d,360.0);if(d>180.0)d=360.0-d;printf("%.1f\n",d);}return 0;}
