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
  int float_size = 10;
  int deque_max = 50;
  
  void print_list(const slist<snat> &);
  slist<snat> receive_deque(slist<snat>);

  std::deque<std::uint64_t> generateRandomNumbers(int, int);
  void checkRandomDeque(const std::deque<std::uint64_t>&);


public:
  DefiList(){
      copy = false;
      linklist = false;
  }

  void test_array(int);
  void test_deque_move(int);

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
slist<snat>
DefiList::receive_deque(slist<snat> exam)
{
  return exam;
}

std::deque<std::uint64_t> 
DefiList::generateRandomNumbers(int count, int max) {
    std::deque<std::uint64_t> randomNumbers;
    // randomNumbers.reserve(count); // 预分配空间以避免多次分配和重新分配

    // 定义随机数生成器
    std::random_device rd;
    std::mt19937 gen(rd());
    
    // 定义随机数分布范围，这里使用均匀分布
    std::uniform_int_distribution<> dis(1, max); // 生成1到n之间的随机数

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

  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size, deque_size);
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
  slist<snat> one_deque = slist<snat>::sNil(); 
  for(int i=0;i<one_nums.size();i++){
    one_deque = slist_recu::AddListTail(slist_recu::snatofnat(one_nums[i]),one_deque);
  }
  slist<snat> two_deque = one_deque;

  one_deque = slist_recu::AddListHead(slist_recu::snatofnat(3), one_deque);
  print_list(one_deque);  cout<<endl;
  one_deque = slist_recu::AddListTail(slist_recu::snatofnat(7), one_deque);
  print_list(one_deque);  cout<<endl;
  one_deque = slist_recu::AddListI(slist_recu::snatofnat(2), slist_recu::snatofnat(1), one_deque);
  print_list(one_deque);  cout<<endl;
  one_deque = slist_recu::DelListHead(one_deque);
  print_list(one_deque);  cout<<endl;
  one_deque = slist_recu::DelListTail(one_deque);
  print_list(one_deque);  cout<<endl;
  one_deque = slist_recu::DelListI(slist_recu::snatofnat(3), one_deque);
  print_list(one_deque);  cout<<endl;
  cout<<endl;

  cout<<slist_recu::SearchList(slist_recu::snatofnat(45), one_deque)<<endl;
  one_deque = slist_recu::Modify1(slist_recu::snatofnat(2), slist_recu::snatofnat(4), one_deque);
  print_list(one_deque);  cout<<endl;
  one_deque = slist_recu::Modify2(slist_recu::snatofnat(0), slist_recu::snatofnat(5), one_deque);
  print_list(one_deque);  cout<<endl;
  one_deque = slist_recu::Reverse(one_deque);
  print_list(one_deque);  cout<<endl;

  slist<snat> app_deque = slist_recu::app(one_deque, two_deque);
  print_list(app_deque);  cout<<endl;

}

void
DefiList::test_deque_move(int size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(size, deque_max);
  // checkRandomDeque(num_deque);
  slist<snat> one_deque = slist<snat>::sNil(); 
  for(int i=0;i<num_deque.size();i++){
    one_deque = slist_recu::AddListTail(slist_recu::snatofnat(num_deque[i]),one_deque);
  }

  auto copy_start = std::chrono::high_resolution_clock::now();
    slist<snat> copy_list = one_deque;
    // copy_list = receive_deque(copy_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;


  auto move_start = std::chrono::high_resolution_clock::now();
    slist<snat> move_list = std::move(one_deque);
    // move_list = receive_deque(std::move(move_list));
  auto move_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> move_elapsed = move_end - move_start;  
  // 将 duration 转换为秒  
  double move_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(move_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Move time: " << move_seconds << " s "<<endl;

}

void
DefiList::test_AddListHead(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size, deque_max);
  // checkRandomDeque(num_deque);
  snat end_num = slist_recu::snatofnat(num_deque.back());
  num_deque.pop_back();
  slist<snat> snat_deque = slist<snat>::sNil(); 
  for(int i=0;i<num_deque.size();i++){
    snat_deque = slist_recu::AddListTail(slist_recu::snatofnat(num_deque[i]),snat_deque);
  }

  slist<snat> copy_list = snat_deque;
  auto copy_start = std::chrono::high_resolution_clock::now();
    copy_list = slist_raw::AddListHead(end_num, copy_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  slist<snat> addr_list = snat_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    addr_list = slist_addr::AddListHead(end_num, addr_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  slist<snat> move_list = snat_deque;
  auto move_start = std::chrono::high_resolution_clock::now();
    move_list = slist_recu::AddListHead(end_num, move_list);
  auto move_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> move_elapsed = move_end - move_start;  
  // 将 duration 转换为秒  
  double move_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(move_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** move time: " << move_seconds << " s "<<endl;

  // print_list(copy_list); cout<<endl;
  // print_list(addr_list); cout<<endl;
  // print_list(move_list); cout<<endl;

}

void
DefiList::test_AddListTail(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size, deque_max);
  // checkRandomDeque(num_deque);
  snat end_num = slist_recu::snatofnat(num_deque.back());
  num_deque.pop_back();
  slist<snat> snat_deque = slist<snat>::sNil(); 
  for(int i=0;i<num_deque.size();i++){
    snat_deque = slist_recu::AddListTail(slist_recu::snatofnat(num_deque[i]),snat_deque);
  }

  slist<snat> copy_list = snat_deque;
  auto copy_start = std::chrono::high_resolution_clock::now();
    copy_list = slist_raw::AddListTail(end_num, copy_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  slist<snat> addr_list = snat_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    addr_list = slist_addr::AddListTail(end_num, addr_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl; // print_list(addr_list);

  slist<snat> move_list = snat_deque;
  auto move_start = std::chrono::high_resolution_clock::now();
    move_list = slist_recu::AddListTail(end_num, std::move(move_list));
  auto move_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> move_elapsed = move_end - move_start;  
  // 将 duration 转换为秒  
  double move_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(move_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** move time: " << move_seconds << " s "<<endl;

  slist<snat> hand_list = snat_deque;
  auto hand_start = std::chrono::high_resolution_clock::now();
    hand_list = slist_hand::AddListTail(end_num, hand_list);
  auto hand_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // 将 duration 转换为秒  
  double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  // print_list(copy_list); cout<<endl;
  // print_list(addr_list); cout<<endl;
  // print_list(move_list); cout<<endl;
  // print_list(hand_list); cout<<endl;

}

void
DefiList::test_AddListI(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size, deque_max);
  int mid_index = deque_size / 2;
  snat snat_index = slist_recu::snatofnat(mid_index);
  // checkRandomDeque(num_deque);
  snat end_num = slist_recu::snatofnat(num_deque.back());
  num_deque.pop_back();
  slist<snat> snat_deque = slist<snat>::sNil(); 
  for(int i=0;i<num_deque.size();i++){
    snat_deque = slist_recu::AddListTail(slist_recu::snatofnat(num_deque[i]),snat_deque);
  }

  slist<snat> copy_list = snat_deque;
  auto copy_start = std::chrono::high_resolution_clock::now();
    copy_list = slist_raw::AddListI(snat_index, end_num, copy_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  slist<snat> addr_list = snat_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    addr_list = slist_addr::AddListI(snat_index, end_num, addr_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  slist<snat> move_list = snat_deque;
  auto move_start = std::chrono::high_resolution_clock::now();
    move_list = slist_recu::AddListI(snat_index, end_num, move_list);
  auto move_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> move_elapsed = move_end - move_start;  
  // 将 duration 转换为秒  
  double move_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(move_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** move time: " << move_seconds << " s "<<endl;

  slist<snat> hand_list = snat_deque;
  auto hand_start = std::chrono::high_resolution_clock::now();
    hand_list = slist_hand::AddListI(snat_index, end_num, hand_list);
  auto hand_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // 将 duration 转换为秒  
  double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  // print_list(copy_list); cout<<endl;
  // print_list(addr_list); cout<<endl;
  // print_list(move_list); cout<<endl;
  // print_list(hand_list); cout<<endl;

}

void
DefiList::test_DelListHead(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size, deque_max);
  // checkRandomDeque(num_deque);
  slist<snat> snat_deque = slist<snat>::sNil(); 
  for(int i=0;i<num_deque.size();i++){
    snat_deque = slist_recu::AddListTail(slist_recu::snatofnat(num_deque[i]),snat_deque);
  }

  slist<snat> copy_list = snat_deque;
  auto copy_start = std::chrono::high_resolution_clock::now();
    copy_list = slist_raw::DelListHead(copy_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  slist<snat> addr_list = snat_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    addr_list = slist_addr::DelListHead(addr_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  slist<snat> move_list = snat_deque;
  auto move_start = std::chrono::high_resolution_clock::now();
    move_list = slist_recu::DelListHead(move_list);
  auto move_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> move_elapsed = move_end - move_start;  
  // 将 duration 转换为秒  
  double move_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(move_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** move time: " << move_seconds << " s "<<endl;

  // print_list(copy_list); cout<<endl;
  // print_list(addr_list); cout<<endl;
  // print_list(move_list); cout<<endl;

}

void
DefiList::test_DelListTail(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size, deque_max);
  // checkRandomDeque(num_deque);
  slist<snat> snat_deque = slist<snat>::sNil(); 
  for(int i=0;i<num_deque.size();i++){
    snat_deque = slist_recu::AddListTail(slist_recu::snatofnat(num_deque[i]),snat_deque);
  }

  slist<snat> copy_list = snat_deque;
  auto copy_start = std::chrono::high_resolution_clock::now();
    copy_list = slist_raw::DelListTail(copy_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  slist<snat> addr_list = snat_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    addr_list = slist_addr::DelListTail(addr_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  slist<snat> move_list = snat_deque;
  auto move_start = std::chrono::high_resolution_clock::now();
    move_list = slist_recu::DelListTail(move_list);
  auto move_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> move_elapsed = move_end - move_start;  
  // 将 duration 转换为秒  
  double move_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(move_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** move time: " << move_seconds << " s "<<endl;

  slist<snat> hand_list = snat_deque;
  auto hand_start = std::chrono::high_resolution_clock::now();
    hand_list = slist_hand::DelListTail(hand_list);
  auto hand_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // 将 duration 转换为秒  
  double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  // print_list(copy_list);
  // print_list(addr_list);
  // print_list(move_list);
  // print_list(hand_list);

}

void
DefiList::test_DelListI(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size, deque_max);
  int mid_index = deque_size / 2;
  snat snat_index = slist_recu::snatofnat(mid_index);
  // checkRandomDeque(num_deque);
  slist<snat> snat_deque = slist<snat>::sNil(); 
  for(int i=0;i<num_deque.size();i++){
    snat_deque = slist_recu::AddListTail(slist_recu::snatofnat(num_deque[i]),snat_deque);
  }

  slist<snat> copy_list = snat_deque;
  auto copy_start = std::chrono::high_resolution_clock::now();
    copy_list = slist_raw::DelListI(snat_index, copy_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  slist<snat> addr_list = snat_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    addr_list = slist_addr::DelListI(snat_index, addr_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  slist<snat> move_list = snat_deque;
  auto move_start = std::chrono::high_resolution_clock::now();
    move_list = slist_recu::DelListI(snat_index, move_list);
  auto move_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> move_elapsed = move_end - move_start;  
  // 将 duration 转换为秒  
  double move_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(move_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** move time: " << move_seconds << " s "<<endl;

  slist<snat> hand_list = snat_deque;
  auto hand_start = std::chrono::high_resolution_clock::now();
    hand_list = slist_hand::DelListI(snat_index, hand_list);
  auto hand_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // 将 duration 转换为秒  
  double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  // print_list(copy_list); cout<<endl;
  // print_list(addr_list); cout<<endl;
  // print_list(move_list); cout<<endl;
  // print_list(hand_list); cout<<endl;

}

void
DefiList::test_change(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size, deque_max);
  int mid_index = deque_size / 2;
  snat snat_index = slist_recu::snatofnat(mid_index);
  // checkRandomDeque(num_deque);
  snat end_num = slist_recu::snatofnat(num_deque.back());
  num_deque.pop_back();
  slist<snat> snat_deque = slist<snat>::sNil(); 
  for(int i=0;i<num_deque.size();i++){
    snat_deque = slist_recu::AddListTail(slist_recu::snatofnat(num_deque[i]),snat_deque);
  }

  slist<snat> copy_list = snat_deque;
  auto copy_start = std::chrono::high_resolution_clock::now();
    copy_list = slist_raw::Modify2(snat_index, end_num, copy_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  slist<snat> addr_list = snat_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    addr_list = slist_addr::Modify2(snat_index, end_num, addr_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  slist<snat> move_list = snat_deque;
  auto move_start = std::chrono::high_resolution_clock::now();
    move_list = slist_recu::Modify2(snat_index, end_num, move_list);
  auto move_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> move_elapsed = move_end - move_start;  
  // 将 duration 转换为秒  
  double move_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(move_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** move time: " << move_seconds << " s "<<endl;

  slist<snat> hand_list = snat_deque;
  auto hand_start = std::chrono::high_resolution_clock::now();
    hand_list = slist_hand::Modify2(snat_index, end_num, hand_list);
  auto hand_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // 将 duration 转换为秒  
  double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  // print_list(copy_list); cout<<endl;
  // print_list(addr_list); cout<<endl;
  // print_list(move_list); cout<<endl;
  // print_list(hand_list); cout<<endl;

}

void
DefiList::test_search(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size, deque_max);
  // checkRandomDeque(num_deque);
  snat end_num = slist_recu::snatofnat(num_deque.back());
  num_deque.pop_back();
  slist<snat> snat_deque = slist<snat>::sNil(); 
  for(int i=0;i<num_deque.size();i++){
    snat_deque = slist_recu::AddListTail(slist_recu::snatofnat(num_deque[i]),snat_deque);
  }

  slist<snat> copy_list = snat_deque;
  auto copy_start = std::chrono::high_resolution_clock::now();
    slist_raw::SearchList(end_num, copy_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  slist<snat> addr_list = snat_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    slist_addr::SearchList(end_num, addr_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  slist<snat> move_list = snat_deque;
  auto move_start = std::chrono::high_resolution_clock::now();
    slist_recu::SearchList(end_num, move_list);
  auto move_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> move_elapsed = move_end - move_start;  
  // 将 duration 转换为秒  
  double move_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(move_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** move time: " << move_seconds << " s "<<endl;

  slist<snat> hand_list = snat_deque;
  auto hand_start = std::chrono::high_resolution_clock::now();
    slist_hand::SearchList(end_num, hand_list);
  auto hand_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // 将 duration 转换为秒  
  double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  // print_list(copy_list); cout<<endl;
  // print_list(addr_list); cout<<endl;
  // print_list(move_list); cout<<endl;
  // print_list(hand_list); cout<<endl;

}

void
DefiList::test_app(int deque_size)
{
  int mid_index = deque_size / 2;
  std::deque<std::uint64_t> one_deque = generateRandomNumbers(mid_index, deque_max);
  std::deque<std::uint64_t> two_deque = generateRandomNumbers(mid_index, deque_max);
  // checkRandomDeque(num_deque);

  slist<snat> snat_deque_one = slist<snat>::sNil(); 
  slist<snat> snat_deque_two = slist<snat>::sNil(); 
  for(int i=0;i<one_deque.size();i++){
    snat_deque_one = slist_recu::AddListTail(slist_recu::snatofnat(one_deque[i]),snat_deque_one);
    snat_deque_two = slist_recu::AddListTail(slist_recu::snatofnat(two_deque[i]),snat_deque_two);
  }

  auto copy_start = std::chrono::high_resolution_clock::now();
    slist<snat> copy_list = slist_raw::app(snat_deque_one, snat_deque_two);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  auto addr_start = std::chrono::high_resolution_clock::now();
    slist<snat> addr_list = slist_addr::app(snat_deque_one, snat_deque_two);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;
  
  auto move_start = std::chrono::high_resolution_clock::now();
    slist<snat> move_list = slist_recu::app(snat_deque_one, snat_deque_two);
  auto move_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> move_elapsed = move_end - move_start;  
  // 将 duration 转换为秒  
  double move_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(move_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** move time: " << move_seconds << " s "<<endl;

  auto hand_start = std::chrono::high_resolution_clock::now();
    slist<snat> hand_list = slist_hand::app(snat_deque_one, snat_deque_two);
  auto hand_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // 将 duration 转换为秒  
  double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  // print_list(copy_list); cout<<endl;
  // print_list(addr_list); cout<<endl;
  // print_list(move_list); cout<<endl;
  // print_list(hand_list); cout<<endl;
}

void
DefiList::test_reverse(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size, deque_max);
  // checkRandomDeque(num_deque);
  slist<snat> snat_deque = slist<snat>::sNil(); 
  for(int i=0;i<num_deque.size();i++){
    snat_deque = slist_recu::AddListTail(slist_recu::snatofnat(num_deque[i]),snat_deque);
  }

  slist<snat> copy_list = snat_deque;
  auto copy_start = std::chrono::high_resolution_clock::now();
    copy_list = slist_raw::Reverse(copy_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  slist<snat> addr_list = snat_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    addr_list = slist_addr::Reverse(addr_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  slist<snat> move_list = snat_deque;
  auto move_start = std::chrono::high_resolution_clock::now();
    move_list = slist_recu::Reverse(move_list);
  auto move_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> move_elapsed = move_end - move_start;  
  // 将 duration 转换为秒  
  double move_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(move_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** move time: " << move_seconds << " s "<<endl;

  slist<snat> hand_list = snat_deque;
  auto hand_start = std::chrono::high_resolution_clock::now();
    hand_list = slist_hand::Reverse(hand_list);
  auto hand_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // 将 duration 转换为秒  
  double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  // print_list(copy_list); cout<<endl;
  // print_list(addr_list); cout<<endl;
  // print_list(move_list); cout<<endl;
  // print_list(hand_list); cout<<endl;

}

