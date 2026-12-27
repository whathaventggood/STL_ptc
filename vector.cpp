#include <iostream>
#include <cassert>

class MyVector
{
private:
    int *data_;
    size_t size_;
    size_t capacity_;

public:
    MyVector() : data_(nullptr), size_(0), capacity_(0) {};
    ~MyVector()
    {
        delete[] data_;
    };

    void push_back(int value)
    {
        if (capacity_ == 0)
        {
            int *tmp = new int[1];
            delete[] data_;
            data_ = tmp; // 出了作用域tmp指针自动销毁
            capacity_ = 1;
        }
        else if (size_ == capacity_)
        {
            int *tmp = new int[size_ << 1];
            for (std::size_t i = 0; i < size_; i++)
                tmp[i] = data_[i];
            delete[] data_;
            data_ = tmp;
            capacity_ <<= 1;
        }
        data_[size_++] = value;
    };
    void pop_back()
    {
        if (size_)
            --size_;
    };

    size_t size() const
    {
        return size_;
    };
    size_t capacity() const
    {
        return capacity_;
    };
    bool empty() const
    {
        return size_ == 0;
    };

    int &operator[](size_t index)
    {
        return data_[index];
    };
    MyVector(const MyVector &other)
    {
        data_ = new int[other.capacity_];
        size_ = other.size_;
        capacity_ = other.capacity_;
        for (size_t i = 0; i < size_; i++)
            data_[i] = other.data_[i];
    }
    MyVector &operator=(const MyVector &other)
    {
        if (this == &other)return *this;
        int *tmp = new int[other.capacity_];
        delete[] data_;
        size_ = other.size_;
        capacity_ = other.capacity_;
        data_ = tmp;
        for (size_t i = 0; i < size_; i++)
            data_[i] = other.data_[i];
        return *this;
    }
};

int main()
{
    MyVector a;
    a.push_back(10);
    a.push_back(20);

    MyVector b = a;
    b[0] = 100;

    assert(a[0] == 10);
    assert(b[0] == 100);

    MyVector c;
    c.push_back(999);
    c = a;

    assert(c.size() == a.size());
    assert(c.capacity() == a.capacity());

    c[1] = 200;
    assert(a[1] == 20);

    a = a;
    assert(a[0] == 10);

    MyVector d;
    c = d;
    assert(c.empty());

    a = b = c;
    assert(a.empty() && b.empty());

    std::cout << "All tests passed!\n";
}