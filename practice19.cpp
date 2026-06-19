#include <iostream>
#include <cstdlib>

struct IntArray {
    int* buffer;
    int max_capacity;
    int elements_count;
};

void init_array(IntArray& arr) {
    arr.buffer = nullptr;
    arr.max_capacity = 0;
    arr.elements_count = 0;
}

void free_array(IntArray& arr) {
    if (arr.buffer != nullptr) {
        std::free(arr.buffer);
        arr.buffer = nullptr;
    }
    arr.max_capacity = 0;
    arr.elements_count = 0;
}

void check_and_grow(IntArray& arr) {
    if (arr.elements_count >= arr.max_capacity) {
        int next_cap = (arr.max_capacity == 0) ? 4 : arr.max_capacity + 4; 
        
        int* temp = (int*)std::realloc(arr.buffer, next_cap * sizeof(int));
        if (temp == nullptr) {
            std::cout << "Fatal: Memory allocation failed!" << std::endl;
            std::exit(1);
        }
        
        arr.buffer = temp;
        arr.max_capacity = next_cap;
    }
}

void add_last(IntArray& arr, int val) {
    check_and_grow(arr);
    arr.buffer[arr.elements_count] = val;
    arr.elements_count++;
}

void add_at(IntArray& arr, int idx, int val) {
    if (idx < 0 || idx > arr.elements_count) {
        std::cout << "Warning: Invalid index for insertion (" << idx << ")" << std::endl;
        return;
    }

    check_and_grow(arr);

    for (int i = arr.elements_count; i > idx; i--) {
        arr.buffer[i] = arr.buffer[i - 1];
    }

    arr.buffer[idx] = val;
    arr.elements_count++;
}

void remove_at(IntArray& arr, int idx) {
    if (idx < 0 || idx >= arr.elements_count) {
        std::cout << "Warning: Invalid index for removal (" << idx << ")" << std::endl;
        return;
    }

    for (int i = idx; i < arr.elements_count - 1; i++) {
        arr.buffer[i] = arr.buffer[i + 1];
    }

    arr.elements_count--;
}

int get_element(const IntArray& arr, int idx) {
    if (idx < 0 || idx >= arr.elements_count) {
        std::cout << "Error: Index " << idx << " does not exist!" << std::endl;
        return -99999; 
    }
    return arr.buffer[idx];
}

int get_size(const IntArray& arr) {
    return arr.elements_count;
}

int get_capacity(const IntArray& arr) {
    return arr.max_capacity;
}

void display(const IntArray& arr) {
    std::cout << "List contents: ";
    for (int i = 0; i < arr.elements_count; i++) {
        std::cout << arr.buffer[i] << " ";
    }
    std::cout << std::endl;
}

int main() {
    IntArray my_list;
    init_array(my_list);

    std::cout << "--- Adding elements ---" << std::endl;
    add_last(my_list, 100);
    add_last(my_list, 200);
    add_last(my_list, 300);
    display(my_list);
    std::cout << "Size: " << get_size(my_list) << ", Buffer capacity: " << get_capacity(my_list) << "\n\n";

    std::cout << "--- Inserting at index ---" << std::endl;
    add_at(my_list, 1, 150);
    display(my_list);
    add_at(my_list, 0, 50);
    display(my_list);
    std::cout << "Size: " << get_size(my_list) << ", Buffer capacity: " << get_capacity(my_list) << "\n\n";

    std::cout << "--- Fetching data ---" << std::endl;
    std::cout << "Data at index 3: " << get_element(my_list, 3) << "\n\n";

    std::cout << "--- Deleting element ---" << std::endl;
    remove_at(my_list, 2);
    display(my_list);
    std::cout << "Size: " << get_size(my_list) << ", Buffer capacity: " << get_capacity(my_list) << "\n\n";

    std::cout << "--- Error checking ---" << std::endl;
    get_element(my_list, 50);
    remove_at(my_list, -1);
    add_at(my_list, 10, 777);

    free_array(my_list);
    return 0;
}
