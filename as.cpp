#include<bits/stdc++.h>

using namespace std;

int main(int argc, char const *argv[])
{
    int a=20;
    int x=0;
    int &y=a;

    y=x;

    y++;
    cout<<y<<" "<<a<<" "<<x<<endl;
    return 0;
}
