//
// Created by Lenovo‘ on 25-12-1.
//

#include "../include/BitMap.h"

#include <iostream>

BitMap::BitMap(const BitMap& other)
{
	this->length = other.length;
	this->bits = new uint32_t[this->length];
	this->startIndex = other.startIndex;
	memcpy(this->bits,other.bits,this->length * sizeof(uint32_t));
}

BitMap::BitMap(BitMap&& other) noexcept
{
	this->length = other.length;
	this->startIndex = other.startIndex;
	this->bits = other.bits;
	other.bits = nullptr;
	other.length = 0;
	other.startIndex = 0;
}

BitMap& BitMap::operator=(const BitMap& other)
{
	if (this != &other) {
		this->length = other.length;
		this->startIndex = other.startIndex;
		this->bits = new uint32_t[this->length];
		memcpy(this->bits,other.bits,this->length * sizeof(uint32_t));
	}
	return *this;
}

BitMap& BitMap::operator=(BitMap&& other) noexcept
{
	if (this != &other) {
		this->length = other.length;
		this->startIndex = other.startIndex;
		this->bits = other.bits;
		other.bits = nullptr;
		other.length = 0;
		other.startIndex = 0;
	}
	return *this;
}

void BitMap::Add(const int value) const
{
	if (value >= startIndex + length * 32 || value < startIndex || !bits) {
		std::cerr << "value is over boundary" << std::endl;
		return;
	}

	int temp = value - startIndex;
	bits[temp / 32] |= 1 << (temp % 32);
}

void BitMap::Remove(const int value) const
{
	if (value >= startIndex + length * 32 || value < startIndex || !bits) {
		std::cerr << "value is over boundary" << std::endl;
		return;
	}

	int temp = value - startIndex;
	bits[temp / 32] &= ~(1 << (temp % 32));
}

bool BitMap::Contains(const int value) const
{
	if (value >= startIndex + length * 32 || value < startIndex || !bits) {
		return false;
	}

	int temp = value - startIndex;
	return bits[temp / 32] & (1 << (temp % 32));
}

void BitMap::Reverse(const int value) const
{
	if (value >= startIndex + length * 32 || value < startIndex || !bits) {
		std::cerr << "value is over boundary" << std::endl;
		return;
	}

	int temp = value - startIndex;
	bits[temp / 32] ^= 1 << (temp % 32);
}

void BitMap::Clear() const
{
	memset(bits, 0, sizeof(int) * length);
}
