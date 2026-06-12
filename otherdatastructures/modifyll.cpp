#include<bits/stdc++.h>
using namespace std;
int size;
struct Node{
    int data;
    Node* next;
};


Node* modifyll(Node*head){
    if(head==nullptr) return nullptr;
    if(head->next==nullptr) return head;
    Node* a=head;
    vector<int> v;
    while(a!=nullptr){
        v.push_back(a->data);
        a=a->next;
    }
   int n =v.size();
    Node* b= head;
    for(int i =0;i<n;i++){
        if(i<n/2){
            b->data=v[n-1-i] -v[i];
            b=b->next;
        }
        else{
            b->data=v[n-1-i];
            b=b->next;


        }


        


    }
    return head;


}
Node* takeinput(){
    Node* head = nullptr;
    Node* a = head;
    int x;
    while(cin>>x){
        if(x=='w'){
            break;
        }
        Node* a= new Node{x,nullptr};
        head->next=a;
    }
    return a;

}

int main(){
    Node* head = takeinput();
    head=modifyll(head);
    while(head!=nullptr){
        if(head->next==nullptr) cout<<head->data;
        else{
            cout<< head->data<< "->"<<endl;
            head=head->next;
        }
    }

   

}