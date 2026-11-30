#include "project/sorting.h"

#include <algorithm>
#include <stdexcept>

std::vector<int> SortingAlgorithms::mergeSort(const std::vector<int>& values) {
    std::vector<int> sortedValues = values;
    if (sortedValues.size() > 1) {
        mergeSortRecursive(sortedValues, 0, sortedValues.size() - 1);
    }
    return sortedValues;
}

std::vector<int> SortingAlgorithms::quickSort(const std::vector<int>& values) {
    std::vector<int> sortedValues = values;
    if (sortedValues.size() > 1) {
        quickSortRecursive(sortedValues, 0, static_cast<int>(sortedValues.size()) - 1);
    }
    return sortedValues;

}

bool SortingAlgorithms::isSorted(const std::vector<int>& values) {
    for (std::size_t i = 1; i < values.size(); ++i) {
        if (values[i - 1] > values[i]) {
            return false;
        }
    }
    return true;
}

void SortingAlgorithms::mergeSortRecursive(std::vector<int>& values, std::size_t left, std::size_t right) {
    if (left >= right) {
        return; 
    }

    const std::size_t mid = left + (right - left) / 2;
    mergeSortRecursive(values, left, mid);
    mergeSortRecursive(values, mid + 1, right);
    merge(values, left, mid, right);
}

void SortingAlgorithms::merge(std::vector<int>& values, std::size_t left, std::size_t mid, std::size_t right) {
    std::vector<int> merged;
    merged.reserve(right - left + 1);
    std::size_t i = left, j = mid + 1;
    while (i <= mid && j <= right) 
    {
        if (values[i] <= values[j]) 
        {
            merged.push_back(values[i++]);
        } 
        else 
        {
            merged.push_back(values[j++]);
        }

    }
    while (i <= mid) 
    {
        merged.push_back(values[i++]);
    }
    while (j <= right)
    {
        merged.push_back(values[j++]);
    }
    
    for (std::size_t k = 0; k < merged.size(); ++k) 
    {
        values[left + k] = merged[k];
    }

}

void SortingAlgorithms::quickSortRecursive(std::vector<int>& values, int low, int high) {
    if (low >= high) {
        return;
    }
    const int pivotIndex = partition(values, low, high);
    quickSortRecursive(values, low, pivotIndex - 1);
    quickSortRecursive(values, pivotIndex + 1, high);
}

int SortingAlgorithms::partition(std::vector<int>& values, int low, int high) {
    const int mid = low + (high - low) / 2;
    std::swap(values[mid], values[high]);
    const int pivot = values[high];

    int bound = low;
    for (int i = low; i < high; ++i) {
        if (values[i] < pivot) {
            std::swap(values[i], values[bound]);
            ++bound;
        }
    }
    std::swap(values[bound], values[high]);
    return bound;
}
