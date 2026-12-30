#include <cstdio>
#include <string>
#include <algorithm>
int main(){char buf[16];int n;if(scanf("%s %d",buf,&n)!=2)return 0;std::string s(buf);
std::string all[25];int k=0;for(int i=0;i<5;i++)for(int j=0;j<5;j++){all[k]=std::string(1,s[i])+s[j];k++;}
std::sort(all,all+25);printf("%s\n",all[n-1].c_str());return 0;}
