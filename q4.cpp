#include <iostream>
#include <limits>

using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
    Node(int val) : data(val), left(nullptr), right(nullptr) {}
};

bool isBSTUtil(Node* node, long long min, long long max) {
    if (node == nullptr) return true;
    
    if (node->data <= min || node->data >= max) return false;
    
    return isBSTUtil(node->left, min, node->data) && 
           isBSTUtil(node->right, node->data, max);
}

bool isBST(Node* root) {
    long long minVal = numeric_limits<long long>::min();
    long long maxVal = numeric_limits<long long>::max();
    return isBSTUtil(root, minVal, maxVal);
}

void deleteTree(Node* node) {
    if (node == nullptr) return;
    deleteTree(node->left);
    deleteTree(node->right);
    delete node;
}

int main() {
    Node* root1 = new Node(10);
    root1->left = new Node(5);
    root1->right = new Node(15);
    root1->left->left = new Node(3);
    root1->left->right = new Node(7);

    if (isBST(root1)) {
        cout << "Tree 1 is a BST (Correctly determined)\n";
    } else {
        cout << "Tree 1 is NOT a BST\n";
    }

    Node* root2 = new Node(10);
    root2->left = new Node(5);
    root2->right = new Node(15);
    root2->left->right = new Node(12);

    if (isBST(root2)) {
        cout << "Tree 2 is a BST\n";
    } else {
        cout << "Tree 2 is NOT a BST (Correctly determined)\n";
    }

    deleteTree(root1);
    deleteTree(root2);

    return 0;
}