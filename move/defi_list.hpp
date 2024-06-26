#pragma once

#include <chrono> //用于获取程序段运行的时间
#include <iomanip> // 用于 setprecision 和 fixed，获取精确的时间而不是科学计数法
#include <iostream>
#include <string>
#include <random>
#include <deque>
#include <type_traits> //获取引用指向的地址

#include "defi/slist.hpp"

class DefiList{

  bool copy;
  bool linklist;
  int float_size = 12;
  
  void print_list(const slist<snat> &);
  std::deque<std::uint64_t> receive_deque(std::deque<std::uint64_t>);

  std::deque<std::uint64_t> generateRandomNumbers(int);
  void checkRandomDeque(const std::deque<std::uint64_t>&);


public:
  DefiList(){
      copy = false;
      linklist = false;
  }

  void test_array(int);
  void test_deque_move();

  void test_AddListHead(int);
  void test_AddListTail(int);
  void test_AddListI(int);
  void test_DelListHead(int);
  void test_DelListTail(int);
  void test_DelListI(int);
  void test_change(int);
  void test_search(int);

  void test_app(int);
  void test_reverse(int);

};


void DefiList::print_list(const slist<snat> &argu){
  if(!argu.is_sNil()){
    cout<<slist_recu::natofsnat(argu.as_sCons().p1())<<" ";
    print_list(argu.as_sCons().p2());
  }
}
std::deque<std::uint64_t>
DefiList::receive_deque(std::deque<std::uint64_t> exam)
{
  return exam;
}

std::deque<std::uint64_t> 
DefiList::generateRandomNumbers(int count) {
    std::deque<std::uint64_t> randomNumbers;
    // randomNumbers.reserve(count); // 预分配空间以避免多次分配和重新分配

    // 定义随机数生成器
    std::random_device rd;
    std::mt19937 gen(rd());
    
    // 定义随机数分布范围，这里使用均匀分布
    std::uniform_int_distribution<> dis(1, count); // 生成1到n之间的随机数

    // 生成随机数并添加到向量中
    for (int i = 0; i < count; ++i) {
        randomNumbers.push_back(std::uint64_t(dis(gen)));
    }

    return randomNumbers;
}
void
DefiList::checkRandomDeque(const std::deque<std::uint64_t> &num_deque)
{
    cout<<"Size: "<<num_deque.size()<<endl;
    for(int i=0; i<num_deque.size();++i){
        if(i%100 == 0){cout <<endl;}
        cout<<num_deque[i]<<" ";
    }
    cout<<endl;
}

void
DefiList::test_array(int deque_size){

  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  for(int i=0; i<num_deque.size();i++){
    cout<<num_deque[i]<<" ";
  }
  cout<<endl;
  for(int i=0; i<num_deque.size();i++){
    auto temp = slist_raw::snatofnat(num_deque[i]);
    auto num = slist_raw::natofsnat(temp);
    cout<<num<<" ";
  }
  cout<<endl;

  std::deque<int> one_nums = {2,9,11,23,44};
  std::deque<int> two_nums = {99,89,72,77,81};
  slist<snat> one_deque = slist<snat>::sNil();
  slist<snat> two_deque = slist<snat>::sNil(); 
  for(int i=0;i<one_nums.size();i++){
    one_deque = slist_recu::AddListHead(slist_recu::snatofnat(one_nums[i]),one_deque);
    two_deque = slist_recu::AddListHead(slist_recu::snatofnat(two_nums[i]),two_deque);
  }

  one_deque = slist_recu::AddListHead(slist_recu::snatofnat(3), one_deque);
  print_list(one_deque);
  one_deque = slist_recu::AddListTail(slist_recu::snatofnat(7), one_deque);
  print_list(one_deque);
  one_deque = slist_recu::AddListI(slist_recu::snatofnat(2), slist_recu::snatofnat(1), one_deque);
  print_list(one_deque);
  one_deque = slist_recu::DelListHead(one_deque);
  print_list(one_deque);
  one_deque = slist_recu::DelListTail(one_deque);
  print_list(one_deque);
  one_deque = slist_recu::DelListI(slist_recu::snatofnat(3), one_deque);
  print_list(one_deque);
  cout<<endl;

  // cout<<slist_recu::SearchList(45, one_deque)<<endl;
  // one_deque = slist_recu::Modify1(11, 12, one_deque);
  // print_list(one_deque);
  // one_deque = slist_recu::Modify2(3, 50, one_deque);
  // print_list(one_deque);
  // one_deque = slist_recu::Reverse2(one_deque);
  // print_list(one_deque);
  // one_deque = slist_recu::Reverse(one_deque);
  // print_list(one_deque);
  // std::deque<int> temp_deque = slist_recu::app(one_deque, two_deque);
  // print_list(temp_deque);
  // cout<<endl;

  // temp_deque = slist_recu::MergeSort(temp_deque);
  // print_list(temp_deque);
  // temp_deque = slist_recu::Insert(56, temp_deque);
  // print_list(temp_deque);
  // one_deque = slist_recu::MergeSort(one_deque);
  // two_deque = slist_recu::MergeSort(two_deque);
  // temp_deque = slist_recu::InsertSortPart(two_deque, one_deque);
  // print_list(temp_deque);
}

// void
// DefiList::test_deque_move()
// {
//    std::deque<int> num_deque = generateRandomNumbers(1000000);
//   // checkRandomDeque(num_deque);

//   std::deque<int> copy_list = num_deque;
//   auto copy_start = std::chrono::high_resolution_clock::now();
//   copy_list = receive_deque(copy_list);
//   auto copy_end = std::chrono::high_resolution_clock::now();  
//   std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
//   // 将 duration 转换为秒  
//   double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
//   // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//   std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//   std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;


//   std::deque<int> move_list = num_deque;
//   auto move_start = std::chrono::high_resolution_clock::now();
//   move_list = receive_deque(std::move(move_list));
//   auto move_end = std::chrono::high_resolution_clock::now();  
//   std::chrono::duration<double> move_elapsed = move_end - move_start;  
//   // 将 duration 转换为秒  
//   double move_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(move_elapsed).count();  
//   // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//   std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//   std::cout << "*** Use move time: " << move_seconds << " s "<<endl;

// }

// void
// DefiList::test_AddListHead(int deque_size)
// {
//   std::deque<int> num_deque = generateRandomNumbers(deque_size);
//   // checkRandomDeque(num_deque);
//   int end_num = num_deque.back();
//   num_deque.pop_back();

//   std::deque<int> copy_list = num_deque;
//   auto copy_start = std::chrono::high_resolution_clock::now();
//     copy_list = slist_raw::AddListHead(end_num, copy_list);
//   auto copy_end = std::chrono::high_resolution_clock::now();  
//   std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
//   // 将 duration 转换为秒  
//   double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
//   // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//   std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//   std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;
//   // print_list(copy_list);


//   std::deque<int> move_list = num_deque;
//   auto move_start = std::chrono::high_resolution_clock::now();
//     move_list = slist_recu::AddListHead(end_num, move_list);
//   auto move_end = std::chrono::high_resolution_clock::now();  
//   std::chrono::duration<double> move_elapsed = move_end - move_start;  
//   // 将 duration 转换为秒  
//   double move_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(move_elapsed).count();  
//   // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//   std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//   std::cout << "*** move time: " << move_seconds << " s "<<endl;
//   // print_tree(move_tree);
// }
// void
// DefiList::test_AddListTail(int deque_size)
// {
//    std::deque<int> num_deque = generateRandomNumbers(deque_size);
//   // checkRandomDeque(num_deque);
//   int end_num = num_deque.back();
//   num_deque.pop_back();

//   std::deque<int> copy_list = num_deque;
//   auto copy_start = std::chrono::high_resolution_clock::now();
//     copy_list = slist_raw::AddListTail(end_num, copy_list);
//   auto copy_end = std::chrono::high_resolution_clock::now();  
//   std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
//   // 将 duration 转换为秒  
//   double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
//   // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//   std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//   std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;
//   // print_list(copy_list);


//   std::deque<int> addr_list = num_deque;
//   auto addr_start = std::chrono::high_resolution_clock::now();
//     addr_list = slist_addr::AddListTail(end_num, addr_list);
//   auto addr_end = std::chrono::high_resolution_clock::now();  
//   std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
//   // 将 duration 转换为秒  
//   double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
//   // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//   std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//   std::cout << "*** addr time: " << addr_seconds << " s "<<endl;
//   // print_list(addr_list);


//   std::deque<int> all_list = num_deque;
//   auto all_start = std::chrono::high_resolution_clock::now();
//     all_list = slist_recu::AddListTail(end_num, all_list);
//   auto all_end = std::chrono::high_resolution_clock::now();  
//   std::chrono::duration<double> all_elapsed = all_end - all_start;  
//   // 将 duration 转换为秒  
//   double all_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(all_elapsed).count();  
//   // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//   std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//   std::cout << "*** recu time: " << all_seconds << " s "<<endl;
//   // print_list(all_list);


//   std::deque<int> move_list = num_deque;
//   auto move_start = std::chrono::high_resolution_clock::now();
//     move_list = slist_recu::AddListTail(end_num, std::move(move_list));
//   auto move_end = std::chrono::high_resolution_clock::now();  
//   std::chrono::duration<double> move_elapsed = move_end - move_start;  
//   // 将 duration 转换为秒  
//   double move_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(move_elapsed).count();  
//   // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//   std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//   std::cout << "*** move time: " << move_seconds << " s "<<endl;
//   // print_list(move_list);

// }
// void
// DefiList::test_AddListI(int deque_size)
// {
//   std::deque<int> num_deque = generateRandomNumbers(deque_size);
//   int mid_index = deque_size / 2;
//   int end_num = num_deque.back();
//   num_deque.pop_back();
//   // checkRandomDeque(num_deque);

//   std::deque<int> copy_list = num_deque;
//   auto copy_start = std::chrono::high_resolution_clock::now();
//     copy_list = slist_raw::AddListI(mid_index, end_num, copy_list);
//   auto copy_end = std::chrono::high_resolution_clock::now();  
//   std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
//   // 将 duration 转换为秒  
//   double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
//   // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//   std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//   std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;
//   // print_list(copy_list);


//   std::deque<int> addr_list = num_deque;
//   auto addr_start = std::chrono::high_resolution_clock::now();
//     addr_list = slist_addr::AddListI(mid_index, end_num, addr_list);
//   auto addr_end = std::chrono::high_resolution_clock::now();  
//   std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
//   // 将 duration 转换为秒  
//   double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
//   // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//   std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//   std::cout << "*** addr time: " << addr_seconds << " s "<<endl;
//   // print_list(addr_list);


//   std::deque<int> all_list = num_deque;
//   auto all_start = std::chrono::high_resolution_clock::now();
//     all_list = slist_recu::AddListI(mid_index, end_num, all_list);
//   auto all_end = std::chrono::high_resolution_clock::now();  
//   std::chrono::duration<double> all_elapsed = all_end - all_start;  
//   // 将 duration 转换为秒  
//   double all_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(all_elapsed).count();  
//   // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//   std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//   std::cout << "*** recu time: " << all_seconds << " s "<<endl;
//   // print_list(all_list);


//   std::deque<int> move_list = num_deque;
//   auto move_start = std::chrono::high_resolution_clock::now();
//     move_list = slist_recu::AddListI(mid_index, end_num, std::move(move_list));
//   auto move_end = std::chrono::high_resolution_clock::now();  
//   std::chrono::duration<double> move_elapsed = move_end - move_start;  
//   // 将 duration 转换为秒  
//   double move_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(move_elapsed).count();  
//   // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//   std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//   std::cout << "*** move time: " << move_seconds << " s "<<endl;
//   // print_list(move_list);

// }
// void
// DefiList::test_DelListHead(int deque_size)
// {
//   std::deque<int> num_deque = generateRandomNumbers(deque_size);
//   // checkRandomDeque(num_deque);

//   std::deque<int> copy_list = num_deque;
//   auto copy_start = std::chrono::high_resolution_clock::now();
//     copy_list = slist_raw::DelListHead(copy_list);
//   auto copy_end = std::chrono::high_resolution_clock::now();  
//   std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
//   // 将 duration 转换为秒  
//   double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
//   // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//   std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//   std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;
//   // print_list(copy_list);


//   std::deque<int> move_list = num_deque;
//   auto move_start = std::chrono::high_resolution_clock::now();
//     move_list = slist_recu::DelListHead(move_list);
//   auto move_end = std::chrono::high_resolution_clock::now();  
//   std::chrono::duration<double> move_elapsed = move_end - move_start;  
//   // 将 duration 转换为秒  
//   double move_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(move_elapsed).count();  
//   // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//   std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//   std::cout << "*** move time: " << move_seconds << " s "<<endl;
//   // print_list(move_list);

// }
// void
// DefiList::test_DelListTail(int deque_size)
// {
//    std::deque<int> num_deque = generateRandomNumbers(deque_size);
//   // checkRandomDeque(num_deque);

//   std::deque<int> copy_list = num_deque;
//   auto copy_start = std::chrono::high_resolution_clock::now();
//     copy_list = slist_raw::DelListTail(copy_list);
//   auto copy_end = std::chrono::high_resolution_clock::now();  
//   std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
//   // 将 duration 转换为秒  
//   double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
//   // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//   std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//   std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;
//   // print_list(copy_list);


//   std::deque<int> addr_list = num_deque;
//   auto addr_start = std::chrono::high_resolution_clock::now();
//     addr_list = slist_addr::DelListTail(addr_list);
//   auto addr_end = std::chrono::high_resolution_clock::now();  
//   std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
//   // 将 duration 转换为秒  
//   double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
//   // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//   std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//   std::cout << "*** addr time: " << addr_seconds << " s "<<endl;
//   // print_list(addr_list);


//   std::deque<int> all_list = num_deque;
//   auto all_start = std::chrono::high_resolution_clock::now();
//     all_list = slist_recu::DelListTail(all_list);
//   auto all_end = std::chrono::high_resolution_clock::now();  
//   std::chrono::duration<double> all_elapsed = all_end - all_start;  
//   // 将 duration 转换为秒  
//   double all_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(all_elapsed).count();  
//   // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//   std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//   std::cout << "*** recu time: " << all_seconds << " s "<<endl;
//   // print_list(all_list);


//   std::deque<int> move_list = num_deque;
//   auto move_start = std::chrono::high_resolution_clock::now();
//     move_list = slist_recu::DelListTail(std::move(move_list));
//   auto move_end = std::chrono::high_resolution_clock::now();  
//   std::chrono::duration<double> move_elapsed = move_end - move_start;  
//   // 将 duration 转换为秒  
//   double move_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(move_elapsed).count();  
//   // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//   std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//   std::cout << "*** move time: " << move_seconds << " s "<<endl;
//   // print_list(move_list);

// }
// void
// DefiList::test_DelListI(int deque_size)
// {
//   std::deque<int> num_deque = generateRandomNumbers(deque_size);
//   int mid_index = deque_size / 2; 
//   // checkRandomDeque(num_deque);

//   std::deque<int> copy_list = num_deque;
//   auto copy_start = std::chrono::high_resolution_clock::now();
//     copy_list = slist_raw::DelListI(mid_index, copy_list);
//   auto copy_end = std::chrono::high_resolution_clock::now();  
//   std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
//   // 将 duration 转换为秒  
//   double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
//   // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//   std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//   std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;


//   std::deque<int> addr_list = num_deque;
//   auto addr_start = std::chrono::high_resolution_clock::now();
//     addr_list = slist_addr::DelListI(mid_index, addr_list);
//   auto addr_end = std::chrono::high_resolution_clock::now();  
//   std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
//   // 将 duration 转换为秒  
//   double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
//   // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//   std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//   std::cout << "*** addr time: " << addr_seconds << " s "<<endl;


//   std::deque<int> all_list = num_deque;
//   auto all_start = std::chrono::high_resolution_clock::now();
//     all_list = slist_recu::DelListI(mid_index, all_list);
//   auto all_end = std::chrono::high_resolution_clock::now();  
//   std::chrono::duration<double> all_elapsed = all_end - all_start;  
//   // 将 duration 转换为秒  
//   double all_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(all_elapsed).count();  
//   // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//   std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//   std::cout << "*** recu time: " << all_seconds << " s "<<endl;


//   std::deque<int> move_list = num_deque;
//   auto move_start = std::chrono::high_resolution_clock::now();
//     move_list = slist_recu::DelListI(mid_index, std::move(move_list));
//   auto move_end = std::chrono::high_resolution_clock::now();  
//   std::chrono::duration<double> move_elapsed = move_end - move_start;  
//   // 将 duration 转换为秒  
//   double move_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(move_elapsed).count();  
//   // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//   std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//   std::cout << "*** move time: " << move_seconds << " s "<<endl;

//   // print_list(copy_list);
//   // print_list(move_list);
//   // print_list(all_list);

// }

// void
// DefiList::test_change(int deque_size)
// {
//   std::deque<int> num_deque = generateRandomNumbers(deque_size);
//   int mid_index = deque_size / 2; 
//   // checkRandomDeque(num_deque);

//   std::deque<int> copy_list = num_deque;
//   auto copy_start = std::chrono::high_resolution_clock::now();
//     copy_list = slist_raw::Modify2(mid_index, -1, copy_list);
//   auto copy_end = std::chrono::high_resolution_clock::now();  
//   std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
//   // 将 duration 转换为秒  
//   double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
//   // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//   std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//   std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

//   std::deque<int> addr_list = num_deque;
//   auto addr_start = std::chrono::high_resolution_clock::now();
//     addr_list = slist_addr::Modify2(mid_index, -1, addr_list);
//   auto addr_end = std::chrono::high_resolution_clock::now();  
//   std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
//   // 将 duration 转换为秒  
//   double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
//   // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//   std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//   std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

//   std::deque<int> all_list = num_deque;
//   auto all_start = std::chrono::high_resolution_clock::now();
//     all_list = slist_recu::Modify2(mid_index, -1, all_list);
//   auto all_end = std::chrono::high_resolution_clock::now();  
//   std::chrono::duration<double> all_elapsed = all_end - all_start;  
//   // 将 duration 转换为秒  
//   double all_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(all_elapsed).count();  
//   // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//   std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//   std::cout << "*** recu time: " << all_seconds << " s "<<endl;


//   std::deque<int> move_list = num_deque;
//   auto move_start = std::chrono::high_resolution_clock::now();
//     move_list = slist_recu::Modify2(mid_index, -1, std::move(move_list));
//   auto move_end = std::chrono::high_resolution_clock::now();  
//   std::chrono::duration<double> move_elapsed = move_end - move_start;  
//   // 将 duration 转换为秒  
//   double move_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(move_elapsed).count();  
//   // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//   std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//   std::cout << "*** move time: " << move_seconds << " s "<<endl;

//   // print_list(copy_list);
//   // print_list(addr_list);
//   // print_list(all_list);
//   // print_list(move_list);

// }
// void
// DefiList::test_search(int deque_size)
// {
//   std::deque<int> num_deque = generateRandomNumbers(deque_size);
//   int mid_index = deque_size / 2;
//   // checkRandomDeque(num_deque);

//   std::deque<int> copy_list = num_deque;
//   auto copy_start = std::chrono::high_resolution_clock::now();
//     slist_raw::SearchList(num_deque[mid_index], copy_list);
//   auto copy_end = std::chrono::high_resolution_clock::now();  
//   std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
//   // 将 duration 转换为秒  
//   double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
//   // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//   std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//   std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

//   std::deque<int> addr_list = num_deque;
//   auto addr_start = std::chrono::high_resolution_clock::now();
//     slist_addr::SearchList(num_deque[mid_index], addr_list);
//   auto addr_end = std::chrono::high_resolution_clock::now();  
//   std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
//   // 将 duration 转换为秒  
//   double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
//   // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//   std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//   std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

//   std::deque<int> all_list = num_deque;
//   auto all_start = std::chrono::high_resolution_clock::now();
//     slist_recu::SearchList(num_deque[mid_index], all_list);
//   auto all_end = std::chrono::high_resolution_clock::now();  
//   std::chrono::duration<double> all_elapsed = all_end - all_start;  
//   // 将 duration 转换为秒  
//   double all_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(all_elapsed).count();  
//   // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//   std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//   std::cout << "*** recu time: " << all_seconds << " s "<<endl;

//   std::deque<int> move_list = num_deque;
//   auto move_start = std::chrono::high_resolution_clock::now();
//     slist_recu::SearchList(num_deque[mid_index], std::move(move_list));
//   auto move_end = std::chrono::high_resolution_clock::now();  
//   std::chrono::duration<double> move_elapsed = move_end - move_start;  
//   // 将 duration 转换为秒  
//   double move_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(move_elapsed).count();  
//   // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//   std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//   std::cout << "*** move time: " << move_seconds << " s "<<endl;

//   // print_list(copy_list);
//   // print_list(addr_list);
//   // print_list(all_list);

// }
// void
// DefiList::test_app(int deque_size)
// {
//    std::deque<int> num_deque_one = generateRandomNumbers(deque_size/2);
//    std::deque<int> num_deque_two = generateRandomNumbers(deque_size/2);
//   // checkRandomDeque(num_deque);

//   std::deque<int> copy_list_one = num_deque_one;
//   std::deque<int> copy_list_two = num_deque_two;
//   auto copy_start = std::chrono::high_resolution_clock::now();
//     std::deque<int> copy_list = slist_raw::app(copy_list_one, copy_list_two);
//   auto copy_end = std::chrono::high_resolution_clock::now();  
//   std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
//   // 将 duration 转换为秒  
//   double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
//   // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//   std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//   std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;


//   std::deque<int> addr_list_one = num_deque_one;
//   std::deque<int> addr_list_two = num_deque_two;
//   auto addr_start = std::chrono::high_resolution_clock::now();
//     std::deque<int> addr_list = slist_addr::app(addr_list_one, addr_list_two);
//   auto addr_end = std::chrono::high_resolution_clock::now();  
//   std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
//   // 将 duration 转换为秒  
//   double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
//   // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//   std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//   std::cout << "*** addr time: " << addr_seconds << " s "<<endl;


//   std::deque<int> all_list_one = num_deque_one;
//   std::deque<int> all_list_two = num_deque_two;
//   auto all_start = std::chrono::high_resolution_clock::now();
//     std::deque<int> all_list = slist_recu::app(all_list_one, all_list_two);
//   auto all_end = std::chrono::high_resolution_clock::now();  
//   std::chrono::duration<double> all_elapsed = all_end - all_start;  
//   // 将 duration 转换为秒  
//   double all_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(all_elapsed).count();  
//   // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//   std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//   std::cout << "*** recu time: " << all_seconds << " s "<<endl;


//   std::deque<int> move_list_one = num_deque_one;
//   std::deque<int> move_list_two = num_deque_two;
//   auto move_start = std::chrono::high_resolution_clock::now();
//     std::deque<int> move_list = slist_recu::app(std::move(move_list_one), std::move(move_list_two));
//   auto move_end = std::chrono::high_resolution_clock::now();  
//   std::chrono::duration<double> move_elapsed = move_end - move_start;  
//   // 将 duration 转换为秒  
//   double move_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(move_elapsed).count();  
//   // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//   std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//   std::cout << "*** move time: " << move_seconds << " s "<<endl;

//   // print_list(copy_list);
//   // print_list(addr_list);
//   // print_list(all_list);
//   // print_list(move_list);
// }
// void
// DefiList::test_reverse(int deque_size)
// {
//    std::deque<int> num_deque = generateRandomNumbers(deque_size);
//   // checkRandomDeque(num_deque);

//   std::deque<int> copy_list = num_deque;
//   auto copy_start = std::chrono::high_resolution_clock::now();
//     copy_list = slist_raw::Reverse(copy_list);
//   auto copy_end = std::chrono::high_resolution_clock::now();  
//   std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
//   // 将 duration 转换为秒  
//   double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
//   // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//   std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//   std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;


//   std::deque<int> addr_list = num_deque;
//   auto addr_start = std::chrono::high_resolution_clock::now();
//     addr_list = slist_addr::Reverse(addr_list);
//   auto addr_end = std::chrono::high_resolution_clock::now();  
//   std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
//   // 将 duration 转换为秒  
//   double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
//   // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//   std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//   std::cout << "*** addr time: " << addr_seconds << " s "<<endl;


//   std::deque<int> all_list = num_deque;
//   auto all_start = std::chrono::high_resolution_clock::now();
//     all_list = slist_recu::Reverse(all_list);
//   auto all_end = std::chrono::high_resolution_clock::now();  
//   std::chrono::duration<double> all_elapsed = all_end - all_start;  
//   // 将 duration 转换为秒  
//   double all_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(all_elapsed).count();  
//   // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//   std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//   std::cout << "*** recu time: " << all_seconds << " s "<<endl;


//   std::deque<int> move_list = num_deque;
//   auto move_start = std::chrono::high_resolution_clock::now();
//     move_list = slist_recu::Reverse(std::move(move_list));
//   auto move_end = std::chrono::high_resolution_clock::now();  
//   std::chrono::duration<double> move_elapsed = move_end - move_start;  
//   // 将 duration 转换为秒  
//   double move_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(move_elapsed).count();  
//   // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//   std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//   std::cout << "*** move time: " << move_seconds << " s "<<endl;

//   // print_list(num_deque);
//   // print_list(copy_list);
//   // print_list(addr_list);
//   // print_list(all_list);
//   // print_list(move_list);

// }

