//
// Created by Lenovo‘ on 26-1-11.
//

#ifndef STRING_H
#define STRING_H
#include <string>

template <typename T>
std::string StringB(T value,bool hasHead = false)
{
	const int bitSize = sizeof(T) * 8;
	std::string res = hasHead ? "0b" : "";
	for (int i = bitSize - 1; i >= 0; --i) {
		if (value & (1 << i)) {
			res += '1';
		}else {
			res += '0';
		}

		if (i % 8 == 0) {
			res += ' ';
		}
	}
	return res;
}

template <typename T>
std::string StringB(T* value,size_t size, bool hasHead = false)
{
	std::string res = hasHead ? "0b" : "";
	for (int i = 0; i < size; ++i) {
		res += StringB(value[i]);
	}

	return res;
}

#endif //STRING_H
