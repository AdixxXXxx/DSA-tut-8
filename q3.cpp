#include <iostream>
#include <algorithm>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
    Node(int v){ data=v; left=right=NULL; }
};

Node* insert(Node* root, int val){
    if(!root) return new Node(val);
    if(val < root->data) root->left = insert(root->left,val);
    else if(val > root->data) root->right = insert(root->right,val);
    return root;
}

Node* findMin(Node* root){
    while(root->left) root = root->left;
    return root;
}

Node* deleteNode(Node* root, int key){
    if(!root) return NULL;
    if(key < root->data) root->left = deleteNode(root->left,key);
    else if(key > root->data) root->right = deleteNode(root->right,key);
    else {
        if(!root->left && !root->right){
            delete root; return NULL;
        }
        else if(!root->left){
            Node* t = root->right; delete root; return t;
        }
        else if(!root->right){
            Node* t = root->left; delete root; return t;
        }
        Node* t = findMin(root->right);
        root->data = t->data;
        root->right = deleteNode(root->right, t->data);
    }
    return root;
}

int maxDepth(Node* root){
    if(!root) return 0;
    return 1 + max(maxDepth(root->left), maxDepth(root->right));
}

int minDepth(Node* root){
    if(!root) return 0;
    if(!root->left && !root->right) return 1;
    if(!root->left) return 1 + minDepth(root->right);
    if(!root->right) return 1 + minDepth(root->left);
    return 1 + min(minDepth(root->left), minDepth(root->right));
}

void inorder(Node* root){
    if(!root) return;
    inorder(root->left);
    cout<<root->data<<" ";
    inorder(root->right);
}

int main(){
    Node* root = NULL;

    int arr[] = {20,10,5,15,30,25,35};
    for(int x: arr) root = insert(root,x);

    cout<<"Inorder: ";
    inorder(root);

    cout<<"\nMax Depth: "<<maxDepth(root);
    cout<<"\nMin Depth: "<<minDepth(root);

    root = deleteNode(root,10);
    cout<<"\nAfter deleting 10: ";
    inorder(root);

    return 0;
}
