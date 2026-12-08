// P1906 凯撒密码
// 每段密文以 START/END 包裹，整份输入以 ENDOFINPUT 结束。Caesar 用"后移 t 位"加密，
// t 未知：统计密文里出现最多的字母，它对应明文 E（题目保证可唯一确定），于是 t=(m-'E'+26)%26。
// 解密后统一输出大写（非字母字符原样保留）。
#include <iostream>
#include <string>
#include <cctype>
using namespace std;
int main(){
    string line;
    while(getline(cin,line)){
        // 跳过空白行
        size_t p=0; while(p<line.size() && isspace((unsigned char)line[p])) p++;
        string tag=line.substr(p);
        while(!tag.empty() && isspace((unsigned char)tag.back())) tag.pop_back();
        if(tag=="ENDOFINPUT") break;
        if(tag!="START") continue;
        string cipher;
        if(!getline(cin,cipher)) break;
        // 读取直到 END
        string tmp;
        while(getline(cin,tmp)){
            size_t q=0; while(q<tmp.size() && isspace((unsigned char)tmp[q])) q++;
            string t2=tmp.substr(q);
            while(!t2.empty() && isspace((unsigned char)t2.back())) t2.pop_back();
            if(t2=="END") break;
        }
        int cnt[26]={0};
        for(char ch:cipher){
            if(isalpha((unsigned char)ch)) cnt[toupper((unsigned char)ch)-'A']++;
        }
        int best=0, bestIdx=0;
        for(int i=0;i<26;i++) if(cnt[i]>best){ best=cnt[i]; bestIdx=i; }
        int t=(bestIdx-('E'-'A')+26)%26;
        string out;
        for(char ch:cipher){
            if(isalpha((unsigned char)ch)){
                int v=toupper((unsigned char)ch)-'A';
                v=(v-t+26)%26;
                out.push_back((char)('A'+v));
            } else out.push_back(ch);
        }
        printf("%s\n", out.c_str());
    }
    return 0;
}
