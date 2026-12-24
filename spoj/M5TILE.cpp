#include<cstdio>
long long w[18]={1,8,95,1183};
int main(){for(int i=4;i<18;i++)w[i]=15*w[i-1]-32*w[i-2]+15*w[i-3]-w[i-4];for(int i=1;i<18;i++)printf("%lld\n",w[i]);}
