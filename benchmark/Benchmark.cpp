#include "../Sort.h"
#include "Baseline.h"
#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <functional>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <random>
#include <string>
#include <vector>

using Clock = std::chrono::steady_clock;
struct Record {
	int key;
	std::string payload;
	bool operator==(const Record& other) const { return key == other.key && payload == other.payload; }
	bool operator<(const Record& other) const { return key < other.key || (key == other.key && payload < other.payload); }
};
template<typename T> T makeValue(int key);
template<> int makeValue(int key) { return key; }
template<> std::string makeValue(int key) { return std::to_string(10000000 + key) + std::string(40, 'x'); }
template<> Record makeValue(int key) { return {key, std::string(40, 'x')}; }

template<typename T>
std::vector<T> makeInputs(int n, int count, const std::string& pattern, std::mt19937& random) {
	std::vector<T> data;
	data.reserve(n * count);
	for (int i = 0; i < count; ++i) {
		for (int j = 0; j < n; ++j) {
			int key = pattern == "reverse" ? n - j : pattern == "sorted" ? j : pattern == "duplicates" ? random() % 8 : random() % 1000000;
			data.push_back(makeValue<T>(key));
		}
	}
	return data;
}

template<typename T>
double measure(const std::vector<T>& source, const std::vector<T>& expected, int n, int algorithm) {
	auto data = source;
	std::less<T> comp;
	auto start = Clock::now();
	for (T* p = data.data(); p != data.data() + data.size(); p += n) {
		if (algorithm == -1) sort_detail::insertionSort(p, p + n, comp);
		else if (algorithm == -2) baseline_detail::quickSort(p, p + n, comp, 0);
		else if (algorithm == -3) std::sort(p, p + n, comp);
		else sort_detail::quickSort(p, p + n, comp, algorithm);
	}
	auto end = Clock::now();
	if (data != expected) std::abort();
	return std::chrono::duration<double, std::nano>(end - start).count() / (data.size() / n);
}

template<typename T>
void run(const std::string& type, const std::string& mode, bool smoke) {
	std::mt19937 random(42), order(43);
	std::vector<int> algorithms = mode == "tune" ? std::vector<int>{0,2,4,8,10,12,14,16,18,20,24,28,32,40,48,64,96,128} : mode == "compare" ? std::vector<int>{-2,0,-3} : std::vector<int>{-1,0};
	std::vector<int> sizes;
	if (mode == "tune" || mode == "compare") sizes = {64,256,1024,4096,16384};
	else for (int n = 2; n <= (smoke ? 64 : 512); ++n) sizes.push_back(n);
	if (smoke && sizes.size() == 5) sizes = {64,256};
	auto warm = makeInputs<T>(64, 128, "random", random);
	auto expected = warm;
	for (size_t i = 0; i < warm.size(); i += 64) std::sort(expected.begin()+i, expected.begin()+i+64);
	auto deadline = Clock::now() + std::chrono::seconds(smoke ? 0 : 2);
	do { for (int a : algorithms) measure(warm, expected, 64, a); } while (Clock::now() < deadline);
	for (std::string pattern : {"reverse", "random", "sorted", "duplicates"}) {
		for (int n : sizes) {
			int count = std::max(4, std::min(1000, 32768 / n));
			for (int repeat = -2; repeat < (smoke ? 3 : 15); ++repeat) {
				auto source = makeInputs<T>(n, count, pattern, random);
				auto expected = source;
				for (int i = 0; i < count; ++i) std::sort(expected.begin()+i*n, expected.begin()+(i+1)*n);
				std::shuffle(algorithms.begin(), algorithms.end(), order);
				for (int a : algorithms) {
					double ns = measure(source, expected, n, a);
					if (repeat >= 0) std::cout << mode << ',' << type << ',' << pattern << ',' << n << ',' << a << ',' << repeat << ',' << count << ',' << ns << '\n';
				}
			}
		}
	}
}
int main(int argc, char** argv) {
	std::string mode = argc > 1 ? argv[1] : "cross";
	std::string type = argc > 2 ? argv[2] : "int";
	bool smoke = argc > 3 && std::string(argv[3]) == "smoke";
	if (mode != "cross" && mode != "tune" && mode != "compare") return 1;
	std::cout << "mode,type,pattern,size,algorithm,repeat,count,ns\n" << std::setprecision(10);
	if (type == "int") run<int>(type, mode, smoke);
	else if (type == "string") run<std::string>(type, mode, smoke);
	else if (type == "record") run<Record>(type, mode, smoke);
	else return 1;
}
