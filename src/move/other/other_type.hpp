#pragma once

#include<iostream>
#include <cstdint>
#include <cstdlib>
#include <list>
#include <memory>
#include <variant>
#include <deque>
#include <functional>
#include <map>
#include <optional>

using namespace std;

template <typename T>  
struct Node {  
    T data;  
    Node<T>* prev;  
    Node<T>* next;  
    
    //默认构造函数
    Node(T data) : data(data), prev(nullptr), next(nullptr) {} 

    //移动构造函数
    Node(Node&& other) : data(std::move(other.data)), prev(other.prev), next(other.next){}
    //拷贝赋值运算符
    // Node& operator=(Node& other) noexcept {
    //     if(this != other){
    //         data = other.data;
    //         prev = other.prev;
    //         next = other.next;
    //     }
    //     return *this;
    // }
    //移动赋值运算符
    Node& operator=(Node&& other) noexcept {
        if(this!= &other){
            delete prev;
            delete next;
            data = std::move(other.data);
            prev = other.prev;
            other.prev = nullptr;
            next = other.next;
            other.next = nullptr;
        }
        return *this;
    }
};
  
template <typename T>  
class DoublyLinkedList {  

private:  
    Node<T>* head;  
    Node<T>* tail;  
    size_t size;  
  
public:  
    DoublyLinkedList() : head(nullptr), tail(nullptr), size(0) {}  
    // 拷贝构造函数  
    DoublyLinkedList(const DoublyLinkedList& other) : head(nullptr), tail(nullptr), size(0) {  
        Node<T>* current = other.head;  
        while (current != nullptr) {  
            add(current->data);   
            current = current->next;  
        }  
    }  
    DoublyLinkedList(DoublyLinkedList&& other) : head(other.head), tail(other.tail), size(other.size){}
    // 拷贝赋值运算符  
    DoublyLinkedList& operator=(const DoublyLinkedList& other) {  
        if (this != &other) {  
            clear(); // 清除当前链表的内容  
  
            Node<T>* current = other.head;  
            while (current != nullptr) {  
                add(current->data); 
                current = current->next;  
            }  
        }  
        return *this;  
    } 
    DoublyLinkedList& operator=(DoublyLinkedList&& other) noexcept {
        if(this!= &other){
            delete head;
            delete tail;
            size = other.size;
            other.size = 0;
            head = other.head;
            tail = other.tail;
            other.head = nullptr;
            other.tail = nullptr;
        }
        return *this;
    }
  
    ~DoublyLinkedList() {  
        clear();  
    }  
  
    void add(T data) {  
        Node<T>* newNode = new Node<T>(data);  
  
        if (isEmpty()) {  
            head = newNode;  
            tail = newNode;  
        } else {  
            tail->next = newNode;  
            newNode->prev = tail;  
            tail = newNode;  
        }  
  
        size++;  
    }  
  
    void remove(T data) {  
        Node<T>* current = head;  
  
        while (current != nullptr) {  
            if (current->data == data) {  
                if (current == head && current == tail) {  
                    head = nullptr;  
                    tail = nullptr;  
                } else if (current == head) {  
                    head = current->next;  
                    head->prev = nullptr;  
                } else if (current == tail) {  
                    tail = current->prev;  
                    tail->next = nullptr;  
                } else {  
                    current->prev->next = current->next;  
                    current->next->prev = current->prev;  
                }  
  
                delete current;  
                size--;  
                return;  
            }  
  
            current = current->next;  
        }  
  
        std::cout << "Data not found in the list." << std::endl;  
    }  
  
    void update(T oldData, T newData) {  
        Node<T>* current = head;  
  
        while (current != nullptr) {  
            if (current->data == oldData) {  
                current->data = newData;  
                return;  
            }  
  
            current = current->next;  
        }  
  
        std::cout << "Old data not found in the list." << std::endl;  
    }  
  
    void find(T data) {  
        Node<T>* current = head;  
  
        while (current != nullptr) {  
            if (current->data == data) {  
                std::cout << "Data found in the list." << std::endl;  
                return;  
            }  
  
            current = current->next;  
        }  
  
        std::cout << "Data not found in the list." << std::endl;  
    }  
    
    Node<T>* getByIndex(int index){
        if( 0<=index && index<size){
            Node<T>* current = head;
            int i = 0;
            while(i<index){
                current = current->next;
                i++;
            }
            return current;
        }else{
            return nullptr;
        }
    }

    bool isEmpty() const {  
        return size == 0;  
    }  
  
    void clear() {  
        Node<T>* current = head;  
        Node<T>* next;  
  
        while (current != nullptr) {  
            next = current->next;  
            delete current;  
            current = next;  
        }  
  
        head = nullptr;  
        tail = nullptr;  
        size = 0;  
    }  
  
    size_t getSize() const {  
        return size;  
    }  
  
    void printList() {  
        Node<T>* current = head;  
  
        while (current != nullptr) {  
            std::cout << current->data << " ";  
            current = current->next;  
        }  
  
        std::cout << std::endl;  
    }  
}; 


//for test
class TestOther{
  bool state;
  int float_size = 18;

  template<typename T1>
  void print_list(const std::deque<T1> &); 

  std::deque<uint64_t> generateRandomNumbers(int);
  void checkRandomDeque(const std::deque<uint64_t>&);

public:
  TestOther(){
    state = false;
  }

  void test_bs(int);
  void test_fib(uint64_t);
};



//for other
namespace other_raw{


}
namespace other_addr{


}
namespace other_recu{


}



