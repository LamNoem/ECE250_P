#include <iostream>
#include <iostream>
#include <string>
using namespace std;

 //BTreeNode represents a single node in a B-tree.

//Each node stores up to (2*t - 1) keys and up to (2*t) child pointers.
//keys[0..n-1] are the valid keys in sorted order.
//children[0..n] are pointers to subtrees between/around the keys.

//The tree maintains the B-tree properties:
//All leaves at the same depth
 //Node (except possibly root) has at least (t-1) keys and at most (2*t-1) keys
 
class BTreeNode {
public:
    bool leaf;              // true if this node is a leaf (no children)
    int n;                  // current number of keys stored in this node
    int *keys;              // pointer to array of keys, capacity (2*t - 1)
    BTreeNode **children;   // pointer to array of child pointers, capacity (2*t)
    int t;                  // minimum degree of the B-tree

    
    //Constructor: creates an empty node with given minimum degree and leaf flag.
    // t_ : minimum degree
    //leaf_ : true if node should be leaf, false if internal
    
    //time complexity: O(t)
    BTreeNode(int t_, bool leaf_) : leaf(leaf_), n(0), keys(nullptr), children(nullptr), t(t_) {
        // Allocate space for the maximum number of keys (2*t - 1)
        keys = new int[2 * t - 1];

        // Allocate space for the maximum number of children (2*t)
        children = new BTreeNode *[2 * t];

        // Initialize all children pointers to nullptr
        // This loop iterates over all possible child slots and sets them to null.
        for (int i = 0; i < 2 * t; ++i) {
            children[i] = nullptr;
        }
    }

    
    //Destructor: frees dynamically allocated arrays 'keys' and 'children'.
    //Note: does NOT delete child nodes themselves; that is handled by BTree::destroy().
    
    //time complexity: O(t)
    ~BTreeNode() {
        delete[] keys;
        delete[] children;
    }

    
    //search(k, index_out)
    
    //Searches the subtree rooted at this node for the key 'k'.
    
    //Returns:
    //Pointer to the BTreeNode that contains 'k' if found, and sets index_out
    //to the index in keys[] where k is stored.
    //nullptr if the key does not exist in this subtree.
    
    //time complexity: O(logn)
    BTreeNode *search(int k, int &index_out) {
        int i = 0;

        // Loop: move forward while current key is smaller than k.
        // This finds the smallest index i such that keys[i] >= k, or i == n.
        while (i < n && k > keys[i]) {
            ++i;
        }

        // If keys[i] == k and i is within current number of keys,
        // we have found the key in this node.
        if (i < n && k == keys[i]) {
            index_out = i;
            return this;
        }

        // If this is a leaf node, then the key is not present in this subtree.
        if (leaf) {
            return nullptr;
        }

        // Otherwise, recursively search in the appropriate child subtree.
        // children[i] is the subtree that might contain k.
        return children[i]->search(k, index_out);
    }

    
     //traverse(out)
    
    //Performs an in-order traversal of the subtree rooted at this node.
    //Keys are printed to the provided output stream 'out' in sorted order.
     
    //For each key keys[i], we:
    //First traverse the i-th child (if it exists and node is not leaf),
    //Then print keys[i].
    //After the loop, we traverse the (n)-th child as well.
    
    //time complexity: O(n)
    void traverse(std::ostream &out) const {
        int i;

        // Loop over each key in this node
        for (i = 0; i < n; ++i) {
            // If this node is not a leaf and the i-th child exists,
            // recursively traverse that child before printing keys[i].
            if (!leaf && children[i] != nullptr) {
                children[i]->traverse(out);
            }

            // Print the i-th key.
            out << keys[i] << " ";
        }

        // After processing all keys, we still need to traverse the last child (child n),
        // because in a B-tree node with n keys there are (n+1) children.
        if (!leaf && children[i] != nullptr) {
            children[i]->traverse(out);
        }
    }

    
    //insertNonFull(k)
    
    //Inserts a new key 'k' into the subtree rooted at this node.
     //Precondition: this node is guaranteed to be NON-FULL (n < 2*t - 1).
     
    //Behavior:
    //If this node is a leaf: insert k into keys[] in sorted position.
    //if this node is internal: find the child that should contain k.
    //If that child is full, split it first, then descend into the correct child.
    
    //time complexity: O(logn)
    void insertNonFull(int k) {
        // Start from the last key index
        int i = n - 1;

        if (leaf) {
            // Case 1: this node is a leaf.
            // We insert the new key into this node directly.

            // Loop: shift all keys greater than k one position to the right.
            // We start from the last key and move backward until we find
            // the correct place for k.
            while (i >= 0 && k < keys[i]) {
                keys[i + 1] = keys[i];
                --i;
            }

            // Place k into the correct position (i+1).
            keys[i + 1] = k;

            // Increase the key count.
            ++n;
        } else {
            // Case 2: this node is not a leaf.
            // We need to find the child that should receive k.

            // Loop: move left while k is less than keys[i],
            // to find the index of the child to descend into.
            while (i >= 0 && k < keys[i]) {
                --i;
            }

            // Child index that should contain k
            ++i;

            // Before descending, check if the chosen child is full.
            if (children[i]->n == 2 * t - 1) {
                // Split the full child at index i.
                splitChild(i, children[i]);

                // After splitting, the middle key from children[i] has moved up
                // into this node, and children[i] was split into two nodes:
                // children[i] and children[i+1].
                //
                // We decide whether k should go into the left or right of these.
                if (k > keys[i]) {
                    ++i;
                }
            }

            // Now children[i] is guaranteed to be non-full.
            // Insert k into that subtree.
            children[i]->insertNonFull(k);
        }
    }

    
     //splitChild(i, y)
    
    //Splits the full child node 'y' at index 'i' of this node's children[].
    
    //Preconditions:
    //y is a child of this node: children[i] == y
    //y is FULL: y->n == 2*t - 1
    
    //Postconditions:
     //y is split into two nodes: left part stays in y, right part moves to new node z.
     //The middle key of y is moved up into this node's keys[] at position i.
     //children[i] becomes left child (y), children[i+1] becomes right child (z).
     
    //time complexity: O(t)
    void splitChild(int i, BTreeNode *y) {
        // Create new sibling node z that will store the right (t-1) keys of y.
        BTreeNode *z = new BTreeNode(t, y->leaf);
        z->n = t - 1;

        // Loop: copy the last (t-1) keys from y into z.
        // y->keys[t .. 2*t-2] are moved into z->keys[0 .. t-2].
        for (int j = 0; j < t - 1; ++j) {
            z->keys[j] = y->keys[j + t];
        }

        // If y is not a leaf, then we also move its last t children to z.
        if (!y->leaf) {
            // Loop: copy children pointers y->children[t .. 2*t-1]
            // into z->children[0 .. t-1].
            for (int j = 0; j < t; ++j) {
                z->children[j] = y->children[j + t];
            }
        }

        // Reduce the key count of y: it now keeps only the left (t-1) keys.
        y->n = t - 1;

        // We are now going to insert z as a new child of this node.
        // First, shift existing children to the right to make space at index (i+1).
        //
        // Loop: move children[j] to children[j+1], starting from the rightmost.
        for (int j = n; j >= i + 1; --j) {
            children[j + 1] = children[j];
        }

        // Set the new child pointer at index (i+1) to z.
        children[i + 1] = z;

        // Next, we must insert the middle key of y into this node's keys[].
        // Shift keys to the right, starting from index (n-1) down to i.
        for (int j = n - 1; j >= i; --j) {
            keys[j + 1] = keys[j];
        }

        // Move the middle key of y (originally at y->keys[t-1]) up into this node.
        keys[i] = y->keys[t - 1];

        // This node now has one more key.
        ++n;
    }

    
    //remove(k)
     
    //Removes the key 'k' from the subtree rooted at this node, if it exists.
     
     //This follows the standard B-tree deletion algorithm:
     //If k is in this node and this node is a leaf: remove it directly.
     //If k is in this node and this node is internal: replace it with predecessor
     //or successor, or merge children and recurse.
     //If k is not in this node: ensure the appropriate child has at least t keys
     //before recursing into it (may involve borrowing or merging siblings).
     
    //time complexity: O(logn)
    void remove(int k) {
        // Find the first index 'idx' such that keys[idx] >= k.
        int idx = findKey(k);

        // Case 1: key is present in this node at index idx.
        if (idx < n && keys[idx] == k) {
            if (leaf) {
                // If this is a leaf node, remove the key directly from this node.
                removeFromLeaf(idx);
            } else {
                // If this is an internal node, use more complex procedure.
                removeFromNonLeaf(idx);
            }
        } else {
            // Case 2: key is not present in this node.

            // If this is a leaf node, then the key is not in the tree.
            if (leaf) {
                return;
            }

            // Determine whether the key is possibly in the last child.
            bool flag = (idx == n);

            // Before recursing into children[idx], ensure it has at least t keys.
            if (children[idx]->n < t) {
                fill(idx);
            }

            // After fill(), the structure might have changed (merging with sibling).
            // If we merged the last child, then the key might now be in children[idx-1].
            if (flag && idx > n) {
                children[idx - 1]->remove(k);
            } else {
                children[idx]->remove(k);
            }
        }
    }

private:
    
     //findKey(k)
    
     //Helper function that finds the first index 'idx' such that keys[idx] >= k,
     //or returns n if all keys are smaller than k.
     
     // Returns:
     //The index where k is found or where it would be inserted.
     
    //time complexity: O(t)
    int findKey(int k) const {
        int idx = 0;

        // Loop: advance idx while keys[idx] < k and idx is within the number of keys.
        while (idx < n && keys[idx] < k) {
            ++idx;
        }
        return idx;
    }

    
    //removeFromLeaf(idx)
     
    //Removes the key at position idx from a leaf node.
     
    //Behavior:
    //Shift all keys after keys[idx] one position to the left.
    //Decrease the key count n.
    
    //time complexity: O(t)
    void removeFromLeaf(int idx) {
        // Loop: move keys[i] to keys[i-1] for i from (idx+1) up to (n-1).
        for (int i = idx + 1; i < n; ++i) {
            keys[i - 1] = keys[i];
        }

        // Decrement count of keys.
        --n;
    }

    
    //removeFromNonLeaf(idx)
    
     //Removes the key at position idx from an internal node.
     
     //Let k = keys[idx].
     //There are three sub-cases:
     //1) If the left child (children[idx]) has at least t keys,
     // replace k with its predecessor and delete that predecessor in the left subtree.
     //2) Else if the right child (children[idx+1]) has at least t keys,
     //replace k with its successor and delete that successor in the right subtree.
     //3) Otherwise, both children have (t-1) keys, so merge them and recurse.
     
    //time complexity: O(t)
    void removeFromNonLeaf(int idx) {
        int k = keys[idx];

        // Case 1: left child has at least t keys.
        if (children[idx]->n >= t) {
            int pred = getPred(idx);
            keys[idx] = pred;                // Replace k with predecessor.
            children[idx]->remove(pred);     // Remove predecessor from left subtree.
        }
        // Case 2: right child has at least t keys.
        else if (children[idx + 1]->n >= t) {
            int succ = getSucc(idx);
            keys[idx] = succ;                // Replace k with successor.
            children[idx + 1]->remove(succ); // Remove successor from right subtree.
        }
        // Case 3: both children have t-1 keys, merge them into one node.
        else {
            merge(idx);
            // After merge, k and the right child are merged into children[idx].
            // Now we remove k from this merged child.
            children[idx]->remove(k);
        }
    }

   
     //getPred(idx)
     
    //Returns the predecessor of keys[idx], i.e., the largest key in the subtree
     //rooted at children[idx].
     
    //time complexity: O(lgn)
    int getPred(int idx) {
        // Start from left child of keys[idx].
        BTreeNode *cur = children[idx];

        // Move to the rightmost child repeatedly until we reach a leaf.
        while (!cur->leaf) {
            cur = cur->children[cur->n];
        }

        // The predecessor is the last key in this leaf.
        return cur->keys[cur->n - 1];
    }

   
    ///getSucc(idx)
    
    //Returns the successor of keys[idx], i.e., the smallest key in the subtree
     //rooted at children[idx + 1].
    
    //time complexity: O(lgn)
    int getSucc(int idx) {
        // Start from right child of keys[idx].
        BTreeNode *cur = children[idx + 1];

        // Move to the leftmost child repeatedly until we reach a leaf.
        while (!cur->leaf) {
            cur = cur->children[0];
        }

        // The successor is the first key in this leaf.
        return cur->keys[0];
    }

    
    //fill(idx)
    
    //Ensures that the child children[idx] has at least t keys before recursion.
    //This may:
    //Borrow a key from the previous sibling.
    //Borrow a key from the next sibling.
    //Or merge with a sibling if neither has extra keys.
     
    //time complexity: O(t)
    void fill(int idx) {
        // If previous sibling exists and has at least t keys, borrow from it.
        if (idx > 0 && children[idx - 1]->n >= t) {
            borrowFromPrev(idx);
        }
        // Else if next sibling exists and has at least t keys, borrow from it.
        else if (idx < n && children[idx + 1]->n >= t) {
            borrowFromNext(idx);
        }
        // Otherwise, merge with a sibling.
        else {
            if (idx < n) {
                merge(idx);
            } else {
                merge(idx - 1);
            }
        }
    }

    
    //borrowFromPrev(idx)
    
    //Borrows a key from the previous sibling (children[idx-1]) to children[idx].
     
    //After this:
    //children[idx] gains one key and possibly one child.
    //The parent loses one key (moved down to children[idx]) but gains
     //sibling's last key in its place.
     
    //time complexity: O(t)
    void borrowFromPrev(int idx) {
        BTreeNode *child = children[idx];
        BTreeNode *sibling = children[idx - 1];

        // Shift child's keys and children one step right to make room at position 0.
        for (int i = child->n - 1; i >= 0; --i) {
            child->keys[i + 1] = child->keys[i];
        }
        if (!child->leaf) {
            for (int i = child->n; i >= 0; --i) {
                child->children[i + 1] = child->children[i];
            }
        }

        // Move a key from parent down to child at index 0.
        child->keys[0] = keys[idx - 1];

        // Move sibling's last child (if any) into child's first child slot.
        if (!child->leaf) {
            child->children[0] = sibling->children[sibling->n];
        }

        // Move sibling's last key up into the parent.
        keys[idx - 1] = sibling->keys[sibling->n - 1];

        // Update counts: child gains one key, sibling loses one.
        ++child->n;
        --sibling->n;
    }

   
    //borrowFromNext(idx)
     
    // Borrows a key from the next sibling (children[idx+1]) to children[idx].
     
    //After this:
    //children[idx] gains one key (at its end) and possibly one child.
     //The parent loses one key (moved down) but gains sibling's first key.
     
    //time complexity: O(t)
    void borrowFromNext(int idx) {
        BTreeNode *child = children[idx];
        BTreeNode *sibling = children[idx + 1];

        // Move parent key at 'idx' down to the end of child's keys.
        child->keys[child->n] = keys[idx];

        // If child is not leaf, move sibling's first child into child's new child.
        if (!child->leaf) {
            child->children[child->n + 1] = sibling->children[0];
        }

        // Move sibling's first key up to the parent to replace keys[idx].
        keys[idx] = sibling->keys[0];

        // Shift all sibling's keys one step left.
        for (int i = 1; i < sibling->n; ++i) {
            sibling->keys[i - 1] = sibling->keys[i];
        }

        // Shift sibling's children one step left if it is not leaf.
        if (!sibling->leaf) {
            for (int i = 1; i <= sibling->n; ++i) {
                sibling->children[i - 1] = sibling->children[i];
            }
        }

        // Update key counts in child and sibling.
        ++child->n;
        --sibling->n;
    }

    
    //merge(idx)
     
    //Merges children[idx] and children[idx+1] into a single node.
     
    // The key keys[idx] from this node is moved down between the two children,
    //and children[idx+1] is freed.
     
    //time complexity: O(t)
    void merge(int idx) {
        BTreeNode *child = children[idx];
        BTreeNode *sibling = children[idx + 1];

        // Bring the key from this node down into the child at position t-1.
        child->keys[t - 1] = keys[idx];

        // Copy all keys from sibling into child after position t-1.
        for (int i = 0; i < sibling->n; ++i) {
            child->keys[i + t] = sibling->keys[i];
        }

        // If sibling is not leaf, move its children to child as well.
        if (!child->leaf) {
            for (int i = 0; i <= sibling->n; ++i) {
                child->children[i + t] = sibling->children[i];
            }
        }

        // Shift keys in this node one step left starting from idx+1,
        // since keys[idx] has been moved down into child.
        for (int i = idx + 1; i < n; ++i) {
            keys[i - 1] = keys[i];
        }

        // Shift child pointers to remove the sibling pointer at idx+1.
        for (int i = idx + 2; i <= n; ++i) {
            children[i - 1] = children[i];
        }

        // Update key count in child: it gains 1 (from parent) + sibling->n keys.
        child->n += sibling->n + 1;

        // Reduce the key count of this parent node.
        --n;

        // Delete the now-unneeded sibling node.
        delete sibling;
    }
};


/*
 * BTree
 * -----
 * Represents the B-tree itself, with a pointer to the root node and minimum degree t.
 * Provides public operations:
 *  - search(k)
 *  - contains(k)
 *  - insert(k)
 *  - remove(k)
 *  - traverse()
 */
class BTree {
public:
    BTreeNode *root;  // pointer to the root node of the B-tree
    int t;            // minimum degree

   
    BTree(int t_) : root(nullptr), t(t_) {}

  
    //time complexity: O(n), where n is each node
    ~BTree() {
        destroy(root);
    }


    //time complexity: O(logn)
    BTreeNode *search(int k, int &index_out) const {
        if (root == nullptr) {
            return nullptr;
        }
        return root->search(k, index_out);
    }


    //time complexity: O(logn)
    bool contains(int k) const {
        int idx = -1;
        return search(k, idx) != nullptr;
    }

    //time complexity: O(logn)
    void insert(int k) {
        // If the tree is empty, allocate a new root node as a leaf and insert k.
        if (root == nullptr) {
            root = new BTreeNode(t, true);
            root->keys[0] = k;
            root->n = 1;
            return;
        }

        // If the root is full, we must grow the tree height.
        if (root->n == 2 * t - 1) {
            // Create a new root node, which will be an internal node.
            BTreeNode *s = new BTreeNode(t, false);

            // Make the old root a child of the new root.
            s->children[0] = root;
            s->n = 0;

            // Split the old root, which is child 0 of s.
            s->splitChild(0, root);

            // Decide which of the two children of s should receive k.
            int i = 0;
            if (k > s->keys[0]) {
                ++i;
            }

            // Insert k into the appropriate subtree.
            s->children[i]->insertNonFull(k);

            // Update root to point to the new root node.
            root = s;
        } else {
            // If root is not full, insert directly into it.
            root->insertNonFull(k);
        }
    }

    //time complexity: O(logn)
    void remove(int k) {
        if (root == nullptr) {
            return;
        }

        // Ask the root to remove k from its subtree.
        root->remove(k);

        // If the root has no keys after deletion:
        if (root->n == 0) {
            BTreeNode *oldRoot = root;

            // If root is a leaf, the tree becomes empty.
            if (root->leaf) {
                root = nullptr;
            } else {
                // Otherwise, make its first child the new root.
                root = root->children[0];
            }

            // Delete the old root node.
            delete oldRoot;
        }
    }

    //time complexity: O(n)
    void traverse(std::ostream &out = std::cout) const {
        if (root != nullptr) {
            root->traverse(out);
        }
    }

private:
    
    //destroy(node)
    
    //recursively deletes all nodes in the subtree rooted at 'node'.
    //used by the destructor to free the entire tree.
    //time complexity: O(n)
    void destroy(BTreeNode *node) {
        if (!node) {
            return;
        }

        // if node is internal, first destroy all children.
        if (!node->leaf) {
            for (int i = 0; i <= node->n; ++i) {
                destroy(node->children[i]);
            }
        }

        // then delete this node itself.
        delete node;
    }
};

int main() {
    int val;
    string cmd;

    // Create B-tree with minimum degree t = 3 
    BTree tree(3);

    while (cin >> cmd) {

        if (cmd == "INSERT") {
            cin >> val;
            if (!tree.contains(val)) {  
                tree.insert(val);
                cout << "success" << endl;
            } else {
                cout << "failure" << endl;
            }
        }

        else if (cmd == "ERASE") {
            cin >> val;
            if (tree.contains(val)) {
                tree.remove(val);
                cout << "success" << endl;
            } else {
                cout << "failure" << endl;
            }
        }

        else if (cmd == "SEARCH") {
            cin >> val;
            if (tree.contains(val)) {
                cout << "found" << endl;
            } else {
                cout << "not found" << endl;
            }
        }

        else if (cmd == "PRINT") {
            tree.traverse();
            cout << endl;          
        }

       
        else {
            break;
        }
    }

    return 0;
}