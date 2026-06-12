#include<bits/stdc++.h>
using namespace std;



/**
* The node class, although it doesn’t seem to do much right now,
would be useful later on.
*/
class Node
{
public:
int val = __INT32_MAX__;
};
int leaves = 0;
/**
* Builds a segment tree from the original array
* @param A : the original array of numbers
* @return vector<Node> : the segment tree
*/


void updatetree(vector<Node>& ST,int i,int x){
    i += leaves -1;
    ST[i].val =  x;

    for(int j = floor((i - 1)/2.0); j >= 0; j = floor((j - 1)/2.0)){
        ST[j].val = min(ST[2*j +1].val,ST[2*j +2].val);
    }

   

}
vector<Node> buildTree(vector<int> & A){
    double temp = log(A.size())/log(2);

    if(temp==(int)temp){
        leaves = 1<<(int)temp;
    }
    else leaves = 1<<(int)(temp+1);
    vector<Node> ST(2*leaves -1);


for(int i = 0; i < ST.size(); i++){ 
    ST[i] = Node();


}
for(int i = 0; i < ST.size(); i++){
    ST[i +leaves -1].val = A[i];

}







for(int i = leaves- 2; i >= 0; i--) ST[i].val = min(ST[2 * i + 1].val, ST[2 * i + 2].val);
return ST;
}










