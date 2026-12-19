#include "../Sort.h"

#include <gtest/gtest.h>
#include <algorithm>
#include <functional>
#include <memory>
#include <random>
#include <string>
#include <vector>

TEST(SortTest, Empty) {
	int a[] = {7};
	::sort(a, a, std::less<int>());
	::sort<int>(nullptr, nullptr, std::less<int>());
	EXPECT_EQ(7, a[0]);
}

TEST(SortTest, Single) {
	int a[] = {7};
	::sort(a, a + 1, std::less<int>());
	EXPECT_EQ(7, a[0]);
}

TEST(SortTest, TwoElements) {
	int a[] = {2, 1};
	::sort(a, a + 2, std::less<int>());
	EXPECT_EQ(1, a[0]);
	EXPECT_EQ(2, a[1]);
}

TEST(SortTest, Subrange) {
	int a[] = {99, 3, 1, 2, -99};
	::sort(a + 1, a + 4, std::less<int>());
	EXPECT_EQ((std::vector<int>{99, 1, 2, 3, -99}), (std::vector<int>(a, a + 5)));
}

TEST(SortTest, Descending) {
	int a[] = {1, 5, 2, 4, 3};
	::sort(a, a + 5, [](int a, int b) { return a > b; });
	EXPECT_EQ((std::vector<int>{5, 4, 3, 2, 1}), (std::vector<int>(a, a + 5)));
}

bool lessInt(const int& a, const int& b) {
	return a < b;
}

TEST(SortTest, FunctionPointer) {
	int a[] = {3, -1, 0};
	::sort(a, a + 3, lessInt);
	EXPECT_EQ((std::vector<int>{-1, 0, 3}), (std::vector<int>(a, a + 3)));
}

TEST(SortTest, Random) {
	std::mt19937 random(42);
	constexpr int threshold = sort_detail::kInsertionThreshold;
	for (int n : {2, threshold - 1, threshold, threshold + 1, 100, 1000, 10000}) {
		std::vector<int> a(n);
		for (int& x : a) {
			x = static_cast<int>(random() % 1000) - 500;
		}
		auto expected = a;
		std::sort(expected.begin(), expected.end());
		::sort(a.data(), a.data() + a.size(), std::less<int>());
		EXPECT_EQ(expected, a);
	}
}

TEST(SortTest, SortedAndReverse) {
	std::vector<int> a(10000);
	for (int i = 0; i < 10000; i++) {
		a[i] = i;
	}
	auto expected = a;
	::sort(a.data(), a.data() + a.size(), std::less<int>());
	EXPECT_EQ(expected, a);
	std::reverse(a.begin(), a.end());
	::sort(a.data(), a.data() + a.size(), std::less<int>());
	EXPECT_EQ(expected, a);
}

TEST(SortTest, EqualAndDuplicates) {
	std::vector<int> a(1000, 7);
	auto expected = a;
	::sort(a.data(), a.data() + a.size(), std::less<int>());
	EXPECT_EQ(expected, a);
	for (int i = 0; i < 1000; i++) {
		a[i] = i % 3;
	}
	expected = a;
	std::sort(expected.begin(), expected.end());
	::sort(a.data(), a.data() + a.size(), std::less<int>());
	EXPECT_EQ(expected, a);
}

TEST(SortTest, Strings) {
	std::vector<std::string> a;
	for (int i = 100; i > 0; i--) {
		a.push_back(std::string(100, 'a') + std::to_string(i));
	}
	auto expected = a;
	std::sort(expected.begin(), expected.end());
	::sort(a.data(), a.data() + a.size(), std::less<std::string>());
	EXPECT_EQ(expected, a);
}

TEST(SortTest, MoveOnly) {
	std::vector<std::unique_ptr<int>> a;
	for (int i = 100; i > 0; i--) {
		a.push_back(std::make_unique<int>(i));
	}
	::sort(a.data(), a.data() + a.size(), [](const auto& a, const auto& b) { return *a < *b; });
	for (int i = 0; i < 100; i++) {
		ASSERT_TRUE(a[i]);
		EXPECT_EQ(i + 1, *a[i]);
	}
}

TEST(SortTest, ThresholdsAndOrganPipe) {
	std::less<int> comp;
	for (int threshold : {0, 2, 16, sort_detail::kInsertionThreshold, 128}) {
		for (int n : {2, 3, std::max(1, threshold - 1), std::max(1, threshold), threshold + 1, 257}) {
			std::vector<int> a(n);
			for (int i = 0; i < n; ++i) a[i] = std::min(i, n - 1 - i);
			auto expected = a;
			std::sort(expected.begin(), expected.end());
			sort_detail::quickSort(a.data(), a.data() + n, comp, threshold);
			EXPECT_EQ(a, expected);
		}
	}
}

TEST(SortTest, PartitionInvariant) {
	int a[] = {9, 2, 7, 4, 8, 1, 6};
	std::less<int> comp;
	int* pivot = sort_detail::partition(a, a + 7, comp);
	EXPECT_EQ(*pivot, 6);
	for (int* p = a; p < pivot; ++p) EXPECT_LE(*p, *pivot);
	for (int* p = pivot + 1; p < a + 7; ++p) EXPECT_GE(*p, *pivot);
	std::sort(a, a + 7);
	EXPECT_EQ(std::vector<int>(a, a + 7), (std::vector<int>{1, 2, 4, 6, 7, 8, 9}));
}

TEST(SortTest, DynamicThresholdBoundariesAndLargeArrays) {
	std::mt19937 random(123);
	std::less<int> comp;
	for (int threshold : {0, 2, 16, sort_detail::kInsertionThreshold, 128}) {
		for (int n : {std::max(1, threshold - 1), threshold, threshold + 1, 1000000}) {
			std::vector<int> values(n);
			for (auto& value : values) value = static_cast<int>(random() % 100003);
			auto expected = values;
			std::sort(expected.begin(), expected.end());
			auto first = values.data();
			sort_detail::quickSort(first, n ? first + n : first, comp, threshold);
			EXPECT_EQ(expected, values);
		}
	}
}

TEST(SortTest, MoveOnlyIdentityPreserved) {
	for (int threshold : {0, 2, sort_detail::kInsertionThreshold, 128}) {
		std::vector<std::unique_ptr<int>> values;
		std::vector<int*> identities;
		for (int i = 256; i >= 0; --i) {
			values.push_back(std::make_unique<int>(i));
			identities.push_back(values.back().get());
		}
		auto comp = [](const auto& a, const auto& b) { return *a < *b; };
		sort_detail::quickSort(values.data(), values.data() + values.size(), comp, threshold);
		for (int i = 0; i <= 256; ++i) {
			ASSERT_TRUE(values[i]);
			EXPECT_EQ(i, *values[i]);
			EXPECT_EQ(identities[256 - i], values[i].get());
		}
	}
}

TEST(SortTest, StringsAtThresholdBoundaries) {
	for (int threshold : {0, 2, sort_detail::kInsertionThreshold, 128}) {
		for (int n : {std::max(1, threshold - 1), std::max(1, threshold), threshold + 1, 10000}) {
			std::vector<std::string> values;
			for (int i = n; i > 0; --i) values.push_back(std::string(100, 'x') + std::to_string(i));
			auto expected = values;
			std::sort(expected.begin(), expected.end());
			std::less<std::string> comp;
			sort_detail::quickSort(values.data(), values.data() + values.size(), comp, threshold);
			EXPECT_EQ(expected, values);
		}
	}
}
