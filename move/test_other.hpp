#pragma once

#include <chrono> //用于获取程序段运行的时间
#include <iomanip> // 用于 setprecision 和 fixed，获取精确的时间而不是科学计数法
#include <iostream>
#include <string>
#include <random>
#include <type_traits> //获取引用指向的地址

#include "other/other.hpp"
#include "other/linklist.hpp"

using namespace std;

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

template<typename T1>
void TestOther::print_list(const std::deque<T1> &argu){
    for(int i=0;i<argu.size();i++){
        cout<<argu[i]<<" ";
    }
    cout<<endl;
}

std::deque<uint64_t> 
TestOther::generateRandomNumbers(int count) {
    std::deque<uint64_t> randomNumbers;
    // randomNumbers.reserve(count); // 预分配空间以避免多次分配和重新分配

    // 定义随机数生成器
    std::random_device rd;
    std::mt19937 gen(rd());
    
    // 定义随机数分布范围，这里使用均匀分布
    std::uniform_int_distribution<> dis(1, count); // 生成1到n之间的随机数

    // 生成随机数并添加到向量中
    for (int i = 0; i < count; ++i) {
        randomNumbers.push_back(dis(gen));
    }

    return randomNumbers;
}






