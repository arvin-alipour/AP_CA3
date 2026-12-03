#include <iostream>
#include <string>
using namespace std;
string LaTex(int loop, int i)
{
    if (loop <= 1)
    {
        return to_string(i);
    }
    else
    {
        string model = to_string(i) + "+\\frac{" + LaTex(loop - 1, i * 2) + "}{" + LaTex(loop - 1, i * 2 + 1) + "}";
        return model;
    }
}
int main(){
    int loop,i=1;
    cin>>loop;
    cout<<LaTex(loop,i)<<endl;
    return 0;
}