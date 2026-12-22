#include <bits/stdc++.h>
using namespace std;
int main(){int a,b,c;if(scanf("%d %d %d",&a,&b,&c)!=3)return 0;long long D=1LL*b*b-4LL*a*c;
 if(D<0){puts("0");}
 else if(D==0){double r=-b/(2.0*a);printf("1\n");cout<<setprecision(12)<<r<<"\n";}
 else{double s=sqrt((double)D);double x1=(-b-s)/(2.0*a),x2=(-b+s)/(2.0*a);if(x1>x2)swap(x1,x2);printf("2\n%.9f %.9f\n",x1,x2);}
 return 0;}
