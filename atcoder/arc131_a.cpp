#include <cstdio>
#include <cstring>
int main(){char A[16],B[16];scanf("%15s %15s",A,B);
int lb=strlen(B);long long Bv=0;for(int i=0;i<lb;i++)Bv=Bv*10+(B[i]-'0');
printf("%s%0*lld\n",A,lb+1,5*Bv);return 0;}
