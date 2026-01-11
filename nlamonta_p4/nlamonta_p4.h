#ifndef NLAMONTA_P4_H
#define NLAMONTA_P4_H

#include <cctype>
#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <string>
#include <fstream>
#include <sstream>
#include <tuple>
#include <stdexcept>
using namespace std;



class illegal_exception {};



// Node in the tree

class GraphNode {
    private:
        string label{""};
        string id{""};
        string name{""};
        //edge list
        //could sort this by double: weight
        //(node, weight, label)
        vector<std::tuple<GraphNode*, double, string>> adjacent;

        //for path finding algos
        double d{0};
        GraphNode* parent{nullptr};
        int finish{0};
        int color{0}; //0:white, 1:gray, 2:black

        int heap_index{-1};  // NEW: position in heap array

    public: 
        int get_heap_index(){return heap_index;}
        void set_heap_index(int idx){
            heap_index = idx;
        }
        void printadj(){
            for(int i =0; i < adjacent.size(); i++){
                if(get<0>(adjacent[i])!=nullptr){
                    cout << get<0>(adjacent[i])->getid() << " ";
                }
            }
            cout << endl;
        }

        GraphNode(){};
        GraphNode(string i, string n, string l){
            label = l;
            id = i;
            name = n;
        }
        ~GraphNode(){}
        double getd(){
            return d;
        }
        void setd(double i){
            d = i;
        }
        GraphNode* getparent(){
            return parent;
        }
        void setparent(GraphNode* p){
            parent = p;
        }
        int getfinish(){
            return finish;
        }
        void setfinish(int i){
            finish = i;
        }
        int getcolor(){
            return color;
        }
        void setcolor(int i){
            color = i;
        }

        string getlabel(){
            return label;
        }
        void setlabel(string l){
            label = l;
        }
        string getid(){
            return id;
        }
        void setid(string i){
            id = i;
        }
        string getname(){
            return name;
        }
        void setname(string n){
            name = n;
        }

        tuple<GraphNode*, double, string> getadj(int a){
            if(a < adjacent.size()){
                return adjacent[a];
            }
            return make_tuple(nullptr,0,"");
        }

        int num_edges(){
            return adjacent.size();
        }

        // double wgt(GraphNode* v){
        //     //string ID = v->getid();
        //     for(int i=0; i<adjacent.size(); i++){
        //         if(get<0>(adjacent[i]) != nullptr &&(get<0>(adjacent[i])== v)){
        //             return get<1>(adjacent[i]);
        //         }
        //     }
        //     return -1;
        // }

        //returns true if a vertice ID is adj to this vert
        //worst case: O(degree of this node)
        bool isadj(string dest_ID){
            for(int i = 0; i < adjacent.size(); i++){
                if(get<0>(adjacent[i]) != nullptr){
                    
                    if(get<0>(adjacent[i])->getid() == dest_ID){
                        return true;
                    }
                }
            }
            return false;
        }

        //assumes dest vertice exists
        //worst case: O(degree of this node)
        void addadj(GraphNode* dest, double weight, string edge_l){
            //if edge already exists
            for(int i = 0; i < adjacent.size(); i++){
                if(get<0>(adjacent[i]) != nullptr){

                    if(get<0>(adjacent[i])->getid() == dest->getid()){
                        //edge already exist so update, weight and label
                        get<1>(adjacent[i]) = weight;
                        get<2>(adjacent[i]) = edge_l;
                        return;
                    }
                }
            }
            //edge doesnt already exists, assuming dest vertice exists

            adjacent.push_back(make_tuple(dest,weight,edge_l));
            return;
            
        }

        void remove_adj(string ID){
            for(int i = 0; i < adjacent.size(); i++){
                if(get<0>(adjacent[i]) != nullptr){
                    
                    if(get<0>(adjacent[i])->getid() == ID){
                        adjacent.erase(adjacent.begin() + i);
                        return;
                    }
                }
            }
            //return false;
        }

        
};


class Graph {
    private:
        vector<GraphNode*> vertices;

        int num_vertices{0};
        
    public:
        Graph(){
            num_vertices = 0;
        }
        ~Graph(){
            for(int i = 0 ; i < vertices.size(); i++){
                if(vertices[i] != nullptr){
                    delete vertices[i];
                }
            }
            vertices.clear();
        }
        GraphNode* exists(string ID){
            
            for(int i = 0; i < vertices.size(); i++){
                if(vertices[i] == nullptr){
                    continue;
                }
                if(vertices[i]->getid() == ID){
                    return vertices[i];
                }
            }
            return nullptr;
        }
        bool isValidID(const string &ID) {
            for (char c : ID) {
                if (!isalnum(c)) {         // from <cctype>, tests A-Z, a-z, 0-9
                    return false;
                }
            }
            return true;
        }
        void ENTITY(string ID, string name, string type);
        void ENTITY_SILENT(string ID, string name, string type);
        void RELATIONSHIP(string Source_ID, string label, string Destination_ID, double weight);
        void RELATIONSHIP_SILENT(string Source_ID, string label, string Destination_ID, double weight);
        void LOAD(string filename, string type);
        void PRINT(string ID);
        void DELETE(string ID);
        void PATH(string ID_1, string ID_2);
        double PATH_SILENT(string ID_1, string ID_2);
        void HIGHEST();
        void FINDALL(string Field_type, string Field_string);
        void MAX_PATH_FOR(string ID_1, vector<tuple<GraphNode* , GraphNode*, double >>&out);
        void EXIT();

        //relax modified for longest path
        // void relax(GraphNode* u, GraphNode* v){
        //     if (u->getd() < 0) return;        // don't relax from unreachable nodes

        //     double w = u->wgt(v);
        //     if (w < 0) return;                // or treat "no edge" case appropriately

        //     if(v->getd() < u->getd() + u->wgt(v) ){
        //         v->setd(u->getd() + u->wgt(v));
        //         v->setparent(u);
        //     }
        // }
        //relax modified for longest path, lower runtime
        void relax(GraphNode* u, GraphNode* v, double w){
            if (u->getd() < 0) return;        // don't relax from unreachable nodes

            if (w < 0) return;                // or treat "no edge" case appropriately

            if(v->getd() < u->getd() + w ){
                v->setd(u->getd() + w);
                v->setparent(u);
            }
        }

    
};

// Max-Heap of integers, using 1-based indexing as in the lecture pseudocode.
// data[0] is unused; the root of the heap is at index 1.
//heap/priority queue keyed by distance
class Heap {
private:
    std::vector<GraphNode* > data;  // data[1..heap_size] are valid heap elements
    int heap_size;          // number of elements currently in the heap

    // Return index of parent of node i.
    // Time complexity: O(1)
    int parent(int i) const {
        int p = i / 2;
        return p;
    }

    // Return index of left child of node i.
    // Time complexity: O(1)
    int left(int i) const {
        int l = 2 * i;
        return l;
    }

    // Return index of right child of node i.
    // Time complexity: O(1)
    int right(int i) const {
        int r = 2 * i + 1;
        return r;
    }

    void swap_nodes(int i, int j){
        std::swap(data[i], data[j]);
        if (data[i] != nullptr) data[i]->set_heap_index(i);
        if (data[j] != nullptr) data[j]->set_heap_index(j);
    }

    // HEAPIFY(A, i):
    // Assumes that the binary trees rooted at left(i) and right(i) are max-heaps,
    // but A[i] might be smaller than one of its children. This procedure lets
    // the value at A[i] "float down" so that the subtree rooted at i becomes
    // a max-heap again.
    //
    // Time complexity: O(log n) in the worst case (height of the heap).
    void heapify(int i) {
        int l = left(i);
        int r = right(i);

        int largest = i;

        // Compare node with left child
        if (l <= heap_size && data[l]->getd() > data[largest]->getd()) {
            largest = l;
        }

        // Compare current largest with right child
        if (r <= heap_size && data[r]->getd() > data[largest]->getd()) {
            largest = r;
        }

        // If one of the children is larger, swap and recurse
        if (largest != i) {
            swap_nodes(i, largest);    // keep heap_index in sync
            heapify(largest);
        }
    }

    void heapify_down(int i) {
        while (true) {
            int l = left(i);
            int r = right(i);
            int largest = i;

            if (l <= heap_size && data[l]->getd() > data[largest]->getd()) {
                largest = l;
            }
            if (r <= heap_size && data[r]->getd() > data[largest]->getd()) {
                largest = r;
            }
            if (largest != i) {
                swap_nodes(i, largest);
                i = largest;
            } else {
                break;
            }
        }
    }

    void heapify_up(int i) {
        while (i > 1 && data[parent(i)]->getd() < data[i]->getd()) {
            swap_nodes(i, parent(i));
            i = parent(i);
        }
    }

    // BUILD-HEAP:
    // Turns an arbitrary array into a max-heap by calling heapify on all
    // non-leaf nodes from floor(n/2) down to 1.
    //
    // Time complexity: O(n)
    void build_heap() {
        int start_index = heap_size / 2;
        for (int i = start_index; i >= 1; --i) {
            heapify_down(i);   // already uses swap_nodes
        }
        for (int i = 1; i <= heap_size; ++i) {
            if (data[i] != nullptr) data[i]->set_heap_index(i);
        }
    }


public:
    //logv
    void key_changed(GraphNode* x) {
        if (x == nullptr) return;

        int i = x->get_heap_index();
        if (i < 1 || i > heap_size) return;  // not in this heap

        int p = parent(i);
        // For our algorithm, d only ever increases from relax, so only heapify_up is needed.
        // But this version is robust: if d decreased, we heapify_down instead.
        if (i > 1 && data[p]->getd() < data[i]->getd()) {
            heapify_up(i);
        } else {
            heapify_down(i);
        }
    }

    // BUILD-HEAP:
    // Turns an arbitrary array into a max-heap by calling heapify on all
    // non-leaf nodes from floor(n/2) down to 1.
    //
    // Time complexity: O(n)
    void build_heap_pub() {
        int start_index = heap_size / 2;
        for (int i = start_index; i >= 1; --i) {
            heapify_down(i);   // already uses swap_nodes
        }
        for (int i = 1; i <= heap_size; ++i) {
            if (data[i] != nullptr) data[i]->set_heap_index(i);
        }
    }

    // Default constructor:
    // Creates an empty heap. We place a dummy value at data[0] so that
    // the first real element is at index 1, which matches the pseudocode.
    //
    // Time complexity: O(1)
    Heap() {
        // Reserve one dummy slot in the vector at index 0.
        data.clear();
        data.push_back(nullptr);   // unused dummy element
        heap_size = 0;
    }

    // // Constructor from a vector of values:
    // // Copies the given values into the heap and then calls build_heap()
    // // to restore the max-heap property.
    // //
    // // Time complexity: O(n), where n is values.size()
    // Heap(const std::vector<GraphNode*> &values) {
    //     // Start with dummy at index 0.
    //     data.clear();
    //     data.push_back(0);

    //     // Copy all values so that the first value is at index 1.
    //     for (std::size_t i = 0; i < values.size(); ++i) {
    //         data.push_back(values[i]);
    //     }

    //     heap_size = static_cast<int>(values.size());

    //     // Turn this array into a valid max-heap.
    //     build_heap();
    // }
    // If you have a constructor from a vector, update indices there too:
    Heap(const std::vector<GraphNode*>& values) {
        data.clear();
        data.push_back(nullptr);
        for (GraphNode* v : values) {
            if (v == nullptr) continue;
            data.push_back(v);
        }
        heap_size = (int)data.size() - 1;

        // build-heap in O(V)
        for (int i = heap_size / 2; i >= 1; --i) {
            heapify_down(i);
        }
        // set correct indexes
        for (int i = 1; i <= heap_size; ++i) {
            if (data[i] != nullptr) data[i]->set_heap_index(i);
        }
    }
    GraphNode* data_at(int i) const {
        return data[i];   // assumes 1 <= i <= heap_size
    }
    // Return the number of elements currently stored in the heap.
    //
    // Time complexity: O(1)
    int size() const {
        return heap_size;
    }

    // Return true if the heap is empty.
    //
    // Time complexity: O(1)
    bool empty() const {
        bool is_empty = (heap_size == 0);
        return is_empty;
    }

    // Return the maximum element (the root of the heap) without removing it.
    // Throws runtime_error if the heap is empty.
    //
    // Time complexity: O(1)
    GraphNode* maximum() const {
        if (heap_size == 0) {
            throw std::runtime_error("heap underflow in maximum()");
        }

        GraphNode* max_value = data[1];
        return max_value;
    }

    // HEAP-EXTRACT-MAX:
    // Removes and returns the maximum element (the root) from the heap.
    // After removing the root, we move the last element to the root and
    // call heapify(1) to restore the max-heap property.
    //
    // Time complexity: O(log n)
    GraphNode* extract_max() {
        if (heap_size == 0) {
            throw std::runtime_error("heap underflow in extract_max()");
        }

        // The maximum element is at the root.
        GraphNode* max_value = data[1];

        // Move the last element to the root position.
        data[1] = data[heap_size];
         if (data[1] != nullptr) {
            data[1]->set_heap_index(1);
        }

        // Decrease heap size to remove the last element.
        heap_size = heap_size - 1;

        // If there are still elements left, fix the heap from the root.
        if (heap_size > 0) {
            heapify_down(1); /// uses swap_nodes → keeps indices correct
        }

        if (max_value != nullptr) {
            max_value->set_heap_index(-1); // no longer in heap
        }

        return max_value;
    }

    // INSERT:
    // Inserts a new key into the max-heap.
    // We first append the new key at the end (as a new leaf), and then
    // "bubble it up" while it is larger than its parent, swapping as needed.
    //
    // Time complexity: O(log n)
    void insert(GraphNode* key) {
        if(key==nullptr){return;}
        // Increase heap size to make room for the new key.
        heap_size = heap_size + 1;

        // Ensure the underlying vector is large enough.
        if (static_cast<int>(data.size()) <= heap_size) {
            data.push_back(key);
        } else {
            data[heap_size] = key;
        }

        // Bubble up: compare with parent and swap while the heap property
        // is violated.
        key->set_heap_index(heap_size);   // maintain index
        heapify_up(heap_size);            // uses swap_nodes
    }

};

// Simple max-priority-queue implemented using the Heap class.
// Operations map directly to the heap operations from the lectures.
class PriorityQueue {
private:
    Heap heap;  // underlying max-heap

public:
    // Default constructor:
    // Creates an empty priority queue with an empty heap.
    //
    // Time complexity: O(1)
    PriorityQueue() {
        // Heap default constructor is called automatically.
        // No additional work needed here.
    }

    void modifyKey(GraphNode* v){
        //after relax, changes values of the stored nodes, it is possible that r heap is compromised
        heap.key_changed(v);
    }

    // Return true if the priority queue is empty.
    //
    // Time complexity: O(1)
    bool empty() const {
        bool is_empty = heap.empty();
        return is_empty;
    }

    // Return the number of elements currently in the priority queue.
    //
    // Time complexity: O(1)
    int size() const {
        int current_size = heap.size();
        return current_size;
    }

    // Insert (push) a new key into the priority queue.
    // This simply calls heap.insert(key).
    //
    // Time complexity: O(log n)
    void push(GraphNode* key) {
        heap.insert(key);
    }

    // Return the maximum priority element (without removing it).
    // This maps to heap.maximum().
    //
    // Time complexity: O(1)
    GraphNode* top() const {
        GraphNode* max_value = heap.maximum();
        return max_value;
    }

    // Remove and return the maximum priority element.
    // This maps to heap.extract_max().
    //
    // Time complexity: O(log n)
    GraphNode* pop() {
        GraphNode* max_value = heap.extract_max();
        return max_value;
    }
};



#endif