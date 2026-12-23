#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include<vector>
#include <charconv>
#include <optional>
#include <algorithm>
#include<omp.h>
// g++ -std=c++20 -Wall -Wextra -fsanitize=address,undefined practice.cpp -o run


//MyVector================================>
template<typename T>
class MyVector{
    T* data_ = nullptr;
    size_t size_ = 0;
    size_t capacity_ = 0;

public:
    MyVector() = default;
    MyVector(const MyVector&) = delete;
    MyVector& operator=(const MyVector&) = delete;

   

    void grow(){
        std::size_t new_cap = (capacity_ == 0) ? 1 : capacity_ * 2;  //Amortized O(1)
        reserve(new_cap);
        std::cout<<"memory grown"<<std::endl;
    }

    void push_back(const T& elem){
        if(capacity_ <= size_) grow();
        new (data_ + size_) T(elem);
        size_++;
    }

    void pop_back(){
        if(size_ == 0) {
         std::cout<<"no element to pop"<<std::endl;
            return;
        }
        --size_;
        data_[size_].~T();
        std::cout<<"poped"<<std::endl;
    }

    int capacity(){
        return capacity_;
    }

    template<typename ...Args>
    void emplace_back(Args&&... args){              //forwarding reference..
        if(capacity_ <= size_) grow();

        new (data_ + size_) T(std::forward<Args>(args)...);
        size_++;
        return;
    }

    void reserve(const size_t& new_cap){
        if(new_cap <= capacity_) return;
         T* new_data = static_cast<T*>(::operator new(new_cap * sizeof(T)));    //global memory allocator, 

        for(std::size_t i = 0; i<size_ ; i++){
            new(new_data + i) T(std::move(data_[i]));
            data_[i].~T();
        }
        ::operator delete(data_);

        data_ = new_data;
        capacity_ = new_cap;
    }

    ~MyVector(){

        for(int i = 0 ; i<size_ ; i++) data_[i].~T();
        ::operator delete(data_);
    }
    
    T& operator[](std::size_t i){return data_[i];}
    
};

//MyUniqueptr===================================================================>

template<typename T>
class My_default_deleter{
public:
    void operator()(T* ptr){
        delete ptr;
    }
};

template<typename T, typename Deleter = My_default_deleter<T>>
class My_Unique_ptr{
public:
    T* obj = nullptr;
    Deleter deleter;

    My_Unique_ptr(const My_Unique_ptr& ) = delete;
    My_Unique_ptr& operator=(const My_Unique_ptr&) = delete;

    explicit My_Unique_ptr (T* rawptr){
        this->obj = rawptr;
    }

    explicit My_Unique_ptr(My_Unique_ptr&& old_uptr) noexcept{
        this->obj = old_uptr.obj;
        old_uptr.obj = nullptr;
        std::cout<<"Deleting old ptr and moved to new unique_ptr"<<std::endl;
    }

    My_Unique_ptr& operator=(My_Unique_ptr&& old_ptr) noexcept{
        if(this != &old_ptr){         //self moving check

        if(obj != nullptr){
            deleter(obj);        //removed currently owned item
        }
        obj = old_ptr.obj;
        old_ptr.obj = nullptr;
    }
        return *this;
    }
    
    ~My_Unique_ptr(){
        if(obj != nullptr){
            deleter(obj);
        }
    }
    
};


template<typename T, typename ...Args>
My_Unique_ptr<T> My_make_unique(Args&&... args){
    return My_Unique_ptr<T>(new T(std::forward<Args>(args)...));
}



struct Noisy {
    int id;
    std::string st;
    Noisy(int i, std::string str) : id(i) , st(str){ std::cout << "make " << id << " string "<< str <<'\n'; }
    Noisy(const Noisy& o) : id(o.id), st(o.st) { std::cout << "copy " << id << " string "<< st << '\n'; }
    // ~Noisy() { std::cout << "destroy " << id << "string "<< st << '\n'; }
};


int main() {

   MyVector<Noisy> vec;
    Noisy obj(1, "hello"); 
    
   vec.push_back(obj);
  
   std::cout<<vec[0].id<< vec.capacity() <<std::endl;
   vec.emplace_back(2, "world");                             //copy contructor for obj used in place of move when grown the memory
    std::cout<<vec[1].id<<vec[1].st<< vec.capacity() <<std::endl;
    // My_Unique_ptr<Noisy> strc = My_make_unique<Noisy>(20, "Hello!!");
    // My_Unique_ptr<int[]> arr_ptr = My_make_unique<int[]>(new int[10]{});
    // for(int i = 0; i <10 ; i++){
    //     std::cout<<arr_ptr[i]<<std::endl;
    // }
}