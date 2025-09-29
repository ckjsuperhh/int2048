#include<bits/stdc++.h>
using namespace std;
void print_with_zero(int a){
    for(int i=8,r1=10;i>=0;i--,r1*=10){
        if(a/r1==0){
            for(int o=0;o<i;o++){
                std::cout<<'0';
            }
            break;
        }
        
    }
    std::cout<<a;
}
int main() {
    int c;
    cin>>c;
    print_with_zero(c);
}
