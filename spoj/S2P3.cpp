#include <bits/stdc++.h>
using namespace std;
int main(){double G;while(scanf("%lf",&G)==1){if(G<=50){printf("X\n");continue;}double R1,R2;if(scanf("%lf %lf",&R1,&R2)!=2)break;double cap=G*1.5;bool c1=R1<=cap+1e-9,c2=R2<=cap+1e-9;char ans='X';if(c1&&c2)ans=(R1<=R2)?'A':'B';else if(c1)ans='A';else if(c2)ans='B';printf("%c\n",ans);}return 0;}
