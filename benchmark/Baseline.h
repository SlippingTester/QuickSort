#ifndef BASELINE_SORT_H_
#define BASELINE_SORT_H_

#include <cstddef>
#include <utility>

namespace baseline_detail {

inline constexpr int kInsertionThreshold = 48;

template<typename T>
void swapElements(T& a, T& b) {
	if (&a != &b) {
		T temp(std::move(a));
		a = std::move(b);
		b = std::move(temp);
	}
}

template<typename T, typename Compare>
void insertionSort(T* first, T* last, Compare& comp) {
	if (first == last) {
		return;
	}
	for (T* i = first + 1; i < last; i++) {
		T value(std::move(*i));
		T* j = i;
		while (j > first && comp(value, *(j - 1))) {
			*j = std::move(*(j - 1));
			j--;
		}
		*j = std::move(value);
	}
}

template<typename T, typename Compare>
T* partition(T* first, T* last, Compare& comp) {
	T* middle = first + (last - first) / 2;
	T* pivot = last - 1;
	if (comp(*middle, *first)) {
		swapElements(*middle, *first);
	}
	if (comp(*pivot, *first)) {
		swapElements(*pivot, *first);
	}
	if (comp(*pivot, *middle)) {
		swapElements(*pivot, *middle);
	}
	swapElements(*middle, *pivot);

	// Keep the pivot outside the scanned interval until the final swap.
	T* left = first;
	T* right = pivot;
	while (left < right) {
		while (left < right && comp(*left, *pivot)) {
			left++;
		}
		while (left < right && comp(*pivot, *(right - 1))) {
			right--;
		}
		if (left < right) {
			right--;
			swapElements(*left, *right);
			if (left < right) {
				left++;
			}
		}
	}
	swapElements(*left, *pivot);
	return left;
}

template<typename T, typename Compare>
void quickSort(T* first, T* last, Compare& comp, int threshold) {
	while (first != last && last - first > 1) {
		if (last - first <= threshold) {
			insertionSort(first, last, comp);
			return;
		}
		T* pivot = partition(first, last, comp);
		if (pivot - first < last - (pivot + 1)) {
			quickSort(first, pivot, comp, threshold);
			first = pivot + 1;
		} else {
			quickSort(pivot + 1, last, comp, threshold);
			last = pivot;
		}
	}
}

}

template<typename T, typename Compare>
void baselineSort(T* first, T* last, Compare comp) {
	baseline_detail::quickSort(first, last, comp, baseline_detail::kInsertionThreshold);
}

#endif
