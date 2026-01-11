#include <iostream>
#include <algorithm>
#include <cstddef>
using namespace std;


class Node {
    public:
        int key;
        int height;
        Node *left;
        Node *right;

        Node(int k) {
            key = k;
            height = 0;
            left = nullptr;
            right = nullptr;
        }
};


//avl class, balancing bst
class AVLTree {
    private:
        Node* root;
        std::size_t tree_size;// # nodes in tree

        // returns the height of that node, returns -1 if the node is nullptr
        int height(Node* n) const {
            if (n == nullptr) {
                return -1;
            }
            return n->height;
        }

        //returns balance factor of node, for nullptr, returns 0.
        int balance_factor(Node* n) const {
            if (n == nullptr) {
                return 0;
            }
            int hl = height(n->left);
            int hr = height(n->right);
            return hl - hr;
        }

        // returns nothing, recomputes and restores height of node
        void update_height(Node* n) {
            if (n != nullptr) {
                int hl = height(n->left);
                int hr = height(n->right);
                n->height = 1 + std::max(hl, hr);
            }
        }


        // deos SRR on A (if left left).
        // returns pointer to new root of this subtree after rotation (B)
        Node* rotate_right(Node* A) {
            Node* B = A->left;
            //branch in the way attaches to the left of problem node A
            Node* T2 = B->right;

            B->right = A;
            A->left = T2;

            update_height(A);
            update_height(B);

            return B;
        }

        // performs SLR on A
        // returns pointer to new root of this subtree after rotation (B)
        Node* rotate_left(Node* A) {
            Node* B = A->right;
            //branch in the way ataches to the right of problem node A
            Node* T2 = B->left;

            B->left = A;
            A->right = T2;

            update_height(A);
            update_height(B);

            return B;
        }

        //DLR, NB left-right inbalance means DLR
        //does first left rotation on A->left, then right rotation on A.
        //returns pointer to new root of this subtree after double rotation.
        Node* rotate_left_right(Node* A) {
            A->left = rotate_left(A->left);
            return rotate_right(A);
        }

        // DRL NB right-left inbalance means DRL (double right left)
        // does first right rotation on A->right, then left rotation on A.
        // returns pointer to new root of this subtree after double rotation.
        Node* rotate_right_left(Node* A) {
            A->right = rotate_right(A->right);
            return rotate_left(A);
        }


        //returns ointer to the root of the subtree after insertion and rebalancing.
        //time complexity: O(logn)
        Node* insert(Node* node, int key) {
            //standard BST insertion

            //find where to insert first at leafs

            //at leaf create new node and return it
            if (node == nullptr) {
                tree_size++;
                return new Node(key);
            }
            //go left in path
            if (key < node->key) {
                //if node left is nullpt thats what will be returned and we start the balancing
                node->left = insert(node->left, key);
            //go righ in path
            } else if (key > node->key) {
                node->right = insert(node->right, key);
            } else {
                // duplicate keys: do nothing, return existing node
                return node;
            }

            //if original or existing node is returned, bf factor will still be balanced and nothing will happen
            //insert only requires one rotation
            // Update height and rebalance on the way back up
            update_height(node);
            int bf = balance_factor(node);
            // we either inserted at node-left or node-right, parent (node) is the first possible problem node
            //rotation helpers return the node that replaced the problem node

            //recursively will go back up the, but after one rotation none of the bf cases should trigger
            // LL case
            if (bf > 1 && key < node->left->key) {
                return rotate_right(node);
            }
            // RR case
            if (bf < -1 && key > node->right->key) {
                return rotate_left(node);
            }
            // LR case
            if (bf > 1 && key > node->left->key) {
                return rotate_left_right(node);
            }
            // RL case
            if (bf < -1 && key < node->right->key) {
                return rotate_right_left(node);
            }

            // If balanced, just return current node
            return node;
        }

        //walks left until the leftmost node.
        //gives pointer to the node with minimum key in this subtree.
        Node* min_value_node(Node* node) {
            Node* curr = node;
            while (curr != nullptr && curr->left != nullptr) {
                curr = curr->left;
            }
            return curr;
        }

        
        //returns pointer to the root of the subtree after deletion and rebalancing.
        //time complexity: O(logn)
        Node* erase(Node* node, int key) {
            //standard BST deletion

            //find where to delete

            //nullptr in search path, node not found, return og node
            if (node == nullptr) {
                // Key not found in this subtree
                return node;
            }
            //go left
            if (key < node->key) {
                node->left = erase(node->left, key);
            //go right
            } else if (key > node->key) {
                node->right = erase(node->right, key);
            } else {
                // Node with the matching key found
                // 0 or 1 child
                if (node->left == nullptr || node->right == nullptr) {
                    //store child of node to be deleted
                    Node* temp;
                    if (node->left != nullptr) {
                        temp = node->left;
                    } else {
                        temp = node->right;
                    }
                    //no child just delete node
                    if (temp == nullptr) {
                        // No children: delete this node
                        temp = node;
                        node = nullptr;
                    } else {
                        // One child: copy child contents into this node and delete child
                        //just place child in the (parent) node to deletes place. then delete duplicate child.
                        *node = *temp;
                    }
                    delete temp;
                    tree_size--;
                } else {
                    // 2 children case: use successor (smallest in right subtree)
                    Node* succ = min_value_node(node->right);
                    //replace node to delete with successor
                    node->key = succ->key;
                    //erase successor
                    node->right = erase(node->right, succ->key);
                }
            }

            //here node has been deleted, need to rebalance
            //node is now child or replaced with successor (node is first problem node to consider)
            //returns will climb up and consider each node on pat up to root, for rebalancing
            //rotation helpers return the node that replaced the problem node

            // If the subtree is now empty, just return
            if (node == nullptr) {
                return node;
            }

            // Rebalance this node on the way back up
            update_height(node);
            int bf = balance_factor(node);

            // Left heavy
            if (bf > 1) {
                int child_bf = balance_factor(node->left);
                // LL case 
                if (child_bf >= 0) {
                    return rotate_right(node);
                }
                // LR case
                return rotate_left_right(node);
            }

            // Right heavy
            if (bf < -1) {
                int child_bf = balance_factor(node->right);
                // RR case 
                if (child_bf <= 0) {
                    return rotate_left(node);
                }
                // RL case
                return rotate_right_left(node);
            }

            // Balanced node
            return node;
        }


        //returns true if key is found in this subtree, false otherwise.
        //time complexity : O(lgn)
        bool contains(Node* node, int key) const {
            if (node == nullptr) {
                return false;
            }
            if (key < node->key) {
                return contains(node->left, key);
            }
            if (key > node->key) {
                return contains(node->right, key);
            }
            return true;
        }

        //time complexity: O(n)
        void clear(Node* node) {
            if (node != nullptr) {
                clear(node->left);
                clear(node->right);
                delete node;
            }
        }

        //time complexity: O(n)
        void inorder(Node* node) const {
            if (node != nullptr) {
                inorder(node->left);
                std::cout << node->key << " ";
                inorder(node->right);
            }
        }

    public:
        AVLTree() {
            root = nullptr;
            tree_size = 0;
        }

        ~AVLTree() {
            clear(root);
        }

        bool insert(int key) {
            int treesize_og = tree_size;
            root = insert(root, key);
            if(treesize_og == tree_size){
                return false;
            }else{
                return true;
            }
        }

        bool erase(int key) {
            int treesize_og = tree_size;
            root = erase(root, key);
            
            if(treesize_og == tree_size){
                return false;
            }else{
                return true;
            }
        }

        bool contains(int key) const {
            return contains(root, key);
        }

        std::size_t size() const {
            return tree_size;
        }

        bool empty() const {
            return tree_size == 0;
        }

        void inorder_print() const {
            inorder(root);
            std::cout << "\n";
        }
};


int main(){
    int val1;
 
    AVLTree tree = AVLTree();
    
    int val2;

    string cmd;
    
    
    

    while(cin >> cmd){
        
        if(cmd == "INSERT"){
            cin >> val1 ;
            if(tree.insert(val1)){
                cout << "success" << endl;
            }else{
                cout << "failure" << endl;
            }
            
        }
        else if(cmd == "ERASE"){
            cin >> val1;
            
            if (tree.erase(val1)){
                cout << "success" << endl;
            }else{
                cout << "failure" << endl;
            }
            
        }else if(cmd == "SEARCH"){
            cin >> val1;
            if(tree.contains(val1)){
                cout << "found" << endl;
            }else{
                cout << "not found" << endl;
            }
        
        }else if(cmd == "SIZE"){
           int x= tree.size();
           cout << x << endl;
        }else if(cmd == "PRINT"){
            tree.inorder_print();
        }else{

            break;
        }
        
    }

    return 0;

}