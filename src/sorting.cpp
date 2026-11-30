#include "project/sorting.h"

#include <algorithm>
#include <stdexcept>

// Sorts a copy so the caller's vector is never changed.
std::vector<int> SortingAlgorithms::mergeSort(const std::vector<int>& values) {
    std::vector<int> result = values;
    if (result.size() > 1) {
        mergeSortRecursive(result, 0, result.size() - 1);
    }
    return result;
}

// Sorts a copy so the caller's vector is never changed.
std::vector<int> SortingAlgorithms::quickSort(const std::vector<int>& values) {
    std::vector<int> result = values;
    if (result.size() > 1) {
        quickSortRecursive(result, 0, static_cast<int>(result.size()) - 1);
    }
    return result;
}

bool SortingAlgorithms::isSorted(const std::vector<int>& values) {
    for (std::size_t i = 1; i < values.size(); ++i) {
        if (values[i - 1] > values[i]) {
            return false;
        }
    }
    return true;
}

// Divide the range [left, right] in half, sort each half, then merge them.
void SortingAlgorithms::mergeSortRecursive(std::vector<int>& values, std::size_t left, std::size_t right) {
    if (left >= right) {
        return;
    }
    std::size_t mid = left + (right - left) / 2;
    mergeSortRecursive(values, left, mid);
    mergeSortRecursive(values, mid + 1, right);
    merge(values, left, mid, right);
}

// Merge the sorted ranges [left, mid] and [mid + 1, right].
void SortingAlgorithms::merge(std::vector<int>& values, std::size_t left, std::size_t mid, std::size_t right) {
    std::vector<int> merged;
    merged.reserve(right - left + 1);

    std::size_t i = left;
    std::size_t j = mid + 1;
    while (i <= mid && j <= right) {
        // Taking from the left half on ties keeps the sort stable.
        if (values[i] <= values[j]) {
            merged.push_back(values[i++]);
        } else {
            merged.push_back(values[j++]);
        }
    }
    while (i <= mid) {
        merged.push_back(values[i++]);
    }
    while (j <= right) {
        merged.push_back(values[j++]);
    }

    std::copy(merged.begin(), merged.end(), values.begin() + left);
}

// Place one pivot in its final position, then sort the values on each side.
void SortingAlgorithms::quickSortRecursive(std::vector<int>& values, int low, int high) {
    if (low >= high) {
        return;
    }
    int pivotIndex = partition(values, low, high);
    quickSortRecursive(values, low, pivotIndex - 1);
    quickSortRecursive(values, pivotIndex + 1, high);
}

// Lomuto partition using the middle element as the pivot, which avoids the
// worst case on already sorted input. Returns the pivot's final index.
int SortingAlgorithms::partition(std::vector<int>& values, int low, int high) {
    int mid = low + (high - low) / 2;
    std::swap(values[mid], values[high]);
    int pivot = values[high];

    int boundary = low;
    for (int i = low; i < high; ++i) {
        if (values[i] < pivot) {
            std::swap(values[i], values[boundary]);
            ++boundary;
        }
    }
    std::swap(values[boundary], values[high]);
    return boundary;
}
