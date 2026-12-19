#include "../Sort.h"
#include <algorithm>
#include <cstdlib>
#include <functional>
#include <memory>
#include <random>
#include <vector>

int main() {
	std::less<int> comp;
	for (int n = 0; n <= 10; ++n) {
		int total = 1;
		for (int i = 0; i < n; ++i) total *= 3;
		for (int k = 0; k < total; ++k) {
			std::vector<int> source(n);
			int v = k;
			for (auto& x : source) { x = v % 3; v /= 3; }
			auto expected = source;
			std::sort(expected.begin(), expected.end());
			for (int threshold : {0, 2, 16, sort_detail::kInsertionThreshold}) {
				auto a = source;
				auto first = a.data();
				sort_detail::quickSort(first, n ? first + n : first, comp, threshold);
				if (a != expected) std::abort();
			}
		}
	}
	std::mt19937 random(42);
	for (int n = 1; n < 2000; ++n) {
		std::vector<int> a(n);
		for (auto& x : a) x = random() % 100;
		auto expected = a;
		std::sort(expected.begin(), expected.end());
		::sort(a.data(), a.data() + n, comp);
		if (a != expected) std::abort();
	}
	std::vector<std::unique_ptr<int>> a;
	for (int i = 100; i > 0; --i) a.push_back(std::make_unique<int>(i));
	::sort(a.data(), a.data() + a.size(), [](const auto& x, const auto& y) { return *x < *y; });
	for (int i = 0; i < 100; ++i) if (!a[i] || *a[i] != i + 1) std::abort();
}
