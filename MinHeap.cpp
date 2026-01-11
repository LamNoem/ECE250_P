#include <vector>
#include <stdexcept>
#include <iostream>
#include <string>
#include <utility>  // for std::swap

using namespace std;

// This class implements a min-heap of integers using 1-based indexing.
// data[0] is unused so that the root is at index 1.
class Heap {
private:
    std::vector<int> data;  // data[1..heap_size] are valid heap elements
    int heap_size;          // current number of elements in the heap

    // Returns the index of the parent of node i.
    // Time complexity: O(1)
    int parent(int i) const {
        return i / 2;
    }

    // Returns the index of the left child of node i.
    // Time complexity: O(1)
    int left(int i) const {
        return 2 * i;
    }

    // Returns the index of the right child of node i.
    // Time complexity: O(1)
    int right(int i) const {
        return 2 * i + 1;
    }

    // Restores the min-heap property for the subtree rooted at index i.
    // Assumes that the subtrees rooted at left(i) and right(i) are already min-heaps.
    // Time complexity: O(log n) in the worst case (height of the heap).
    void heapify(int i) {
        int l = left(i);
        int r = right(i);
        int smallest = i;

        // Compare the node with its left child.
        if (l <= heap_size && data[l] < data[smallest]) {
            smallest = l;
        }

        // Compare current smallest with the right child.
        if (r <= heap_size && data[r] < data[smallest]) {
            smallest = r;
        }

        // If one of the children is smaller, swap and recurse down.
        if (smallest != i) {
            std::swap(data[i], data[smallest]);
            heapify(smallest);
        }
    }

    // Converts the current array into a valid min-heap by calling heapify
    // on all internal nodes from floor(n/2) down to 1.
    // Time complexity: O(n)
    void build_heap() {
        for (int i = heap_size / 2; i >= 1; --i) {
            heapify(i);
        }
    }

public:
    // Default constructor.
    // Initializes an empty heap with a dummy element at index 0.
    // Time complexity: O(1)
    Heap() {
        data.clear();
        data.push_back(0);  // dummy value at index 0
        heap_size = 0;
    }

    // Constructor that builds a heap from an existing vector of values.
    // Copies the values and then calls build_heap to enforce the min-heap property.
    // Time complexity: O(n), where n is values.size()
    Heap(const std::vector<int> &values) {
        data.clear();
        data.push_back(0);  // dummy value at index 0

        // Copy values so that the first element is at index 1.
        for (size_t i = 0; i < values.size(); ++i) {
            data.push_back(values[i]);
        }

        heap_size = static_cast<int>(values.size());

        // Turn this array representation into a valid min-heap.
        build_heap();
    }

    // Returns the element stored at heap index i.
    // This is mainly used for printing/debugging.
    // Time complexity: O(1)
    int data_at(int i) const {
        return data[i];
    }

    // Returns the number of elements currently stored in the heap.
    // Time complexity: O(1)
    int size() const {
        return heap_size;
    }

    // Returns true if the heap is empty, false otherwise.
    // Time complexity: O(1)
    bool empty() const {
        return (heap_size == 0);
    }

    // Returns the minimum element (the root of the min-heap) without removing it.
    // Throws a runtime_error if the heap is empty.
    // Time complexity: O(1)
    int minimum() const {
        if (heap_size == 0) {
            throw std::runtime_error("heap underflow in minimum()");
        }
        return data[1];
    }

    // Removes and returns the minimum element from the heap.
    // Replaces the root with the last element and calls heapify(1) to restore the min-heap.
    // Throws a runtime_error if the heap is empty.
    // Time complexity: O(log n)
    int extract_min() {
        if (heap_size == 0) {
            throw std::runtime_error("heap underflow in extract_min()");
        }

        int min_value = data[1];

        // Move the last element to the root.
        data[1] = data[heap_size];

        // Decrease the heap size to remove the last element.
        heap_size--;

        // If the heap is not empty, restore the min-heap property.
        if (heap_size > 0) {
            heapify(1);
        }

        return min_value;
    }

    // Inserts a new key into the min-heap.
    // Places the key at the end and then "bubbles it up" while it is smaller than its parent.
    // Time complexity: O(log n)
    void insert(int key) {
        // Increase the heap size to make room for the new key.
        heap_size++;

        // Ensure the underlying vector is large enough.
        if (static_cast<int>(data.size()) <= heap_size) {
            data.push_back(key);
        } else {
            data[heap_size] = key;
        }

        // Bubble up: swap with parent while the heap property is violated.
        int i = heap_size;
        while (i > 1 && data[parent(i)] > data[i]) {
            std::swap(data[i], data[parent(i)]);
            i = parent(i);
        }
    }

    // Performs a heap sort using the current min-heap.
    // Copies the heap into a temporary heap and repeatedly extracts the minimum
    // into the output vector. The resulting vector is in ascending order.
    // Time complexity: O(n log n)
    void heap_sort(std::vector<int> &out) const {
        // Work on a copy of the heap so the original is not modified.
        Heap temp = *this;

        out.clear();
        out.reserve(temp.heap_size);

        // Repeatedly extract the minimum element and append it to out.
        while (!temp.empty()) {
            int min_value = temp.extract_min();
            out.push_back(min_value);  // out becomes sorted in ascending order
        }
    }
};

// This class implements a simple priority queue using the min-heap above.
// The smallest element has the highest priority.
class PriorityQueue {
private:
    Heap heap;  // underlying min-heap that stores the elements

public:
    // Default constructor.
    // Initializes an empty priority queue.
    // Time complexity: O(1)
    PriorityQueue() {
        // Heap default constructor initializes the heap.
    }

    // Returns true if the priority queue is empty.
    // Time complexity: O(1)
    bool empty() const {
        return heap.empty();
    }

    // Returns the number of elements currently in the priority queue.
    // Time complexity: O(1)
    int size() const {
        return heap.size();
    }

    // Inserts a new key into the priority queue.
    // Internally calls heap.insert(key).
    // Time complexity: O(log n)
    void push(int key) {
        heap.insert(key);
    }

    // Returns the smallest element (highest priority) without removing it.
    // Internally calls heap.minimum().
    // Time complexity: O(1)
    int top() const {
        return heap.minimum();
    }

    // Removes and returns the smallest element from the priority queue.
    // Internally calls heap.extract_min().
    // Time complexity: O(log n)
    int pop() {
        return heap.extract_min();
    }
};

// The main function reads commands from standard input and applies them
// to both the Heap and PriorityQueue objects. It prints results to standard output.
// Time complexity: depends on the sequence of commands (each operation as above).
int main() {
    Heap heap;                // min-heap instance
    PriorityQueue pq;         // priority queue built on top of the min-heap

    string cmd;
    int val;

    // Continuously read commands until an unknown command is encountered.
    while (cin >> cmd) {

        // Heap commands operate directly on the heap object.
        if (cmd == "INSERT") {
            // Insert a value into the heap.
            cin >> val;
            heap.insert(val);
            cout << "success" << endl;
        }

        else if (cmd == "EXTRACT") {
            // Extract the minimum value from the heap, if not empty.
            if (heap.empty()) {
                cout << "failure" << endl;
            } else {
                int min_val = heap.extract_min();
                cout << min_val << endl;
            }
        }

        else if (cmd == "MIN") {
            // Print the current minimum in the heap, if not empty.
            if (heap.empty()) {
                cout << "failure" << endl;
            } else {
                cout << heap.minimum() << endl;
            }
        }

        else if (cmd == "SIZE") {
            // Print the number of elements stored in the heap.
            cout << heap.size() << endl;
        }

        else if (cmd == "EMPTY") {
            // Print whether the heap is empty.
            if (heap.empty()) {
                cout << "true" << endl;
            } else {
                cout << "false" << endl;
            }
        }

        else if (cmd == "PRINT") {
            // Print the heap array in index order (level-order view).
            if (heap.empty()) {
                cout << "heap is empty" << endl;
            } else {
                for (int i = 1; i <= heap.size(); ++i) {
                    cout << heap.data_at(i);
                    if (i < heap.size()) {
                        cout << " ";
                    }
                }
                cout << endl;
            }
        }

        else if (cmd == "HEAPSORT") {
            // Perform heap sort and print the elements in ascending order.
            if (heap.empty()) {
                cout << "heap is empty" << endl;
            } else {
                vector<int> sorted;
                heap.heap_sort(sorted);

                cout << "sorted: ";
                for (int i = 0; i < static_cast<int>(sorted.size()); ++i) {
                    cout << sorted[i];
                    if (i < static_cast<int>(sorted.size()) - 1) {
                        cout << " ";
                    }
                }
                cout << endl;
            }
        }

        // Priority queue commands operate on the pq object.
        else if (cmd == "PQ_INSERT") {
            // Insert a value into the priority queue.
            cin >> val;
            pq.push(val);
            cout << "success" << endl;
        }

        else if (cmd == "PQ_POP") {
            // Pop and print the smallest element from the priority queue, if not empty.
            if (pq.empty()) {
                cout << "failure" << endl;
            } else {
                int min_val = pq.pop();
                cout << min_val << endl;
            }
        }

        else if (cmd == "PQ_TOP") {
            // Print the smallest element in the priority queue, if not empty.
            if (pq.empty()) {
                cout << "failure" << endl;
            } else {
                cout << pq.top() << endl;
            }
        }

        else if (cmd == "PQ_SIZE") {
            // Print the number of elements stored in the priority queue.
            cout << pq.size() << endl;
        }

        else if (cmd == "PQ_EMPTY") {
            // Print whether the priority queue is empty.
            if (pq.empty()) {
                cout << "true" << endl;
            } else {
                cout << "false" << endl;
            }
        }

        else {
            // Any unknown command terminates the loop and ends the program.
            break;
        }
    }

    return 0;
}
