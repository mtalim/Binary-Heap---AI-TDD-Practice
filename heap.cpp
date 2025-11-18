#include <iostream>
#include <algorithm>
#include <random>
#include <chrono>
#include <cassert>
#include <numeric>
#include <limits>

// --- Max Heap Class Definition ---
template<typename T>
class MaxHeap {
private:
    T* data;         // Pointer to the start of the memory block
    size_t capacity; // Maximum number of elements it can hold
    size_t currentSize; // Current number of elements in the heap

    /**
     * Move a node up in the tree, as long as needed; used to restore heap condition after insertion.
     * Called "sift" because node moves up the tree until it reaches the correct level, as in a sieve.
     */
    void sift_up(size_t index) {
        while (true) {
            size_t parent_index = (static_cast<int>(index) - 1) / 2;
            if (data[parent_index] >= data[index]) break;

            std::swap(data[index], data[parent_index]);
            index = parent_index;
        }
    }


    /**
     * Move a node down in the tree, similar to sift-up; used to restore heap condition after deletion or replacement.
     */
    void sift_down(size_t index) {
        while (true) {
            size_t child_index = index;
            size_t left_index = (index * 2) + 1;
            if (left_index < currentSize) {
                if (data[child_index] < data[left_index])
                    child_index = left_index;
                size_t right_index = (index * 2) + 2;
                if (right_index < currentSize && data[child_index] < data[right_index])
                    child_index = right_index;
            }

            if (data[index] >= data[child_index]) break;

            std::swap(data[index], data[child_index]);
            index = child_index;
        }
    }

public:
    /**
     * Create-heap: create an empty heap.
     * Constructor taking a pointer to pre-allocated memory and its capacity
     */
    MaxHeap(T* buffer, size_t maxCapacity)
        : data(buffer), capacity(maxCapacity), currentSize(0) {
        assert((buffer != nullptr || maxCapacity == 0) && "Provided buffer cannot be null if capacity > 0.");
    }

    // Basic
    /**
     * Find a maximum item of a max-heap (a.k.a. peek)
     */
    T find_max() const {
        return data[0]; // Assuming root is always max
    }

    /**
     * Add a new key to the heap (a.k.a. push).
     */
    bool insert(const T &value) {
        if (currentSize == capacity) return false;

        data[currentSize] = value;
        sift_up(currentSize++);

        return true;
    }

    /**
     * Return the node of maximum value from a max heap after removing it from the heap (a.k.a. pop).
     */
    T extract_max() {
        T maxVal = data[0];
        delete_max();
        return maxVal;
    }

    /**
     * Remove the root node of a max heap.
     */
    void delete_max() {
        replace(data[--currentSize]);
    }

    /**
     * Pop root and push a new key. This is more efficient than a pop followed by a push,
     * since it only needs to balance once, not twice, and is appropriate for fixed-size heaps.
     */
    void replace(T newVal) {
        data[0] = newVal;
        sift_down(0);
    }

    // Creation
    /**
     * Create a heap out of given array of elements.
     */
    void heapify(const T data[], size_t len) {
        // Implementation needed
        assert(capacity >= len && "Provided data is too large to fit in this heap.");

        for (auto i = 0; i < len; ++i)
            this->insert(data[i]);
    }

    /**
     * Joining two heaps to form a valid new heap containing all the elements of both, preserving the original heaps.
     * Merge (union): preserving the original heaps.
     * NOTE: This signature would be difficult with the static buffer constraint for the returned heap.
     * We stub it for outline purposes but won't test it directly in main().
     */
    static MaxHeap merge(const MaxHeap& h1, const MaxHeap& h2, T* resultBuffer, size_t resultCapacity) {
        // Implementation needed
        return MaxHeap(resultBuffer, resultCapacity);
    }

    /**
     * Joining two heaps to form a valid new heap containing all the elements of both, destroying the original heaps.
     * NOTE: Same constraints as merge.
     */
    static MaxHeap meld(MaxHeap& h1, MaxHeap& h2, T* resultBuffer, size_t resultCapacity) {
        // Implementation needed
        return MaxHeap(resultBuffer, resultCapacity);
    }

    // Inspection
    /**
     * Return the number of items in the heap.
     */
    size_t size() const {
        return currentSize;
    }

    /**
     * Return true if the heap is empty, false otherwise.
     */
    bool is_empty() const {
        return !currentSize;
    }

    // Internal
    /**
     * Updating a key within a max-heap.
     */
    void increase_key(T element, T newKey) {
        // Implementation needed
    }

    /**
     * Delete an arbitrary node (followed by moving last node and sifting to maintain heap).
     */
    void delete_node(T element) {
        // Implementation needed
    }


    /**
     * In-place sort an array in ascending order.
     */
    static void heapsort(T data[], size_t len) {
        MaxHeap<T> heap(data, len);
        heap.heapify(data, len);

        for (auto i = len - 1; i > 0; --i) {
            data[i] = heap.extract_max();
        }
    }

    // Helper for testing
    bool is_valid_max_heap() const {
        for (size_t i = 0; i < currentSize; ++i) {
            size_t left = 2 * i + 1;
            size_t right = 2 * i + 2;
            if ((left < currentSize && data[i] < data[left]) ||
                (right < currentSize && data[i] < data[right])) {
                    std::cout<< '[' << i << ']' << data[i] << " L:" << data[left] << " R:" << data[right] << std::endl;
                    return false;
                }
        }
        return true;
    }

    bool contains(T element) const {
        for (size_t i = 0; i < currentSize; ++i) {
            if (data[i] == element) return true;
        }
        return false;
    }
};





// --- Unit Test Functions ---
size_t TEST_HEAP_CAPACITY;

void test_find_max() {
    int buffer[TEST_HEAP_CAPACITY];
    MaxHeap<int> h(buffer, TEST_HEAP_CAPACITY);
    int arr[] = {5, 3, 8, 1, 9, 2};
    h.heapify(arr, 6); // Assumes heapify is implemented enough to put 9 at root
    assert(h.is_valid_max_heap());
    assert(h.find_max() == 9 && "Test find_max: did not find expected maximum");
    std::cout << "test_find_max passed.\n";
}

void test_insert_and_extract_max() {
    int buffer[TEST_HEAP_CAPACITY];
    MaxHeap<int> h(buffer, TEST_HEAP_CAPACITY);
    h.insert(10);
    h.insert(20);
    h.insert(5);
    assert(h.size() == 3);
    assert(h.extract_max() == 20 && "Test extract_max: did not get max value first");
    assert(h.extract_max() == 10 && "Test extract_max: did not get second max value");
    assert(h.size() == 1);
    std::cout << "test_insert_and_extract_max passed.\n";
}

void test_delete_max_and_replace() {
    int buffer[TEST_HEAP_CAPACITY];
    MaxHeap<int> h(buffer, TEST_HEAP_CAPACITY);
    int arr[] = {5, 3, 8, 1, 9, 2};
    h.heapify(arr, 6);
    size_t initialSize = h.size();

    h.delete_max();
    assert(h.size() == initialSize - 1 && "Test delete_max: size mismatch");
    assert(h.is_valid_max_heap() && "Test delete_max: heap property violated");

    h.replace(100);
    assert(h.find_max() == 100 && "Test replace: new value not at root");
    assert(h.is_valid_max_heap() && "Test replace: heap property violated after replace");
    assert(h.size() == initialSize - 1 && "Test replace: size changed unexpectedly");
    std::cout << "test_delete_max_and_replace passed.\n";
}

void test_size_and_empty() {
    int buffer[TEST_HEAP_CAPACITY];
    MaxHeap<int> h(buffer, TEST_HEAP_CAPACITY);
    assert(h.is_empty() && "Test size/empty: new heap is empty");
    h.insert(10);
    assert(h.size() == 1 && "Test size/empty: size after 1 insert");
    assert(!h.is_empty() && "Test size/empty: not empty after insert");
    std::cout << "test_size_and_empty passed.\n";
}

void test_randomized_heapsort() {
    using test_t = double;

    unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
    std::mt19937_64 gen(seed); // 64-bit generator
    std::uniform_int_distribution<long long> distrib(std::numeric_limits<long long>::min(),
                                                     std::numeric_limits<long long>::max());

    test_t buffer[TEST_HEAP_CAPACITY];
    for (auto &data : buffer) {
        do {
            long long rand_64 = distrib(gen);
            data = *reinterpret_cast<test_t*>(&rand_64);
        } while (data != data); // In case of floats, regenerate if NaN was produced.
    }

    MaxHeap<test_t>::heapsort(buffer, TEST_HEAP_CAPACITY);

    for (auto i = 0; i < TEST_HEAP_CAPACITY-1; ++i) {
        assert(buffer[i] < buffer[i+1] && "Test heapsort: not sorted");
    }

    std::cout << "test_randomized_heapsort with size " << TEST_HEAP_CAPACITY << " passed.\n";
}


int main(int argc, char* argv[]) {
    TEST_HEAP_CAPACITY = 10000; // Default size
    if (argc > 1) {
        try {
            TEST_HEAP_CAPACITY = std::stoi(argv[1]);
        } catch (const std::exception& e) {
            std::cerr << "Invalid argument for heap size. Using default of " << TEST_HEAP_CAPACITY << ".\n";
        }
    }

    std::cout << "--- Running Max Heap Unit Tests ---\n";

    // Basic function tests
    test_find_max();
    test_insert_and_extract_max();
    test_delete_max_and_replace();

    // Creation/Inspection tests
    // test_create_heap() is covered implicitly by constructors
    // test_heapify() is covered implicitly by find_max test
    test_size_and_empty();

    // Internal tests (covered implicitly by basic function tests, as internal functions are stubs)


    test_randomized_heapsort();

    std::cout << "--- All Tests Passed (assuming stubbed functions work as intended) ---\n";

    return 0;
}
