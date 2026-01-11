#include <iostream>
#include <cmath>
#include <vector>
#include <string>
#include <cstddef>
using namespace std;

class Node {
    public:
        int key;
        Node *left;
        Node *right;
        Node *parent;

        Node(int k){
            key = k;
            left = nullptr;
            right = nullptr;
            parent = nullptr;
        }
};

class BST {
private:
    Node *root;
    std::size_t tree_size;

    //  helper functions
    Node* getroot(){
        return root;
    }
    //time complexity: O(h) so worst case o(n) if unbalanced, O(logn) if balanced
    Node* search(Node *x, int k) const {
        // Recursive Search(T, k)
        if (x == nullptr || k == x->key) {
            return x;
        }
        if (k < x->key) {
            return search(x->left, k);
        } else {
            return search(x->right, k);
        }
    }
    //time complexity: O(h) so worst case o(n) if unbalanced, O(logn) if balanced
    Node* treeMinimum(Node *x) const {
        if (x == nullptr) return nullptr;
        while (x->left != nullptr) {
            x = x->left;
        }
        return x;
    }
    //time complexity: O(h) so worst case o(n) if unbalanced, O(logn) if balanced
    Node* treeMaximum(Node *x) const {
        if (x == nullptr) return nullptr;
        while (x->right != nullptr) {
            x = x->right;
        }
        return x;
    }
    //time complexity: O(h) so worst case o(n) if unbalanced, O(logn) if balanced
    Node* treeSuccessor(Node *x) const {
        if (x == nullptr) return nullptr;

        // Case 1: right subtree exists
        if (x->right != nullptr) {
            return treeMinimum(x->right);
        }

        // Case 2: go up until we come from a left child
        Node *y = x->parent;
        while (y != nullptr && x == y->right) {
            x = y;
            y = y->parent;
        }
        return y;
    }
    //time complexity: O(h) so worst case o(n) if unbalanced, O(logn) if balanced
    Node* treePredecessor(Node *x) const {
        if (x == nullptr) return nullptr;

        // Case 1: left subtree exists
        if (x->left != nullptr) {
            return treeMaximum(x->left);
        }

        // Case 2: go up until we come from a right child
        Node *y = x->parent;
        while (y != nullptr && x == y->left) {
            x = y;
            y = y->parent;
        }
        return y;
    }
    //time complexity: O(n) 
    void inorderTreeWalk(Node *x, std::ostream &out) const {
        if (x != nullptr) {
            inorderTreeWalk(x->left, out);
            out << x->key << ' ';
            inorderTreeWalk(x->right, out);
        }
    }
    //time complexity: O(1)
    void transplant(Node *u, Node *v) {
        // Replace subtree rooted at u with subtree rooted at v
        if (u->parent == nullptr) {
            root = v;
        } else if (u == u->parent->left) {
            u->parent->left = v;
        } else {
            u->parent->right = v;
        }
        if (v != nullptr) {
            v->parent = u->parent;
        }
    }

    void destroy(Node *x) {
        if (x != nullptr) {
            destroy(x->left);
            destroy(x->right);
            delete x;
        }
    }

public:
    // constructors / destructor 
    BST(){
        root = nullptr;
        tree_size = 0;
    }

    ~BST() {
        destroy(root);
    }

    // basic info
    std::size_t size() const {
        return tree_size;
    }

    bool empty() const {
        return tree_size == 0;
    }

    //search by key 
    //time complexity: O(h) so worst case o(n) if unbalanced, O(logn) if balanced
    bool contains(int k) const {
        return search(root, k) != nullptr;
    }

    // insert
    //time complexity: O(h) so worst case o(n) if unbalanced, O(logn) if balanced
    void insert(int k) {
        Node *z = new Node(k);
        Node *y = nullptr;
        Node *x = root;

        // Find insertion point
        while (x != nullptr) {
            y = x;
            if (z->key < x->key) {
                x = x->left;
            } else {
                x = x->right;
            }
        }

        z->parent = y;

        if (y != nullptr) {
            if (z->key < y->key) {
                y->left = z;
            } else {
                y->right = z;
            }
        } else {
            // Tree was empty
            root = z;
        }

        ++tree_size;
    }

    // erase 
    //time complexity: O(h) so worst case o(n) if unbalanced, O(logn) if balanced
    bool erase(int k) {
        Node *z = search(root, k);
        if (z == nullptr) return false;

        if (z->left == nullptr) {
            // Case: only right child (or none)
            transplant(z, z->right);
        } else if (z->right == nullptr) {
            // Case: only left child
            transplant(z, z->left);
        } else {
            // Case: two children – use successor
            Node *y = treeMinimum(z->right);

            //successor is not immediate child of z (node to delete)
            //successor has no left child always
            //remove y from its spot with its right path
            //attach right subtree of z to successor
            if (y->parent != z) {
                //right path of successor replaces successor in its place
                transplant(y, y->right);
                //right path of node to delete becomes right path of successor
                y->right = z->right;
                //if successor is not nullptr, successor is new parent of the old z->right
                if (y->right != nullptr) {
                    y->right->parent = y;
                }
            }

            
            //successor is immediate child of node to delete
            //replace z with successor
            transplant(z, y);
            //attach z left branch to successor
            y->left = z->left;
            if (y->left != nullptr) {
                y->left->parent = y;
            }
        }

        delete z;
        --tree_size;
        return true;
    }
    //gets min or max value from tree
    // min / max 
    //cant return an int because tree might be empty
    //so i pass an argument to be modified
    //time complexity: O(h) so worst case o(n) if unbalanced, O(logn) if balanced
    bool min(int &out) const {
        Node *m = treeMinimum(root);
        if (m == nullptr) return false;
        out = m->key;
        return true;
    }

    bool max(int &out) const {
        Node *m = treeMaximum(root);
        if (m == nullptr) return false;
        out = m->key;
        return true;
    }

    //time complexity: O(n) 
    // inorder printing, default prints to cout, thank u ece150
    void print_inorder(std::ostream &out = std::cout) const {
        inorderTreeWalk(root, out);
        out << '\n';
    }
};


int main(){
    int val1;
    
    BST tree = BST();

    int val2;

    string cmd;

    while(cin >> cmd){
        
        if(cmd == "INSERT"){
            cin >> val1 ;
            tree.insert(val1);
            //cout << "success" << endl;
        }
        else if(cmd == "ERASE"){
            cin >> val1;
            tree.erase(val1);
        }else if(cmd == "PRINT"){
            //cin >> val1;
            tree.print_inorder();
        
        }else if(cmd == "MIN"){
            //cin >> val1;
            int min = 0;
            if(tree.min(min)){
                cout << min << endl;
            }else{
                cout << "tree is empty" << endl;
            }
        
        }else if(cmd == "MAX"){
            //cin >> val1;
            int max = 0;
            if(tree.max(max)){
                cout << max << endl;
            }else{
                cout << "tree is empty" << endl;
            }
        
        }else{

            break;
        }
        
    }

    return 0;

}