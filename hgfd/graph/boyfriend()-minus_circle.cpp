#include <bits/stdc++.h>
using namespace std;
int n,m,w;
struct node{
    int fr,to,val;
};
vector <node> e;
long long dis[100007];
int BF(){
    memset(dis,0x3f,sizeof(dis));
    dis[0]=0;
    for(int i=0;i<=n;i++){
        int flag=0;
        for(auto it:e){
            if(dis[it.to]>dis[it.fr]+it.val){
                dis[it.to]=dis[it.fr]+it.val;
                flag=1;
                if(i==n){
                    return 1;
                }
            }
        }
        if(!flag) break;
    }
    return 0;
}
int main(){
    int f;
    cin >> f;
    while(f--){
        e.clear();
        cin >> n >> m >> w;
        for(int i=1;i<=m;i++){
            int s,E,t;
            cin >> s >> E >> t;
            e.push_back({s,E,t});
            e.push_back({E,s,t});
        }
        for(int i=1;i<=w;i++){
            int s,E,t;
            cin >> s >> E >> t;
            e.push_back({s,E,-t});
        }
        for(int i=1;i<=n;i++){
            e.push_back({0,i,0});
        }
        if(BF()) cout << "YES\n";
        else cout << "NO\n";
    }
}