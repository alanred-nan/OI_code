#include <bits/stdc++.h>
using namespace std;
long long read(){
    long long ret=0,f=1;
    char ch=getchar();
    while(!isdigit(ch)&&ch!='-') ch=getchar();
    if(ch=='-'){
        f=-1;
        ch=getchar();
    }
    while(isdigit(ch)){
        ret=ret*10+ch-'0';
        ch=getchar();
    }
    return ret*f;
}
int main(){
    int n,sum=0;
    n=read();
    for(int i=1;i<=n;i++){
        long long k=read();
        sum+=k;
    }
    cout << sum;
    return 0;
}