#include <bits/stdc++.h>
using namespace std;
int main(){int N,X;if(scanf("%d %d",&N,&X)!=2)return 0;for(int i=0;i<N;i++){int a;scanf("%d",&a);if(a<X){X=a;puts("1");}else puts("0");}return 0;}
