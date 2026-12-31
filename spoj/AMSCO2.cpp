#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
#include <algorithm>
int main(){
    char line[4096];
    while(fgets(line,sizeof(line),stdin)){
        std::string s(line);
        while(!s.empty()&&(s[s.size()-1]=='\n'||s[s.size()-1]=='\r'||s[s.size()-1]==' '||s[s.size()-1]=='\t'))s.erase(s.size()-1);
        if(s.empty())continue;
        size_t sp=s.find(' ');
        if(sp==std::string::npos)continue;
        std::string key=s.substr(0,sp);
        std::string ct=s.substr(sp+1);
        while(!ct.empty()&&(ct[0]==' '||ct[0]=='\t'))ct.erase(ct.begin());
        if(ct.empty())continue;
        int K=(int)key.size();
        long long L=(long long)ct.size();
        std::vector<long long> cnt(K,0);
        long long consumed=0;
        bool done=false;
        for(int r=0;!done;r++){
            for(int c=0;c<K;c++){
                int sz=((( (long long)r*K+c)%2)==0)?2:1;
                if(consumed+sz>L){cnt[c]+=L-consumed;consumed=L;done=true;break;}
                cnt[c]+=sz;consumed+=sz;
                if(consumed==L){done=true;break;}
            }
        }
        std::vector<int> ord(K);
        for(int i=0;i<K;i++)ord[i]=i;
        std::sort(ord.begin(),ord.end(),[&](int a,int b){return key[a]<key[b];});
        std::vector<std::string> cols(K);
        std::vector<long long> ptr(K,0);
        long long pos=0;
        for(int t=0;t<K;t++){
            int c=ord[t];
            cols[c]=ct.substr((size_t)pos,(size_t)cnt[c]);
            pos+=cnt[c];
        }
        std::string out;
        out.reserve((size_t)L+8);
        long long used=0;
        for(int r=0;used<L;r++){
            for(int c=0;c<K&&used<L;c++){
                int sz=((( (long long)r*K+c)%2)==0)?2:1;
                for(int q=0;q<sz&&used<L;q++){
                    out.push_back(cols[c][(size_t)ptr[c]]);
                    ptr[c]++;used++;
                }
            }
        }
        fputs(out.c_str(),stdout);
        putchar('\n');
    }
    return 0;
}
