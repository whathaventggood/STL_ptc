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
        if(size_)--size_;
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
};

int main()
{
    MyVector v;

    assert(v.empty());
    assert(v.size() == 0);
    assert(v.capacity() == 0);

    v.push_back(10);
    v.push_back(20);
    v.push_back(30);

    assert(v.size() == 3);
    assert(v.capacity() == 4);
    assert(v[0] == 10);
    assert(v[2] == 30);

    v[1] = 100;
    assert(v[1] == 100);

    v.pop_back();
    assert(v.size() == 2);
    assert(v.capacity() == 4);

    std::cout << "All tests passed!\n";
}
