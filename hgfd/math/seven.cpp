#include <bits/stdc++.h>
using namespace std;
int pos[10000100],tot=0;
bool vis[10000100];
vector <int> v;
int check(int x){
    while(x){
        if(x%10==7){
            return 0;
        }
        x/=10;
    }
    return 1;
}
void init(){
    for(int i=1;i<=10000003;i++){
        pos[i]=-1;
        if(vis[i])continue;
        if(check(i)){
            vis[i]=1;
            v.push_back(i);
            pos[i]=++tot;
        }else{
            for(int j=1;i*j<=10000003;j++){
                vis[i*j]=1;
            }
        }
    }
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int t;
    cin >> t;
    init();
    while(t--){
        int n;
        cin >> n;
        if(pos[n]==-1){
            cout << -1<<"\n";
        }else{
            cout << v[pos[n]]<<"\n";
        }
    }
}