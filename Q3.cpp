#include<iostream>
#include<string>
#include<vector>
#include<unordered_set>
#include<algorithm>
using namespace std;
struct listoffood{
    int price;
    string food;
};
int numoffoods(){
    int number=0;
    cin>>number;
    return number;
}
vector<string> strategy(vector<listoffood> &items,vector<string> &choseditems, double x,int l,int r,int totalprice,int i){
    if(i==items.size()){
    return choseditems;}
    totalprice=totalprice+items[i].price;
    choseditems.push_back(items[i].food);
    double price_with_VAT=totalprice + (10*(totalprice/100));
    double discount= (price_with_VAT*(x/100));
    if(totalprice>=l){
        if(discount>r){
            choseditems.pop_back();
            totalprice=totalprice-items[i].price;
            return strategy(items,choseditems,x,l,r,totalprice,i+1);
        }
        else{
        return strategy(items,choseditems,x,l,r,totalprice,i+1);
        }
    }
    return strategy(items,choseditems,x,l,r,totalprice,i+1);
}
vector<listoffood> listofitems(int NUMBER){
    vector<listoffood> lists(NUMBER);
    for(int index=0;index<NUMBER;index++){
        cin>> lists[index].food>>lists[index].price;
    }
    return lists;
}
int main(){
    int input=numoffoods();
    double x=numoffoods();
    int l=numoffoods();
    int r=numoffoods();
    vector<listoffood> meno=listofitems(input);
    int totalprice=0;
    vector<string> chosedfoods;
    vector<string> Final_choose=strategy(meno,chosedfoods,x,l,r,totalprice,0);
    for(const string &nameofitems : Final_choose){
        cout<< nameofitems<<endl;
    }
    return 0;
}