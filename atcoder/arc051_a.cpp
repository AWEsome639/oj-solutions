#include <cstdio>
int main(){long long x1,y1,r,x2,y2,x3,y3;if(scanf("%lld %lld %lld %lld %lld %lld %lld",&x1,&y1,&r,&x2,&y2,&x3,&y3)!=7)return 0;
bool red = !(x1-r>=x2 && x1+r<=x3 && y1-r>=y2 && y1+r<=y3);
long long r2=r*r;bool allIn=true;
long long xs[2]={x2,x3},ys[2]={y2,y3};
for(int i=0;i<2;i++)for(int j=0;j<2;j++){long long dx=xs[i]-x1,dy=ys[j]-y1;if(dx*dx+dy*dy>r2)allIn=false;}
printf("%s\n%s\n",red?"YES":"NO",allIn?"NO":"YES");return 0;}
