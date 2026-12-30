#include <cstdio>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
int main(){
    int n; if(scanf("%d",&n)!=1) return 0;
    char buf[16];
    std::map<int,std::vector<std::string>> byLen;
    for(int i=0;i<n;i++){ scanf("%s",buf); std::string s=buf; byLen[(int)s.size()].push_back(s); }
    std::vector<int> lens;
    for(std::map<int,std::vector<std::string>>::iterator it=byLen.begin();it!=byLen.end();++it) lens.push_back(it->first);
    std::sort(lens.begin(),lens.end(),[](int a,int b){return a>b;});
    std::vector<std::string> cand;
    int lim = lens.size()<3 ? (int)lens.size() : 3;
    for(int t=0;t<lim;t++){
        std::vector<std::string> v=byLen[lens[t]];
        std::sort(v.begin(),v.end(),[](const std::string&a,const std::string&b){return a>b;});
        int keep = v.size()<3 ? (int)v.size() : 3;
        for(int i=0;i<keep;i++) cand.push_back(v[i]);
    }
    std::string best;
    int cn=(int)cand.size();
    for(int i=0;i<cn;i++) for(int j=i+1;j<cn;j++) for(int k=j+1;k<cn;k++){
        std::string a=cand[i],b=cand[j],c=cand[k];
        std::string t[6]={a+b+c,a+c+b,b+a+c,b+c+a,c+a+b,c+b+a};
        for(int z=0;z<6;z++){
            if(t[z].size()>best.size()) best=t[z];
            else if(t[z].size()==best.size()&&t[z]>best) best=t[z];
        }
    }
    printf("%s\n",best.c_str());
    return 0;
}
