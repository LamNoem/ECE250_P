#include <vector>
#include <stdexcept>
#include <iostream>
#include <string>
#include <utility>  // for std::swap
using namespace std;

// Max-Heap of integers, using 1-based indexing as in the lecture pseudocode.
// data[0] is unused; the root of the heap is at index 1.
class Heap {
private:
    std::vector<int> data;  // data[1..heap_size] are valid heap elements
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
        if (l <= heap_size && data[l] > data[largest]) {
            largest = l;
        }

        // Compare current largest with right child
        if (r <= heap_size && data[r] > data[largest]) {
            largest = r;
        }

        // If one of the children is larger, swap and recurse
        if (largest != i) {
            std::swap(data[i], data[largest]);
            heapify(largest);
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
            heapify(i);
        }
    }

public:

    // Default constructor:
    // Creates an empty heap. We place a dummy value at data[0] so that
    // the first real element is at index 1, which matches the pseudocode.
    //
    // Time complexity: O(1)
    Heap() {
        // Reserve one dummy slot in the vector at index 0.
        data.clear();
        data.push_back(0);   // unused dummy element
        heap_size = 0;
    }

    // Constructor from a vector of values:
    // Copies the given values into the heap and then calls build_heap()
    // to restore the max-heap property.
    //
    // Time complexity: O(n), where n is values.size()
    Heap(const std::vector<int> &values) {
        // Start with dummy at index 0.
        data.clear();
        data.push_back(0);

        // Copy all values so that the first value is at index 1.
        for (std::size_t i = 0; i < values.size(); ++i) {
            data.push_back(values[i]);
        }

        heap_size = static_cast<int>(values.size());

        // Turn this array into a valid max-heap.
        build_heap();
    }
    int data_at(int i) const {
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
    int maximum() const {
        if (heap_size == 0) {
            throw std::runtime_error("heap underflow in maximum()");
        }

        int max_value = data[1];
        return max_value;
    }

    // HEAP-EXTRACT-MAX:
    // Removes and returns the maximum element (the root) from the heap.
    // After removing the root, we move the last element to the root and
    // call heapify(1) to restore the max-heap property.
    //
    // Time complexity: O(log n)
    int extract_max() {
        if (heap_size == 0) {
            throw std::runtime_error("heap underflow in extract_max()");
        }

        // The maximum element is at the root.
        int max_value = data[1];

        // Move the last element to the root position.
        data[1] = data[heap_size];

        // Decrease heap size to remove the last element.
        heap_size = heap_size - 1;

        // If there are still elements left, fix the heap from the root.
        if (heap_size > 0) {
            heapify(1);
        }

        return max_value;
    }

    // INSERT:
    // Inserts a new key into the max-heap.
    // We first append the new key at the end (as a new leaf), and then
    // "bubble it up" while it is larger than its parent, swapping as needed.
    //
    // Time complexity: O(log n)
    void insert(int key) {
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
        int i = heap_size;
        while (i > 1) {
            int p = parent(i);
            if (data[p] < data[i]) {
                std::swap(data[i], data[p]);
                i = p;
            } else {
                // Parent is larger or equal, so heap property is satisfied.
                break;
            }
        }
    }

    // Optional: perform a heap sort using the current heap.
    // This method copies the heap into a temporary heap and repeatedly
    // extracts the maximum element into the output vector.
    //
    // Time complexity: O(n log n)
    void heap_sort(std::vector<int> &out) const {
        // Create a copy of the current heap.
        Heap temp = *this;

        out.clear();
        out.reserve(temp.heap_size);

        while (!temp.empty()) {
            int max_value = temp.extract_max();
            out.push_back(max_value);  // descending order
        }
        // If you want ascending order, you could reverse(out.begin(), out.end()).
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
    void push(int key) {
        heap.insert(key);
    }

    // Return the maximum priority element (without removing it).
    // This maps to heap.maximum().
    //
    // Time complexity: O(1)
    int top() const {
        int max_value = heap.maximum();
        return max_value;
    }

    // Remove and return the maximum priority element.
    // This maps to heap.extract_max().
    //
    // Time complexity: O(log n)
    int pop() {
        int max_value = heap.extract_max();
        return max_value;
    }
};


int main() {
    Heap heap;                // underlying max-heap
    PriorityQueue pq;         // priority queue built on top of a heap

    string cmd;
    int val;

    while (cin >> cmd) {

        // ==========================
        //        HEAP COMMANDS
        // ==========================
        if (cmd == "INSERT") {
            cin >> val;
            heap.insert(val);
            cout << "success" << endl;
        }

        else if (cmd == "EXTRACT") {
            if (heap.empty()) {
                cout << "failure" << endl;
            } else {
                int max_val = heap.extract_max();
                cout << max_val << endl;
            }
        }

        else if (cmd == "MAX") {
            if (heap.empty()) {
                cout << "failure" << endl;
            } else {
                cout << heap.maximum() << endl;
            }
        }

        else if (cmd == "SIZE") {
            cout << heap.size() << endl;
        }

        else if (cmd == "EMPTY") {
            if (heap.empty()) {
                cout << "true" << endl;
            } else {
                cout << "false" << endl;
            }
        }

        else if (cmd == "PRINT") {
            if (heap.empty()) {
                cout << "heap is empty" << endl;
            } else {
                // Let the heap itself print to keep encapsulation,
                // OR use a data_at(i) accessor if you already added it.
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
            if (heap.empty()) {
                cout << "heap is empty" << endl;
            } else {
                vector<int> sorted;
                heap.heap_sort(sorted);  // this gives descending order

                cout << "sorted: ";
                // print in ascending order by reversing
                for (int i = static_cast<int>(sorted.size()) - 1; i >= 0; --i) {
                    cout << sorted[i];
                    if (i > 0) {
                        cout << " ";
                    }
                }
                cout << endl;
            }
        }

        // ==========================
        //   PRIORITY QUEUE COMMANDS
        // ==========================
        else if (cmd == "PQ_INSERT") {
            cin >> val;
            pq.push(val);
            cout << "success" << endl;
        }

        else if (cmd == "PQ_POP") {
            if (pq.empty()) {
                cout << "failure" << endl;
            } else {
                int max_val = pq.pop();
                cout << max_val << endl;
            }
        }

        else if (cmd == "PQ_TOP") {
            if (pq.empty()) {
                cout << "failure" << endl;
            } else {
                cout << pq.top() << endl;
            }
        }

        else if (cmd == "PQ_SIZE") {
            cout << pq.size() << endl;
        }

        else if (cmd == "PQ_EMPTY") {
            if (pq.empty()) {
                cout << "true" << endl;
            } else {
                cout << "false" << endl;
            }
        }

        // ==========================
        //   UNKNOWN COMMAND → EXIT
        // ==========================
        else {
            break;
        }
    }

    return 0;
}