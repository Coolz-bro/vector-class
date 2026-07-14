#include<ostream>
#include <initializer_list>

template<typename T>
Vector<T>::Vector():capacity(10),size(0),elements(new T[capacity]){}

template<typename T>
Vector<T>::Vector(std::initializer_list<T> initList):size(initList.size()),capacity(10),elements(new T[capacity]){
    int i = 0;
    for( auto& element:initList){
        elements[i] = element;
        ++i;
    }
}


template<typename T>
Vector<T>::Vector(Vector&& vec):size(vec.size),elements(vec.elements){
    vec.elements = nullptr;
    vec.size = 0 ;
}

template<typename T>
Vector<T>::~Vector(){
    delete [] elements;
}

template<typename T>
void Vector<T>::print(){
    if(!empty()){
        std::cout<<"{";
        for(size_t i = 0;i<size;++i){
            std::cout<<elements[i];
            if(i  != size-1){
                std::cout<<",";
            }
        }
        std::cout<<"}"<<std::endl;
    }
    else
        std::cout<<"Die Liste ist leer!"<<std::endl;
}

template<typename T>
bool Vector<T>::empty(){return size == 0 ;}

template<typename T>
void Vector<T>::push_back(const T& element){
    elements[size] = element ;
    if(size >= capacity){
        capacity+=5;
        T* tmp = new T [size];
        for(int i = 0; i<size;++i){
            tmp[i] = elements[i];
        }
        delete [] elements;
        elements = new T [capacity];
        for(int i = 0; i<size;++i){
            elements[i] = tmp[i];
        }
    }
    ++size;
}

template<typename T>
void Vector<T>::pop_back(){
    if(!empty()){
        elements[size - 1] = T{} ;
        --size;
    }
}

template<typename T>
size_t Vector<T>::getCapacity()const{
    return capacity;
}

template<typename T>
size_t Vector<T>::length()const{
    return size;
}

template<typename T>
const T& Vector<T>::at(size_t index)const{
    if(index < size)
        return elements[index];
    
    throw std::out_of_range("Vector::at: Index außerhalb des gültigen Bereichs");
} 

template<typename T>
const T& Vector<T>::operator[](size_t index)const{
    return at(index);
}

template<typename T>
std::ostream& operator<<(std::ostream& os, const Vector<T>& obj){
    os<<"{";
    for(size_t i = 0; i<obj.length();++i){
        os << obj[i];
        if(i != obj.length() - 1){
            os<<",";
        }
    }
    os<<"}";
    return os;    
}


template<typename T>
void Vector<T>::resize(size_t neuSize){
    capacity = neuSize;
    if(!empty()){
        T* tmp = new T[size];
        for(size_t i=0; i<size;++i){
            tmp[i] = elements[i];
        }
        delete [] elements ;
        elements = new T[capacity];
        for(size_t i=0; i<size;++i){
            elements[i] = tmp[i];
        }
    }
}

template<typename T>
void Vector<T>::erase(size_t index){
    if(index >= size)
        throw std::out_of_range("Vector::at: Index außerhalb des gültigen Bereichs");

    for(int i = index; i< size - 1;++i){
        elements[i] = std::move(elements[i+1]);
    }
    --size;

}