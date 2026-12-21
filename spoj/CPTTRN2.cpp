#include <bits/stdc++.h>
using namespace std;
int main(){int t;scanf("%d",&t);for(int tc=0;tc<t;tc++){int l,c;scanf("%d %d",&l,&c);if(tc)printf("\n");string out;out.reserve(l*(c+1));for(int i=0;i<l;i++){for(int j=0;j<c;j++)out+=((i==0||i==l-1||j==0||j==c-1)?'*':'.');out+='\n';}fputs(out.c_str(),stdout);}return 0;}
