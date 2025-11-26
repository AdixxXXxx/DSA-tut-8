#include <iostream>
#include <climits>   
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
    Node(int v) { data = v; left = right = NULL; }
};

Node* insert(Node* root, int val) {
    if (!root) return new Node(val);
    if (val < root->data) root->left = insert(root->left, val);
    else root->right = insert(root->right, val);
    return root;
}

void inorder(Node* root, int &mn, int &mx) {
    if (!root) return;

    inorder(root->left, mn, mx);

    cout << root->data << " ";
    if (root->data < mn) mn = root->data;   
    if (root->data > mx) mx = root->data;   

    inorder(root->right, mn, mx);
}

int main() {
    Node* root = NULL;

    int arr[] = {20, 10, 5, 15, 30, 25, 35};
    for (int x : arr) root = insert(root, x);

    int mn = INT_MAX, mx = INT_MIN;

    cout << "Inorder Traversal: ";
    inorder(root, mn, mx);

    cout << "\nMinimum element: " << mn;
    cout << "\nMaximum element: " << mx;

    return 0;
}
