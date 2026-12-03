#include<iostream>
#include<vector>
#include<list>
#include<algorithm>
using namespace std;
int numberofpeoples(){
    int num;
    cin>>num;
    return num;
}
vector<int> ages(int count){
    vector<int> agesofpeople;
    for(int i=0;i<count;i++){
        int number;
        cin>>number;
        agesofpeople.push_back(number);
    }
    return agesofpeople;
}
int maxnumberinleft(vector<int>::iterator start,vector<int>::iterator end,vector<int>&numbers,int maxNum){
    if(start==end || *end==0){
        return maxNum;
    }
    maxNum=max(maxNum,*prev(end));
    return maxnumberinleft(start,prev(end),numbers,maxNum);
}
int maxnumberinright(vector<int>::iterator aghaz,vector<int>::iterator payan,vector<int>&numbers,int maxNum){
    if(aghaz==payan|| *aghaz==0){
        return maxNum;
    }
    maxNum=max(maxNum,*aghaz);
    return maxnumberinright(next(aghaz),payan,numbers,maxNum);
}
void assignmoney(vector<int>::iterator first,vector<int>::iterator last,vector<int>&numbers,vector<int> &givemoney,vector<int> &getmoney ){
    if(all_of(numbers.begin(),numbers.end(),[](int number){
        return number==0;
    }))
    {
        return;
    }
    auto maxnumber=max_element(first,last);
    if(maxnumber==last){
        return;
    }
    auto it=find(numbers.begin(),numbers.end(),*maxnumber);
    int maxindex=distance(numbers.begin(),it);
        if(it !=numbers.end()){
            int max=0,temp,i,Index1,Index2,money;
            vector<int> checkright;
            vector<int> checkleft;
            i=distance(numbers.begin(),it);
            temp=givemoney[i];
            int max_right=maxnumberinright(numbers.begin()+maxindex+1,numbers.end(),numbers,max);
            int max_left=maxnumberinleft(numbers.begin(),numbers.begin()+maxindex,numbers,max);
            if(max_right!=0 && max_left!=0){
                money=temp/2;
                auto it_in_right=find(numbers.begin(),numbers.end(),max_right);
                auto it_in_left=find(numbers.begin(),numbers.end(),max_left);
                Index1=distance(numbers.begin(),it_in_right);
                Index2=distance(numbers.begin(),it_in_left);
                getmoney[Index1]=getmoney[Index1]+money;
                getmoney[Index2]=getmoney[Index2]+money;
                numbers[i]=0;
            }
            else if (max_right != 0 && max_left == 0)
        {
            int money = temp;
            auto it_in_right = find(numbers.begin(), numbers.end(), max_right);
            int Index1 = distance(numbers.begin(),it_in_right);
            getmoney[Index1]=getmoney[Index1]+money;
            numbers[i] = 0;
        }
        else if (max_right == 0 && max_left != 0)
        {
            int money = temp;
            auto it_in_left = find(numbers.begin(), numbers.end(), max_left);
            int Index2 = distance(numbers.begin(), it_in_left);
            getmoney[Index2]=getmoney[Index2]+money;
            numbers[i] = 0;
        }
        else{
            getmoney[i]=getmoney[i]+temp;
            numbers[i]=0;
        }
        assignmoney(first,last,numbers,givemoney,getmoney);

        }
}
int main(){
    int number=numberofpeoples();
    vector<int> numbers=ages(number);
    vector<int> givemoney=ages(number);
    vector<int> getmoney(number,0);
    fill(getmoney.begin(),getmoney.end(),0);
    assignmoney(numbers.begin(), numbers.end(), numbers, givemoney, getmoney);
    for(int i=0;i<getmoney.size();i++){
        cout<<getmoney[i]<<" ";
    }
    cout<<endl;
    return 0;
}
