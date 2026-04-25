//
// Created by Lenovo‘ on 25-12-1.
//

#ifndef BITMAP_H
#define BITMAP_H
#include <cstdint>
#include <cstring>
#include <string>


class BitMap {
public:
	explicit BitMap(int length,int startIndex = 0)
	{
		this->length = (length + 31) / 32;
		this->startIndex = startIndex;
		bits = new uint32_t[this->length];
		memset(bits,0, this->length * sizeof(int));
	}

	BitMap(const BitMap& other);
	BitMap(BitMap&& other) noexcept;
	BitMap& operator=(const BitMap& other);
	BitMap& operator=(BitMap&& other) noexcept;
	~BitMap()
	{
		delete[] bits;
	}
	void Add(int value) const;
	void Remove(int value) const;
	[[nodiscard]] bool Contains(int value) const;
	void Reverse(int value) const;
	void Clear() const;
private:
	int length;
	int startIndex;
	uint32_t *bits;
};



#endif //BITMAP_H
