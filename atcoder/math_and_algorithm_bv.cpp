#include <bits/stdc++.h>
struct M{double a[3][3];};
M mul(const M&x,const M&y){M r;for(int i=0;i<3;i++)for(int j=0;j<3;j++){double s=0;for(int k=0;k<3;k++)s+=x.a[i][k]*y.a[k][j];r.a[i][j]=s;}return r;}
int main(){int Q;if(scanf("%d",&Q)!=1)return 0;
while(Q--){double X,Y,Z;long long T;scanf("%lf %lf %lf %lld",&X,&Y,&Z,&T);
 M base;for(int i=0;i<3;i++)for(int j=0;j<3;j++)base.a[i][j]=0;
 base.a[0][0]=1-X;base.a[0][1]=Y;base.a[0][2]=0;
 base.a[1][0]=0;base.a[1][1]=1-Y;base.a[1][2]=Z;
 base.a[2][0]=X;base.a[2][1]=0;base.a[2][2]=1-Z;
 M r;for(int i=0;i<3;i++)for(int j=0;j<3;j++)r.a[i][j]=(i==j)?1.0:0.0;
 long long e=T;
 while(e>0){if(e&1)r=mul(r,base);base=mul(base,base);e>>=1;}
 double v[3]={0,0,0};
 for(int i=0;i<3;i++){double s=0;for(int k=0;k<3;k++)s+=r.a[i][k];v[i]=s;}
 printf("%.12f %.12f %.12f\n",v[0],v[1],v[2]);
}
return 0;}
