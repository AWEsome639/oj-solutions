#include <cstdio>
#include <string>
#include <iostream>
using namespace std;
int main(){string s;if(!(cin>>s))return 0;string t="AKIHABARA";int ap[4]={0,4,6,8};bool ok=false;for(int m=0;m<16;m++){string u;for(int i=0;i<9;i++){bool drop=false;for(int k=0;k<4;k++)if(ap[k]==i&&((m>>k)&1))drop=true;if(!drop)u+=t[i];}if(u==s){ok=true;break;}}printf(ok?"YES\n":"NO\n");return 0;}
