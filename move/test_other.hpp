#pragma once

#include <chrono> //用于获取程序段运行的时间
#include <iomanip> // 用于 setprecision 和 fixed，获取精确的时间而不是科学计数法
#include <iostream>
#include <string>
#include <random>
#include <type_traits> //获取引用指向的地址

#include "array/listsBefore.hpp"

class TestOther{
  bool state;
  int float_size = 18;

  template<typename T1>
  void print_list(const std::deque<T1> &); 

  std::deque<uint64_t> generateRandomNumbers(int);
  void checkRandomDeque(const deque<uint64_t>&);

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
void
TestOther::checkRandomDeque(const std::deque<uint64_t> &num_deque)
{
    cout<<"Size: "<<num_deque.size()<<endl;
    for(int i=0; i<num_deque.size();++i){
        if(i%100 == 0){cout <<endl;}
        cout<<num_deque[i]<<" ";
    }
    cout<<endl;
}


void 
TestOther::test_bs(int deque_size)
{
  std::deque<uint64_t> num_deque = generateRandomNumbers(deque_size);
  int mid_index = deque_size / 2; 
  // checkRandomDeque(num_deque);

  std::deque<uint64_t> copy_list = num_deque;
  auto copy_start = std::chrono::high_resolution_clock::now();
    list_raw::bs(num_deque[mid_index], copy_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  std::deque<uint64_t> addr_list = num_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    list_addr::bs(num_deque[mid_index], addr_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Use & time: " << addr_seconds << " s "<<endl;

  std::deque<uint64_t> all_list = num_deque;
  auto all_start = std::chrono::high_resolution_clock::now();
    list_recu::bs(num_deque[mid_index], all_list);
  auto all_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> all_elapsed = all_end - all_start;  
  // 将 duration 转换为秒  
  double all_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(all_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Add recu time: " << all_seconds << " s "<<endl;


  std::deque<uint64_t> move_list = num_deque;
  auto move_start = std::chrono::high_resolution_clock::now();
    list_recu::bs(num_deque[mid_index], std::move(move_list));
  auto move_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> move_elapsed = move_end - move_start;  
  // 将 duration 转换为秒  
  double move_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(move_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Use move time: " << move_seconds << " s "<<endl;

  // print_list(copy_list);
  // print_list(addr_list);
  // print_list(all_list);
  // print_list(move_list);
}

void
TestOther::test_fib(uint64_t num)
{
  auto copy_start = std::chrono::high_resolution_clock::now();
    uint64_t copy_res = list_raw::fib(num);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  auto addr_start = std::chrono::high_resolution_clock::now();
    uint64_t  addr_res = list_addr::fib(num);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Use & time: " << addr_seconds << " s "<<endl;

  auto all_start = std::chrono::high_resolution_clock::now();
    uint64_t all_res = list_recu::fib(num);
  auto all_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> all_elapsed = all_end - all_start;  
  // 将 duration 转换为秒  
  double all_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(all_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Add recu time: " << all_seconds << " s "<<endl;

  cout<<"Res: "<<copy_res<<" "<<addr_res<<" "<<all_res<<endl;

}






