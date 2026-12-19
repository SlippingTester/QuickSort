#ifndef QUICK_SORT_SORT_H_
#define QUICK_SORT_SORT_H_

#include <utility>

namespace sort_detail {

inline constexpr int kInsertionThreshold = 32;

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
	if (first == last) return;
	for (T* i = first + 1; i < last; ++i) {
		T value(std::move(*i));
		T* j = i;
		while (j > first && comp(value, *(j - 1))) {
			*j = std::move(*(j - 1));
			--j;
		}
		*j = std::move(value);
	}
}


template<typename T, typename Compare>
T* partition(T* first, T* last, Compare& comp) {
	T* middle = first + (last - first) / 2;
	T* back = last - 1;
	if (comp(*middle, *first)) swapElements(*middle, *first);
	if (comp(*back, *middle)) swapElements(*back, *middle);
	if (comp(*middle, *first)) swapElements(*middle, *first);
	T* pivot = first + 1;
	swapElements(*middle, *pivot);
	T* left = pivot + 1;
	T* right = back - 1;
	while (left <= right) {
		while (comp(*left, *pivot)) ++left;
		while (comp(*pivot, *right)) --right;
		if (left <= right) {
			swapElements(*left, *right);
			++left;
			--right;
		}
	}
	swapElements(*pivot, *right);
	return right;
}

template<typename T, typename Compare>
void quickSort(T* first, T* last, Compare& comp, int threshold) {
	while (first != last && last - first > 1) {
		if (last - first <= threshold) {
			insertionSort(first, last, comp);
			return;
		}
		if (last - first == 2) {
			if (comp(first[1], first[0])) swapElements(first[0], first[1]);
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
void sort(T* first, T* last, Compare comp) {
	sort_detail::quickSort(first, last, comp, sort_detail::kInsertionThreshold);
}
#endif
