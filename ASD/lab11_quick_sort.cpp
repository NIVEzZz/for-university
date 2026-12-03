#include <iostream>
#include <vector>

int partition(std::vector<int>& arr, int low, int high) {
    int pivot = arr[high]; // Опорный (последний)
    int wall = low;

    //current до pivot
    for (int current_element = low; current_element < high; current_element++) {
        // Влево
        if (arr[current_element] < pivot) {
            std::swap(arr[wall], arr[current_element]);
            wall++;
        }
    }

    //pivot <-> wall
    std::swap(arr[wall], arr[high]);

    // Индекс pivot
    return wall;
}

void quick_sort(std::vector<int>& arr, int low, int high) {
    if (low < high) {
        int pivot_index = partition(arr, low, high);

        // left from pivot
        quick_sort(arr, low, pivot_index - 1);
        // right from pivot
        quick_sort(arr, pivot_index + 1, high);
    }
}

int main() {
    std::vector<int> data = { 6, 5, 3, 1, 8, 7, 2, 4 };

    quick_sort(data, 0, data.size() - 1);

    for (int x : data) {
        std::cout << x << " ";
    }

    return 0;
}
