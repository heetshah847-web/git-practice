#include<bits/stdc++.h>

using namespace std;


struct NODE{
    int val;
    NODE* left;
    NODE* right;

    int val(int data){
        val = data;
        NODE * a = new NODE(val,nullptr,nullptr);
        
    }
};

bool validbst(NODE* root,int min,int max){
    if(!root) return true;
    if(root->left==nullptr && root->right==nullptr) return true;
    if(root->val>=max || root->val<=min) return false;
    return validbst(root->left,min,root->val) && validbst(root->right,root->val,max);
}
void insertbst(NODE* root,int data){
    if(root==nullptr) return;
    if(root->val> data) insertbst(root->left,data);
    if(root->val<data) insertbst(root->right,data);
    
}