#include <bits/stdc++.h>
using namespace std;
int main(){int N,M;if(scanf("%d %d",&N,&M)!=2)return 0;for(int r=0;r<N;r++){if(r==0||r==N-1){for(int j=0;j<M;j++)putchar('*');}else{if(M==1)putchar('*');else{putchar('*');for(int j=0;j<M-2;j++)putchar(' ');putchar('*');}}putchar('\n');}return 0;}
