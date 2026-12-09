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
    for(int i=1;i<=n;i++){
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
    cin >> n >> m ;
    for(int i=1;i<=m;i++){
        int ord,a,b,c;
        cin >> ord >> a >> b;
        if(ord==1){
            cin >> c;
            e.push_back({a,b,-c});
        }else if(ord==2){
            cin >> c;
            e.push_back({b,a,c});
        }else{
            e.push_back({a,b,0});
        }
    }
    for(int i=1;i<=n;i++){
        e.push_back({0,i,0});
    }
    if(BF()) cout << "No\n";
    else cout << "Yes\n";

}