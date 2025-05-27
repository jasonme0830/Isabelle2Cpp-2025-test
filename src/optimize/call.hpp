#pragma once

#include "../utils/config.hpp"
#include <chrono> //用于获取程序段运行的时间
#include <iomanip> // 用于 setprecision 和 fixed，获取精确的时间而不是科学计数法
#include <iostream>
#include <string>
#include <random>
#include <type_traits> //获取引用指向的地址



#include "gen_code/tree_func.hpp"



class TestList{
    bool copy;
    int float_size;

    template<typename T1>
    void print_list(const std::list<T1> &);
    template<typename T1>
    void print_deque(const std::deque<T1> &);
    std::deque<std::uint64_t> receive_deque(std::deque<std::uint64_t>);
  
    std::deque<std::uint64_t> generateRandomNumbers(int);
    std::list<std::uint64_t> DequeToList(std::deque<uint64_t> &);
    void checkRandomDeque(const std::deque<std::uint64_t> &);
    
public:
    TestList(){
        copy = false;
        float_size = theConfig.get_float();
    }

    void test_AddListHead(int);
    void test_AddListTail(int);
    void test_AddListI(int);
    void test_DelListHead(int);
    void test_DelListTail(int);
    void test_DelListI(int);
    void test_SearchList(int);
    void test_ModifyValue(int);
    void test_ModifyIndex(int);
    void test_App(int);
    void test_Reverse(int);
    void test_Reverse2(int);
    void test_Insert(int);

    void test_InsertSort(int);
    void test_MergeSort(int);
    void test_Bs(int);

    //others
    void test_deque_move(int);
    void test_list_func(int);
};



class TestNum{
    bool copy;
    int float_size;

public:
    TestNum(){
        copy = false;
        float_size = theConfig.get_float();
    }

    void test_TwoFib(const std::deque<int> &);
    void test_ThreeFib(const std::deque<int> &);
    void test_FourFib(const std::deque<int> &);
    void test_Jacobsthal(const std::deque<int> &);
    void test_Narayana(const std::deque<int> &);
    void test_Leonardo(const std::deque<int> &);
    void test_Padua(const std::deque<int> &);
    void test_Pell(const std::deque<int> &);
    void test_Lucas(const std::deque<int> &);
    void test_nineFib(int);
};



class TestTree{
    bool copy;
    int float_size;

    template<typename T1>
    void print_list(const std::list<T1> &);
    template<typename T1>
    void print_deque(const std::deque<T1> &);
    void print_tree(const tree<uint64_t> &);
    tree<uint64_t> receive_tree(tree<uint64_t>);

    std::deque<uint64_t> generateRandomNumbers(int);
    void checkRandomDeque(const deque<uint64_t>&);

public:
    TestTree(){
        copy = false;
        float_size = theConfig.get_float();
    }

    void test_searchTree1(int);
    void test_searchTree2(int);
    void test_searchTree3(int);
    void test_insertTree(int);
    void test_transtolist(int);
    void test_rightest(int);
    void test_rightestleft(int);
    void test_delroot(int);
    void test_delete(int);
    void test_changeTree(int);
    void test_sortTree(int);
    void test_addtreeroot(int);

    void test_tree_func(int);
    void test_copy_move(int);
};


