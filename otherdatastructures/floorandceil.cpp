#include<bits/stdc++.h>
using namespace std;

struct treenode{
    int data;
    treenode* left;
    treenode* right;



    treenode(int val){
        data = val;
        left = nullptr;
        right = nullptr;
    }


};


int floorinbst(treenode* root,int key){
    int count = -1;
    
    if(root==nullptr) return -1;
    if(root->data==key) return root->data;
    if(root->data<key){
        count=max(count,root->data);
        return floorinbst(root->right,key);
    }
    if(root->data>key) return floorinbst(root->left,key);

    return count;

}

