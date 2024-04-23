#pragma once

#include <chrono> //用于获取程序段运行的时间
#include <iomanip> // 用于 setprecision 和 fixed，获取精确的时间而不是科学计数法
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
    for(int i=0;i<1000000;++i){
        alist.push_back(i);
    }

    newTree<int> atree = newTree<int>::new_newNode(l_leaf, alist, r_leaf);
    // newTree<int> btree = newTree(atree);
    // newTree<int> ctree = newTree<int>::new_newLeaf();
    

    // cout<<"a_address: "<<&atree.value_<<endl;
    // cout<<"b_address: "<<&btree.value_<<endl;
    // cout<<"c_address: "<<&ctree.value_<<endl;

    std::list<int> dlist;
    for(int i=0;i<1000000;++i){
        dlist.push_back(1111111);
    }
    newTree<int> d_leaf = newTree<int>::new_newLeaf();
    newTree<int> dtree = newTree<int>::new_newNode(d_leaf, dlist, atree);

    std::list<int> e_list;
    for(int i=0;i<1000000; ++i){
        e_list.push_back(2222222);
    }
    newTree<int> e_leaf = newTree<int>::new_newLeaf();
    newTree<int> etree = newTree<int>::new_newNode(e_leaf, e_list, dtree);

    cout<<"d_address: "<<&etree.value_<<endl;
    cout<<"origin dtree address: "<<etree.as_newNode().p3_<<endl<<endl;
    // cout<<"next address: ";

    auto start_copy = std::chrono::high_resolution_clock::now();
    newTree<int> copy_tree = etree;
    auto end_copy = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed_copy = end_copy - start_copy;
    cout<<"### Copy time: "<<elapsed_copy.count()<<"s\n";

    cout<<"copy_address: "<<&copy_tree.value_<<endl;
    cout<<"copy dtree address: "<<copy_tree.as_newNode().p3_<<endl<<endl;

    auto start_move = std::chrono::high_resolution_clock::now();
    newTree<int> move_tree = std::move(etree);
    auto end_move = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed_move = end_move - start_move;
    cout<<"### Move time: "<<elapsed_move.count()<<"s\n";

    cout<<"move_address: "<<&move_tree.value_<<endl;
    cout<<"move dtree address: "<<move_tree.as_newNode().p3_<<endl;
    cout<<"origin dtree address: "<<etree.as_newNode().p3_<<endl;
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