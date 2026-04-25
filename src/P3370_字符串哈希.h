#ifndef P3370_
#define p3370_

#include <iostream>
#include <algorithm>
#include <unordered_map>
#include <unordered_set>

class Solution {
public:
	static int Foo() {
		std::ios::sync_with_stdio(false);
		std::cin.tie(nullptr);

		int n;
		std::cin >> n;
		std::unordered_map<std::string, unsigned long> map;
		std::unordered_set<int> set;
		for (int i = 0; i < n; i++) {
			std::string s;
			std::cin >> s;
			map[s] = GetHashCode(s);
		}
		std::cout << map.size() << std::endl;
		return 0;
	}

private:
	static unsigned long GetHashCode(const std::string& s);
	static int GetNotEqualNum(unsigned long* hashCodes, int size) ;
};

inline unsigned long Solution::GetHashCode(const std::string &s) {
	if (s.empty()) {throw std::invalid_argument("empty string");}
	long hash = s[0];
	for (int i = 1; i < s.size(); i++) {
		constexpr int base = 331;
		hash = hash * base + s[i];
	}
	return hash;
}

inline int Solution::GetNotEqualNum(unsigned long* hashCodes, int size) {
	int count = 1;
	std::sort(hashCodes, hashCodes + size);
	for (int i = 1; i < size; i++)
		if (hashCodes[i] != hashCodes[i - 1])
			++count;
	return count;
}

#endif

