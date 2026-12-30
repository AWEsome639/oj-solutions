#include <cstdio>
#include <string>
using namespace std;
long long C[65][65];
int main(){long long A,B,K;scanf("%lld %lld %lld",&A,&B,&K);
 for(int i=0;i<=60;i++){C[i][0]=1;for(int j=1;j<=i;j++)C[i][j]=C[i-1][j-1]+(j<=i-1?C[i-1][j]:0);}
 string res;
 while(A>0||B>0){
  if(A==0){res+='b';B--;continue;}
  if(B==0){res+='a';A--;continue;}
  long long cnt=C[A+B-1][A-1];
  if(K<=cnt){res+='a';A--;}else{res+='b';B--;K-=cnt;}
 }
 printf("%s\n",res.c_str());return 0;}
