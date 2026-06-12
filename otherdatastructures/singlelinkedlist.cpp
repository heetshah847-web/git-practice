#include<bits/stdc++.h>
using namespace std;
struct Node{
    int data;
    Node* next;
};
Node* arrtoll(vector<int>& arr){
    if(!(arr.size())) return nullptr;
    Node* head =  new Node{arr[0],nullptr};
    Node* tail = head;
    int n =arr.size();
    for(int i=1;i<n;i++){
        tail= new Node{arr[i],NULL};
        tail=tail->next;
        
    
    }
    return head;
}
Node* insertpos(Node* head,int pos,int val){
    if(pos<1) return head;
    else{
        Node* nn = new Node{val,nullptr};
        Node* cn = head;
        int count=0;
        while(true){
            if(count==pos -1){
                nn->next=cn->next;
                cn->next = nn;
                break;


            }
            else{
                cn=cn->next;
                count++;
            }
        }
        
    }
    Node* cn = head;
        return cn;
}

Node* insertathead(Node*head,int val){
    Node* a = new Node{val,head};
    return a;

}
Node* insertattail(Node*head,int val){
    Node* a= head;
    Node* b = new Node{val,nullptr};
    if(head==nullptr) return b;
    while(true){
        if(a->next !=nullptr){
            a=a->next;
        }
        else{
            a->next = b;
            break;

        }
    }
    return head;
}
Node* deletehead(Node* head){
    Node* a = head->next;
    delete head;
    return a;



}
Node* deletetail(Node*head){
    Node* prev;
    Node* a=head;
    if(a==nullptr) return nullptr;
    if(a->next==nullptr){
        delete a;
        return nullptr;
    }
    while(a->next !=nullptr){
        prev=a;
        a=a->next;


    }
    prev->next = nullptr;
    delete a;
    return head;
    
}

Node* deleteany(Node* head,int pos){
    int count=1;
    Node* a = head;
    Node* b;
     Node* c;
    

    while(true){
        if(count==pos-1){
            b=a;
            a=a->next;
            c=a->next;
            delete a;
            break;


            
        }
        else{
            a=a->next;
            count++;
        }
        
    }
    return head;

    
}


int main(){
    int n;
    cin>>n;
    vector<int> arr(n);
    for(int i=0;i<n;i++){

        cin>>arr[i];

    }



}