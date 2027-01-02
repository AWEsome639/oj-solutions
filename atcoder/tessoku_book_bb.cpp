#include <cstdio>
#include <map>
#include <string>
int main(){int q;scanf("%d",&q);std::map<std::string,int> m;char name[32];for(int i=0;i<q;i++){int t;scanf("%d",&t);if(t==1){int y;scanf("%s %d",name,&y);m[std::string(name)]=y;}else{scanf("%s",name);printf("%d\n",m[std::string(name)]);}}return 0;}
