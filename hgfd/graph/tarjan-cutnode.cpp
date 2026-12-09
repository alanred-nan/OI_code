#include <bits/stdc++.h>
using namespace std;
int tot=0,low[1000007],dfn[1000007],cut[1000007];
vector <int> e[1000007];
void tarjan(int nx,int root,int fa){
    low[nx]=dfn[nx]=++tot;
    int flag=0;
    for(auto it:e[nx]){
        //if(it==fa) continue;
        if(!dfn[it]){
            tarjan(it,root,nx);
            low[nx]=min(low[nx],low[it]);
            if(dfn[nx]<=low[it]&&nx!=root){
                cut[nx]=1;
                //cout << root << " " << low[nx] << " " << nx << " " << it << "\n";
            }
            flag++;
        }else{
            low[nx]=min(low[nx],dfn[it]);
        }
    }
    if(nx==root&&flag>1){
        cut[nx]=1;
        //cout << root << " " << low[nx] << " " << nx << "\n";
    }
}
int main(){
    int m;
    int u,v;
    cin >> m;
    while(cin >> u >> v){
        e[u].push_back(v);
        e[v].push_back(u);
    }
    for(int i=1;i<=m;i++){
        if(!dfn[i]){
            tarjan(i,i,0);
        }
    }
    vector <int> vv;
    int ans=0;
    for(int i=1;i<=m;i++){
        if(cut[i]){
            ans++;
            vv.push_back(i);
        }
    }
    cout << ans << "\n";
    for(auto it:vv){
        cout << it << "\n";
    }
}