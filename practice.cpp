#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include<vector>
#include <charconv>
#include <optional>
#include <algorithm>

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

        T* new_data = static_cast<T*>(::operator new(new_cap * sizeof(T)));    //global memory allocator, 

        for(std::size_t i = 0; i<size_ ; i++){
            new(new_data + i) T(data_[i]);
            data_[i].~T();
        }
        ::operator delete(data_);

        data_ = new_data;
        capacity_ = new_cap;
        std::cout<<"memory grown!!"<<std::endl;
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

    My_Unique_ptr(T* rawptr){
        this->obj = rawptr;
    }

    My_Unique_ptr(My_Unique_ptr<T>&& old_uptr){
        this->obj = old_uptr.obj;
        old_uptr.obj = nullptr;
        std::cout<<"Deleting old ptr and moved to new unique_ptr"<<std::endl;
    }

    ~My_Unique_ptr(){
        if(obj != nullptr){
            deleter(obj);
        }
    }
    
};


template<typename T, typename Deleter = My_default_deleter<T>>
My_Unique_ptr<T, Deleter> My_make_unique(T& obj){

}



struct Noisy {
    int id;
    Noisy(int i) : id(i) { std::cout << "make " << id << '\n'; }
    Noisy(const Noisy& o) : id(o.id) { std::cout << "copy " << id << '\n'; }
    ~Noisy() { std::cout << "destroy " << id << '\n'; }
};


int main() {
    // MyVector<Noisy> vecn;
    
    // vecn.push_back(Noisy(10));
    // std::cout<<"==============================================>"<<std::endl;
    // vecn.push_back(Noisy(20));
    // vecn.pop_back();
    // std::unique_ptr<int> ptr = std::make_unique<int>(10);

   
    
    My_Unique_ptr<int> uptr(new int(10));

    My_Unique_ptr<int> new_un_ptr(std::move(uptr));

    std::cout<<"this is from new_un_ptr loc = "<<new_un_ptr.obj<<"containing = "<<*new_un_ptr.obj<<std::endl;
    // std::cout<<"old unique_ptr loc = "<<uptr.obj<<"old ptr data = "<<*uptr.obj<<std::endl; // unexpected behaviour expected :)
}