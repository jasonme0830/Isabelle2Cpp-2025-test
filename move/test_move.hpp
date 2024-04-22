#pragma once

#include <iostream>

#include "copy/copy.hpp"
#include "linklist/linklist.hpp"

using namespace std;

class TestMove{

    bool copy;
    bool linklist;

public:
    TestMove(){
        copy = false;
        linklist = false;
    }

    void test_copy();
    void test_linklist();


};

void
TestMove::test_copy(){
    newTree<int> l_leaf = newTree<int>::new_newLeaf();
    newTree<int> r_leaf = newTree<int>::new_newLeaf();

    std::list<int> alist;

    for(int i=0;i<100;++i){
        alist.push_back(i);
    }
    newTree<int> atree = newTree<int>::new_newNode(l_leaf, alist, r_leaf);
    newTree<int> btree = newTree(atree);
    newTree<int> ctree = newTree<int>::new_newLeaf();
    ctree = atree;

    cout<<"a_address: "<<&atree.value_<<endl;
    cout<<"b_address: "<<&btree.value_<<endl;
    cout<<"c_address: "<<&ctree.value_<<endl;
}


template<typename T>
void getListIntByIndex(DoublyLinkedList<T> list_three, int TEST_INDEX){

    cout<<list_three.getSize()<<endl;
    cout<<"test move data right: "<<list_three.getByIndex(TEST_INDEX)->data<<endl;
}
void
TestMove::test_linklist(){
    DoublyLinkedList<int> list_one;
    int LIST_SIZE = 10000;
    int TEST_INDEX = 666;

    for(int i=0;i<LIST_SIZE;i++){
        list_one.add(i);
    }

    cout<<list_one.getSize()<<endl;

    //not use std::move
    auto start = std::chrono::high_resolution_clock::now();
    getListIntByIndex(list_one, TEST_INDEX);
    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed = end - start;
    cout<<"### Not use move time: "<<elapsed.count()<<"s\n";


    //use std::move
    auto move_start = std::chrono::high_resolution_clock::now(); 
    DoublyLinkedList<int> list_two;
    list_two = std::move(list_one); 
    auto move_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> move_elapsed = move_end - move_start;  
    // 将 duration 转换为秒  
    double elapsed_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(move_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(20); // 例如，设置为6位小数 
    std::cout << "*** Use move time: " << move_elapsed.count() << "s  Size: "<<list_two.getSize()<<endl;
    cout<<"test move data right: "<<list_two.getByIndex(666)->data<<endl;
}