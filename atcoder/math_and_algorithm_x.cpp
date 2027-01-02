#include <bits/stdc++.h>
using namespace std;
int main(){int n;scanf("%d",&n);double e=0;
for(int i=0;i<n;i++){int p,q;scanf("%d %d",&p,&q);e+=(double)q/p;}
printf("%.12f\n",e);}
