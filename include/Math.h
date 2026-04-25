//
// Created by Lenovo‘ on 25-12-21.
//

#ifndef MATH_H
#define MATH_H

#include <vector>
#include <map>

template <typename T>
concept can_add_and_multiple = requires(T a, T b)
{
	{ a + b }->std::same_as<T>;
	{ a * b }->std::same_as<T>;
};

template<class T>
concept has_global_info = requires(T t, int index)
{
	{ t.GetNeighbor(index) } -> std::same_as<const T*>;
	{ t.GetWeight(index) } -> std::same_as<double>;
};

template <typename T>
requires can_add_and_multiple<T>
std::vector<T> ConvolutionArray(const std::vector<T>& signal, const std::vector<T>& core)
{
	const int n1 = signal.size();
	const int n2 = core.size();
	std::vector<T> res(n1 + n2 - 1,0);
	int length     = 0;
	const int nRes = res.size();
	const int nMin = std::min(n1, n2);
	const int nMax = std::max(n1, n2);
	for (int delta = 1; delta <= nRes; delta++) {
		if (delta < nMin) {
			length = delta;
		}else if (delta < nMax) {
			length = nMin;
		}else {
			length = nMin - (delta - nMax);
		}

		const int index1 = delta < n2 ? 0 : delta - n2;
		const int index2 = delta > n1 ? delta - n1 : 0;

		for (int i = 0; i < length; i++) {
			res[delta - 1] += core[index2 + i] * signal[index1 + length - 1 - i];
		}
	}
	return res;
}

template<class T>
requires has_global_info<T>
std::vector<double> Dijkstra(std::vector<T*> nodes)
{
	int n = nodes.size();
	std::vector<double> dis(n,0xFFFFFFFF);
	std::vector<const T*> predecessors(n,nullptr);
	std::vector<bool> visited(n,false);
	std::map<std::string,int> nodeIndices;
	dis[0] = 0.0;
	predecessors[0] = nodes[0];
	visited[0] = true;
	for (int i = 0; i < n; i++) {
		nodeIndices[nodes[i]->name] = i;
	}


	const T* tmp = nodes[0];
	double min = 0xFFFFFFFF;
	double pre = 0.0;
	int minIndex = 0;

	for(int i = 0; i < n; i++) {
		min = 0xFFFFFFFF;

		// 遍历邻居,填充到dis中
		for(int j = 0; j < tmp->neighbors.size(); j++) {
			int index = nodeIndices[tmp->neighbors[j]->name];
			if(pre + tmp->weights[j] < dis[index]) {
				dis[index] = pre + tmp->weights[j];
			}
		}
		for (int j = 0; j < n; ++j) {
			if (visited[j])
				continue;
			if (dis[j] < min) {
				min = dis[j];
				minIndex = j;
				tmp = nodes[j];
			}
		}

		if (min == 0xFFFFFFFF)
			break;
		predecessors[minIndex] = tmp;
		dis[minIndex] = min;
		visited[minIndex] = true;
		pre = min;
	}

	return dis;
}


class  LongNum
{
public:
	LongNum() = default;
	explicit LongNum(long num)
	{
		head = new char[sizeof(long)];
		value = head;
		size = capacity = sizeof(long);
		for (int i = sizeof(long) - 1; i >= 0; --i) {
			value[i] = num & 0xFF;
			num >>= 8;
		}
	}
	LongNum(const LongNum& num)
	{
		if (num.capacity == 0)
			return;
		head = new char[num.capacity];
		std::memcpy(head, num.head, num.capacity);
		size = num.size;
		capacity = num.capacity;
		value = head + num.capacity - num.size;
	}
	LongNum(LongNum&& num) noexcept
	{
		if (num.capacity == 0)
			return;
		this->head = num.head;
		this->size = num.size;
		this->capacity = num.capacity;
		this->value = num.value;
		num.head = nullptr;
		num.value = nullptr;
		num.size = 0;
		num.capacity = 0;
	}
	LongNum& operator=(LongNum&& num) noexcept
	{
		if (&num == this)
			return *this;
		delete[] head;
		this->head = num.head;
		this->value = num.value;
		this->size = num.size;
		this->capacity = num.capacity;
		num.head = nullptr;
		num.value = nullptr;
		num.size = 0;
		num.capacity = 0;
		return *this;
	}
	LongNum& operator=(const LongNum& num)
	{
		if (&num == this)
			return *this;
		delete[] head;
		this->head = new char[num.capacity];
		std::memcpy(this->head, num.head, num.capacity);
		this->size = num.size;
		this->capacity = num.capacity;
		this->value = head + num.capacity - num.size;
		return *this;
	}
	~LongNum()
	{
		delete[] head;
		head = nullptr;
		value = nullptr;
		size = 0;
		capacity = 0;
	}
	LongNum& Resize(size_t newSize)
	{
		if (newSize > this->size) {
			if (this->capacity >= newSize) {
				value = value - (newSize - this->size);
			}else {
				char* temp = new char[newSize]{0x00};
				memcpy(temp + newSize - this->size, this->value, this->size);
				delete[] this->head;
				this->value = temp;
				this->head = temp;
				this->capacity = newSize;
			}
		}else if (newSize < this->size) {
			value = value + newSize;
		}
		this->size = newSize;
		return *this;
	}
	size_t size = 0;
	size_t capacity = 0;
	char* value  = nullptr;
	char* head = nullptr;
private:

};
inline long long FastPow(long long base, long long exp)
{
	long long res = 1;
	while (exp > 0) {
		if (exp & 1) {
			res = res * base;
		}
		exp >>= 1;
		base = base * base;
	}
	return res;
}

inline long long GCD(long long a, long long b)
{
	while (b) {
		const long long temp = b;
		b = a % b;
		a = temp;
	}
	return a;
}

inline long long LCM(long long a, long long b)
{
	return a * b / GCD(a, b);
}

inline long long FindMagic(const int n, const int a, const int b)
{
	long long res = 0;
	long long lcm = LCM(a, b);
	long long l = 0, r = n * std::min(a,b);
	while (l <= r) {
		long long m = (l + r) / 2;
		if (m / a + m / b - m / lcm >= n) {
			res = m;
			r = m - 1;
		}else {
			l = m + 1;
		}
	}

	return res;
}
#endif //MATH_H
