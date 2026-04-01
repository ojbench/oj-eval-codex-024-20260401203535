#include <bits/stdc++.h>
using namespace std;

static inline string trim(const string &s){
    size_t i=0,j=s.size();
    while(i<j && isspace(static_cast<unsigned char>(s[i]))) ++i;
    while(j>i && isspace(static_cast<unsigned char>(s[j-1]))) --j;
    return s.substr(i,j-i);
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    deque<long long> dq;
    vector<string> out;
    out.reserve(1<<20);

    auto process = [&](const string &line){
        if(line.empty()) return;
        if(line=="size"){
            out.push_back(to_string((long long)dq.size()));
        }else if(line=="clear"){
            dq.clear();
            out.emplace_back("ok");
        }else if(line=="empty"){
            out.emplace_back(dq.empty()?"true":"false");
        }else if(line=="front"){
            if(dq.empty()) out.emplace_back("error");
            else out.push_back(to_string(dq.front()));
        }else if(line=="back"){
            if(dq.empty()) out.emplace_back("error");
            else out.push_back(to_string(dq.back()));
        }else if(line=="pop_front"){
            if(dq.empty()) out.emplace_back("error");
            else { out.push_back(to_string(dq.front())); dq.pop_front(); }
        }else if(line=="pop_back"){
            if(dq.empty()) out.emplace_back("error");
            else { out.push_back(to_string(dq.back())); dq.pop_back(); }
        }else if(line=="exit"){
            out.emplace_back("bye");
        }else if(line.rfind("push_front",0)==0){
            long long x; bool ok=false;
            {
                size_t pos = line.find_first_of(" \t");
                if(pos!=string::npos){
                    string arg = trim(line.substr(pos));
                    while(!arg.empty() && (arg[0]==' '||arg[0]=='\t')) arg.erase(arg.begin());
                    if(!arg.empty()){
                        try{ x = stoll(arg); ok=true; }catch(...){ ok=false; }
                    }
                }
            }
            if(ok){ dq.push_front(x); out.emplace_back("ok"); }
            else { /* ignore malformed */ }
        }else if(line.rfind("push_back",0)==0){
            long long x; bool ok=false;
            {
                size_t pos = line.find_first_of(" \t");
                if(pos!=string::npos){
                    string arg = trim(line.substr(pos));
                    while(!arg.empty() && (arg[0]==' '||arg[0]=='\t')) arg.erase(arg.begin());
                    if(!arg.empty()){
                        try{ x = stoll(arg); ok=true; }catch(...){ ok=false; }
                    }
                }
            }
            if(ok){ dq.push_back(x); out.emplace_back("ok"); }
            else { /* ignore malformed */ }
        }else{
            // unsupported command ignored
        }
    };

    // Support two formats: N then N lines, or commands until EOF/exit.
    vector<string> lines;
    lines.reserve(1<<16);
    while(true){
        string raw;
        if(!getline(cin, raw)) break;
        string t = trim(raw);
        lines.push_back(t);
    }

    size_t idx=0;
    auto is_integer_line = [&](const string &t)->bool{
        if(t.empty()) return false;
        size_t p=0; if(t[p]=='+'||t[p]=='-') ++p; if(p>=t.size()) return false;
        for(; p<t.size(); ++p){ if(!isdigit(static_cast<unsigned char>(t[p]))) return false; }
        return true;
    };

    if(idx<lines.size() && is_integer_line(lines[idx])){
        long long n = 0; try{ n = stoll(lines[idx]); }catch(...){ n=0; }
        ++idx;
        for(long long i=0; i<n && idx<lines.size(); ++i, ++idx){
            string t = lines[idx];
            process(t);
        }
    } else {
        for(; idx<lines.size(); ++idx){
            string t = lines[idx];
            process(t);
            if(t=="exit") break;
        }
    }

    for(size_t i=0;i<out.size();++i){
        if(i) cout << '\n';
        cout << out[i];
    }
    if(!out.empty()) cout << '\n';
    return 0;
}
