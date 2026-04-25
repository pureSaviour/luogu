#include <iostream>
#include <algorithm>
#include <unordered_map>
#include <unordered_set>

static unsigned long GetHashCode(const std::string& s);
static int GetNotEqualNum(unsigned long* hashCodes, int size) ;

int main() {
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
unsigned long GetHashCode(const std::string &s) {
    const int base = 331;
    if (s.empty()) {throw std::invalid_argument("empty string");}
    long hash = s[0];
    for (int i = 1; i < s.size(); i++) {
        hash = hash * base + s[i];
    }
    return hash;
}

int GetNotEqualNum(unsigned long *hashCodes, int size) {
    int count = 1;
    std::sort(hashCodes, hashCodes + size);
    for (int i = 1; i < size; i++)
        if (hashCodes[i] != hashCodes[i - 1])
            ++count;
    return count;
}
