#include <bits/stdc++.h>
using namespace std;
int main(){int H,W;if(scanf("%d %d",&H,&W)!=2)return 0;for(int i=0;i<H;i++){for(int j=0;j<W;j++){int c=(i>0)+(i<H-1)+(j>0)+(j<W-1);printf("%d%c",c,j+1==W?'\n':' ');}}return 0;}
