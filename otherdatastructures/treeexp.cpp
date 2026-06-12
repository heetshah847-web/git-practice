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

int maxnodetoroot(treenode* head){
    if(head==nullptr) return INT_MIN;
    return max(head->data,max(maxnodetoroot(head->right),maxnodetoroot(head->left)));



}

int sumnodetoroot(treenode* head){
    if(head==nullptr) return 0;
    return head->data + sumnodetoroot(head->right) + sumnodetoroot(head->left);
    
}




int main() {
    treenode* root = new treenode(1);
    root->left = new treenode(2);
    root->right = new treenode(3);
    root->left->left = new treenode(4);
    root->left->right = new treenode(5);

    return 0;
}

