#ifndef SRC_HPP
#define SRC_HPP
#include <iostream>

struct Permutation { // 置换
    int* mapping; // 我觉得这里存啥你应该知道
    size_t size; // 上面那个数组的长度

    Permutation(size_t size) {
        this->size = size;
        mapping = new int[size];
        for (size_t i = 0; i < size; ++i) {
            mapping[i] = i;
        }
    }

    Permutation(const int* mapping, size_t size) {
        this->size = size;
        this->mapping = new int[size];
        for (size_t i = 0; i < size; ++i) {
            this->mapping[i] = mapping[i];
        }
    }

    ~Permutation() {
        delete[] mapping;
    }

    void apply(int* permutation) const {
        int* temp = new int[size];
        for (size_t i = 0; i < size; ++i) {
            temp[i] = permutation[mapping[i]];
        }
        for (size_t i = 0; i < size; ++i) {
            permutation[i] = temp[i];
        }
        delete[] temp;
        
        // Debug output
        // std::cerr << "After apply: ";
        // for (size_t i = 0; i < size; ++i) {
        //     std::cerr << permutation[i] << " ";
        // }
        // std::cerr << std::endl;
    }

    Permutation operator*(const Permutation& other) const {
        Permutation result(size);
        for (size_t i = 0; i < size; ++i) {
            result.mapping[i] = mapping[other.mapping[i]];
        }
        return result;
    }

    Permutation inverse() const {
        Permutation result(size);
        for (size_t i = 0; i < size; ++i) {
            result.mapping[mapping[i]] = i;
        }
        return result;
    }

    friend std::ostream& operator<<(std::ostream& os, const Permutation& p) {
        // 这里重载了输出流，使得输出更方便。这里不需要修改代码。
        os << "[";
        for (size_t i = 0; i < p.size; ++i) {
            os << p.mapping[i];
            if (i < p.size - 1) {
                os << " ";
            }
        }
        os << "]";
        return os;
    }
};

struct Transposition { // 对换
    int a, b;

    Transposition() {
        a = 0;
        b = 0;
    }

    Transposition(int a, int b)  {
        this->a = a;
        this->b = b;
    }

    void apply(int* permutation, size_t size) const {
        if (a != b) {
            std::swap(permutation[a], permutation[b]);
        }
    }

    friend std::ostream& operator<<(std::ostream& os, const Transposition& t) {
        // 这里重载了输出流，使得输出更方便。这里不需要修改代码。
        os << "{" << t.a << " " << t.b << "}";
        return os;
    }

    Permutation toPermutation(size_t size) const {
        Permutation result(size);
        if (a != b) {
            result.mapping[a] = b;
            result.mapping[b] = a;
        }
        return result;
    }
};

struct Cycle { // 轮换
    int* elements;// 我也觉得这里存啥你应该知道
    size_t size;

    Cycle(const int* elements, size_t size) {
        this->size = size;
        this->elements = new int[size];
        for (size_t i = 0; i < size; ++i) {
            this->elements[i] = elements[i];
        }
    }

    ~Cycle() {
        delete[] elements;
    }

    void apply(int* permutation, size_t size) const {
        if (this->size == 0) return;
        
        std::cerr << "Cycle apply: size=" << size << ", this->size=" << this->size << std::endl;
        std::cerr << "Cycle elements: ";
        for (size_t i = 0; i < this->size; ++i) {
            std::cerr << elements[i] << " ";
        }
        std::cerr << std::endl;
        
        std::cerr << "Before: ";
        for (size_t i = 0; i < size; ++i) {
            std::cerr << permutation[i] << " ";
        }
        std::cerr << std::endl;
        
        // Create a mapping from element value to its position in the cycle
        int* pos = new int[size];
        for (size_t i = 0; i < size; ++i) {
            pos[i] = -1; // Initialize to -1
        }
        for (size_t i = 0; i < this->size; ++i) {
            pos[elements[i]] = i;
        }
        
        // Create a temporary array to store the result
        int* temp = new int[size];
        for (size_t i = 0; i < size; ++i) {
            temp[i] = permutation[i];
        }
        
        // Apply the cycle: each element goes to the position of the next element in the cycle
        for (size_t i = 0; i < this->size; ++i) {
            int current = elements[i];
            int next = elements[(i + 1) % this->size];
            std::cerr << "i=" << i << ", current=" << current << ", next=" << next << ", permutation[current]=" << permutation[current] << std::endl;
            temp[next] = permutation[current];
        }
        
        // Copy back to the original array
        for (size_t i = 0; i < size; ++i) {
            permutation[i] = temp[i];
        }
        
        std::cerr << "After: ";
        for (size_t i = 0; i < size; ++i) {
            std::cerr << permutation[i] << " ";
        }
        std::cerr << std::endl;
        
        delete[] pos;
        delete[] temp;
    }

    friend std::ostream& operator<<(std::ostream& os, const Cycle& c) {
        // 这里重载了输出流，使得输出更方便。这里不需要修改代码。
        os << "{";
        for (size_t i = 0; i < c.size; ++i) {
            os << c.elements[i];
            if (i < c.size - 1) {
                os << " ";
            }
        }
        os << "}";
        return os;
    }

    Permutation toPermutation(size_t size) const {
        // Start with identity permutation
        Permutation result(size);
        
        if (this->size == 0) return result;
        
        // For each element in the cycle, map it to the next element
        for (size_t i = 0; i < this->size; ++i) {
            int current = elements[i];
            int next = elements[(i + 1) % this->size];
            result.mapping[current] = next;
        }
        
        return result;
    }
};


#endif