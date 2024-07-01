#include <chrono> //用于获取程序段运行的时间
#include <iomanip> // 用于 setprecision 和 fixed，获取精确的时间而不是科学计数法
#include <iostream>
#include <string>
#include <random>
#include <type_traits> //获取引用指向的地址

#include "rule_type.hpp"


std::deque<std::uint64_t>
RuleList::receive_deque(std::deque<std::uint64_t> exam)
{
  return exam;
}

std::deque<std::uint64_t> 
RuleList::generateRandomNumbers(int count, int deque_max) {
    std::deque<std::uint64_t> randomNumbers;
    // randomNumbers.reserve(count); // 预分配空间以避免多次分配和重新分配

    // 定义随机数生成器
    std::random_device rd;
    std::mt19937 gen(rd());
    
    // 定义随机数分布范围，这里使用均匀分布
    std::uniform_int_distribution<> dis(1, deque_max); // 生成1到n之间的随机数

    // 生成随机数并添加到向量中
    for (int i = 0; i < count; ++i) {
        randomNumbers.push_back(dis(gen));
    }

    return randomNumbers;
}

void
RuleList::checkRandomDeque(const std::deque<std::uint64_t> &num_deque)
{
    cout<<"Size: "<<num_deque.size()<<endl;
    for(size_t i=0; i<num_deque.size();++i){
        if(i%100 == 0){cout <<endl;}
        cout<<num_deque[i]<<" ";
    }
    cout<<endl;
}

template<typename T1>
void
RuleList::print_list(const deque<T1> &num_deque)
{
    for(auto num : num_deque){
        cout<<num<<" ";
    }
    cout<<endl;
}

void
RuleList::test_array(int deque_size){
    std::deque<std::uint64_t> one_deque = {2,9,11,23,44};
    std::deque<std::uint64_t> two_deque = {99,89,72,77,81};

    one_deque = rule_recu::AddListHead(uint64_t(3), one_deque);
    print_list(one_deque);
    one_deque = rule_recu::AddListTail(uint64_t(7), one_deque);
    print_list(one_deque);
    one_deque = rule_recu::AddListI(uint64_t(2), uint64_t(1), one_deque);
    print_list(one_deque);
    one_deque = rule_recu::DelListHead(one_deque);
    print_list(one_deque);
    one_deque = rule_recu::DelListTail(one_deque);
    print_list(one_deque);
    one_deque = rule_recu::DelListI(3, one_deque);
    print_list(one_deque);
    cout<<endl;

    cout<<rule_recu::SearchList(uint64_t(45), one_deque)<<endl;
    one_deque = rule_recu::Modify1(uint64_t(11), uint64_t(12), one_deque);
    print_list(one_deque);
    one_deque = rule_recu::Modify2(uint64_t(3), uint64_t(50), one_deque);
    print_list(one_deque);
    one_deque = rule_recu::Reverse2(one_deque);
    print_list(one_deque);
    one_deque = rule_recu::Reverse(one_deque);
    print_list(one_deque);
    std::deque<std::uint64_t> temp_deque = rule_recu::app(one_deque, two_deque);
    print_list(temp_deque);
    cout<<endl;

    temp_deque = rule_recu::MergeSort(temp_deque);
    print_list(temp_deque);
    temp_deque = rule_recu::Insert(uint64_t(56), temp_deque);
    print_list(temp_deque);
    one_deque = rule_recu::MergeSort(one_deque);
    two_deque = rule_recu::MergeSort(two_deque);
    temp_deque = rule_recu::InsertSortPart(two_deque, one_deque);
    print_list(temp_deque);
}

void
RuleList::test_deque_move(int deque_size)
{
   std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size, deque_max);
  // checkRandomDeque(num_deque);

  std::deque<std::uint64_t> copy_list;
  auto copy_start = std::chrono::high_resolution_clock::now();
    copy_list = num_deque;
    // copy_list = receive_deque(copy_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;


  std::deque<std::uint64_t> recu_list;
  auto recu_start = std::chrono::high_resolution_clock::now();
    recu_list = std::move(num_deque);
    // recu_list = receive_deque(std::move(recu_list));
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Use move time: " << recu_seconds << " s "<<endl;

}

void
RuleList::test_AddListHead(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size, deque_max);
  // checkRandomDeque(num_deque);
  std::uint64_t end_num = num_deque.back();
  num_deque.pop_back();

  std::deque<std::uint64_t> copy_list = num_deque;
  auto copy_start = std::chrono::high_resolution_clock::now();
    copy_list = rule_raw::AddListHead(end_num, copy_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  std::deque<std::uint64_t> addr_list = num_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    addr_list = rule_addr::AddListHead(end_num, addr_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  std::deque<std::uint64_t> recu_list = num_deque;
  auto recu_start = std::chrono::high_resolution_clock::now();
    recu_list = rule_recu::AddListHead(end_num, recu_list);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

  std::deque<std::uint64_t> hand_list = num_deque;
  auto hand_start = std::chrono::high_resolution_clock::now();
    hand_list = rule_hand::AddListHead(end_num, hand_list);
  auto hand_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // 将 duration 转换为秒  
  double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_testModel() && theConfig.get_data()){
    print_list(copy_list);
    print_list(addr_list);
    print_list(recu_list);
    print_list(hand_list);
  }
}

void
RuleList::test_AddListTail(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size, deque_max);
  // checkRandomDeque(num_deque);
  std::uint64_t end_num = num_deque.back();
  num_deque.pop_back();

  std::deque<std::uint64_t> copy_list = num_deque;
  auto copy_start = std::chrono::high_resolution_clock::now();
    copy_list = rule_raw::AddListTail(end_num, copy_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  std::deque<std::uint64_t> addr_list = num_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    addr_list = rule_addr::AddListTail(end_num, addr_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  std::deque<std::uint64_t> recu_list = num_deque;
  auto recu_start = std::chrono::high_resolution_clock::now();
    recu_list = rule_recu::AddListTail(end_num, recu_list);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

  std::deque<std::uint64_t> hand_list = num_deque;
  auto hand_start = std::chrono::high_resolution_clock::now();
    hand_list = rule_hand::AddListTail(end_num, hand_list);
  auto hand_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // 将 duration 转换为秒  
  double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_testModel() && theConfig.get_data()){
    print_list(copy_list);
    print_list(addr_list);
    print_list(recu_list);
    print_list(hand_list);
  }
}

void
RuleList::test_AddListI(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size, deque_max);
  uint64_t mid_index = deque_size / 2;
  uint64_t end_num = num_deque.back();
  num_deque.pop_back();
  // checkRandomDeque(num_deque);

  std::deque<std::uint64_t> copy_list = num_deque;
  auto copy_start = std::chrono::high_resolution_clock::now();
    copy_list = rule_raw::AddListI(mid_index, end_num, copy_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  std::deque<std::uint64_t> addr_list = num_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    addr_list = rule_addr::AddListI(mid_index, end_num, addr_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  std::deque<std::uint64_t> recu_list = num_deque;
  auto recu_start = std::chrono::high_resolution_clock::now();
    recu_list = rule_recu::AddListI(mid_index, end_num, recu_list);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

  std::deque<std::uint64_t> hand_list = num_deque;
  auto hand_start = std::chrono::high_resolution_clock::now();
    hand_list = rule_hand::AddListI(mid_index, end_num, hand_list);
  auto hand_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // 将 duration 转换为秒  
  double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_testModel() && theConfig.get_data()){
    print_list(copy_list);
    print_list(addr_list);
    print_list(hand_list);
    print_list(recu_list);
  }
}

void
RuleList::test_DelListHead(int deque_size)
{

  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size, deque_max);
  // checkRandomDeque(num_deque);

  std::deque<std::uint64_t> copy_list = num_deque;
  auto copy_start = std::chrono::high_resolution_clock::now();
    copy_list = rule_raw::DelListHead(copy_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  std::deque<std::uint64_t> addr_list = num_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    addr_list = rule_addr::DelListHead(addr_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  std::deque<std::uint64_t> recu_list = num_deque;
  auto recu_start = std::chrono::high_resolution_clock::now();
    recu_list = rule_recu::DelListHead(recu_list);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

  std::deque<std::uint64_t> hand_list = num_deque;
  auto hand_start = std::chrono::high_resolution_clock::now();
    hand_list = rule_hand::DelListHead(hand_list);
  auto hand_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // 将 duration 转换为秒  
  double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_testModel() && theConfig.get_data()){
    print_list(copy_list);
    print_list(addr_list);
    print_list(recu_list);
    print_list(hand_list);
  }
}

void
RuleList::test_DelListTail(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size, deque_max);
  // checkRandomDeque(num_deque);

  std::deque<std::uint64_t> copy_list = num_deque;
  auto copy_start = std::chrono::high_resolution_clock::now();
    copy_list = rule_raw::DelListTail(copy_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  std::deque<std::uint64_t> addr_list = num_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    addr_list = rule_addr::DelListTail(addr_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  std::deque<std::uint64_t> recu_list = num_deque;
  auto recu_start = std::chrono::high_resolution_clock::now();
    recu_list = rule_recu::DelListTail(recu_list);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

  std::deque<std::uint64_t> hand_list = num_deque;
  auto hand_start = std::chrono::high_resolution_clock::now();
    hand_list = rule_hand::DelListTail(hand_list);
  auto hand_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // 将 duration 转换为秒  
  double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_testModel() && theConfig.get_data()){
    print_list(copy_list);
    print_list(addr_list);
    print_list(recu_list);
    print_list(hand_list);
  }
}

void
RuleList::test_DelListI(int deque_size)
{

  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size, deque_max);
  uint64_t mid_index = deque_size / 2;
  // checkRandomDeque(num_deque);

  std::deque<std::uint64_t> copy_list = num_deque;
  auto copy_start = std::chrono::high_resolution_clock::now();
    copy_list = rule_raw::DelListI(mid_index, copy_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  std::deque<std::uint64_t> addr_list = num_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    addr_list = rule_addr::DelListI(mid_index, addr_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  std::deque<std::uint64_t> recu_list = num_deque;
  auto recu_start = std::chrono::high_resolution_clock::now();
    recu_list = rule_recu::DelListI(mid_index, recu_list);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

  std::deque<std::uint64_t> hand_list = num_deque;
  auto hand_start = std::chrono::high_resolution_clock::now();
    hand_list = rule_hand::DelListI(mid_index, hand_list);
  auto hand_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // 将 duration 转换为秒  
  double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_testModel() && theConfig.get_data()){
    print_list(copy_list);
    print_list(addr_list);
    print_list(hand_list);
    print_list(recu_list);
  }
}

void
RuleList::test_change(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size, deque_max);
  uint64_t mid_index = deque_size / 2; 
  // checkRandomDeque(num_deque);

  std::deque<std::uint64_t> copy_list = num_deque;
  auto copy_start = std::chrono::high_resolution_clock::now();
    copy_list = rule_raw::Modify2(mid_index, uint64_t(0), copy_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  std::deque<std::uint64_t> addr_list = num_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    addr_list = rule_addr::Modify2(mid_index, uint64_t(0), addr_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  std::deque<std::uint64_t> recu_list = num_deque;
  auto recu_start = std::chrono::high_resolution_clock::now();
    recu_list = rule_recu::Modify2(mid_index, uint64_t(0), recu_list);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

  std::deque<std::uint64_t> hand_list = num_deque;
  auto hand_start = std::chrono::high_resolution_clock::now();
    hand_list = rule_hand::Modify2(mid_index, uint64_t(0), hand_list);
  auto hand_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // 将 duration 转换为秒  
  double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_testModel() && theConfig.get_data()){
    print_list(copy_list);
    print_list(addr_list);
    print_list(hand_list);
    print_list(recu_list);
  }
}

void
RuleList::test_search(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size, deque_max);
  size_t mid_index = deque_size / 2;
  // checkRandomDeque(num_deque);

  std::deque<std::uint64_t> copy_list = num_deque;
  auto copy_start = std::chrono::high_resolution_clock::now();
    rule_raw::SearchList(num_deque[mid_index], copy_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  std::deque<std::uint64_t> addr_list = num_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    rule_addr::SearchList(num_deque[mid_index], addr_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  std::deque<std::uint64_t> recu_list = num_deque;
  auto recu_start = std::chrono::high_resolution_clock::now();
    rule_recu::SearchList(num_deque[mid_index], std::move(recu_list));
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

  std::deque<std::uint64_t> hand_list = num_deque;
  auto hand_start = std::chrono::high_resolution_clock::now();
    rule_hand::SearchList(num_deque[mid_index], hand_list);
  auto hand_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // 将 duration 转换为秒  
  double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_testModel() && theConfig.get_data()){
    print_list(copy_list);
    print_list(addr_list);
    print_list(recu_list);
    print_list(hand_list);
  }
}

void
RuleList::test_app(int deque_size)
{
   std::deque<std::uint64_t> num_deque_one = generateRandomNumbers(deque_size/2, deque_max);
   std::deque<std::uint64_t> num_deque_two = generateRandomNumbers(deque_size/2, deque_max);
  // checkRandomDeque(num_deque);

  std::deque<std::uint64_t> copy_rule_one = num_deque_one;
  std::deque<std::uint64_t> copy_rule_two = num_deque_two;
  auto copy_start = std::chrono::high_resolution_clock::now();
    std::deque<std::uint64_t> copy_list = rule_raw::app(copy_rule_one, copy_rule_two);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  std::deque<std::uint64_t> addr_rule_one = num_deque_one;
  std::deque<std::uint64_t> addr_rule_two = num_deque_two;
  auto addr_start = std::chrono::high_resolution_clock::now();
    std::deque<std::uint64_t> addr_list = rule_addr::app(addr_rule_one, addr_rule_two);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  std::deque<std::uint64_t> recu_rule_one = num_deque_one;
  std::deque<std::uint64_t> recu_rule_two = num_deque_two;
  auto recu_start = std::chrono::high_resolution_clock::now();
    std::deque<std::uint64_t> recu_list = rule_recu::app(std::move(recu_rule_one), std::move(recu_rule_two));
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

  std::deque<std::uint64_t> hand_rule_one = num_deque_one;
  std::deque<std::uint64_t> hand_rule_two = num_deque_two;
  auto hand_start = std::chrono::high_resolution_clock::now();
    std::deque<std::uint64_t> hand_list = rule_hand::app(hand_rule_one, hand_rule_two);
  auto hand_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // 将 duration 转换为秒  
  double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_testModel() && theConfig.get_data()){
    print_list(copy_list);
    print_list(addr_list);
    print_list(hand_list);
    print_list(recu_list);
  }
}

void
RuleList::test_reverse(int deque_size)
{
   std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size, deque_max);
  // checkRandomDeque(num_deque);

  std::deque<std::uint64_t> copy_list = num_deque;
  auto copy_start = std::chrono::high_resolution_clock::now();
    copy_list = rule_raw::Reverse(copy_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  std::deque<std::uint64_t> addr_list = num_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    addr_list = rule_addr::Reverse(addr_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  std::deque<std::uint64_t> recu_list = num_deque;
  auto recu_start = std::chrono::high_resolution_clock::now();
    recu_list = rule_recu::Reverse(std::move(recu_list));
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

  std::deque<std::uint64_t> hand_list = num_deque;
  auto hand_start = std::chrono::high_resolution_clock::now();
    hand_list = rule_hand::Reverse(hand_list);
  auto hand_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // 将 duration 转换为秒  
  double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_testModel() && theConfig.get_data()){
    print_list(num_deque);
    print_list(copy_list);
    print_list(addr_list);
    print_list(recu_list);
    print_list(hand_list);
  }
}

void
RuleList::test_mergeSort(int deque_size)
{
   std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size, deque_max);
  // checkRandomDeque(num_deque);

  std::deque<std::uint64_t> copy_list;
  auto copy_start = std::chrono::high_resolution_clock::now();
    copy_list = rule_raw::MergeSort(num_deque);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  std::deque<std::uint64_t> addr_list;
  auto addr_start = std::chrono::high_resolution_clock::now();
    addr_list = rule_addr::MergeSort(num_deque);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  std::deque<std::uint64_t> recu_list;
  auto recu_start = std::chrono::high_resolution_clock::now();
    recu_list = rule_recu::MergeSort(num_deque);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** recu time: " << recu_seconds << " s "<<endl;


  std::deque<std::uint64_t> hand_list;
  auto hand_start = std::chrono::high_resolution_clock::now();
    hand_list = rule_hand::MergeSort(num_deque);
  auto hand_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // 将 duration 转换为秒  
  double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** recu time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_testModel() && theConfig.get_data()){
    print_list(copy_list);
    print_list(addr_list);
    print_list(recu_list);
    print_list(hand_list);
  }
}

void
RuleList::test_bs(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size, deque_max);
  size_t mid_index = deque_size / 2;
  // checkRandomDeque(num_deque);

  std::deque<std::uint64_t> copy_list = num_deque;
  auto copy_start = std::chrono::high_resolution_clock::now();
    rule_raw::bs(num_deque[mid_index], copy_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  std::deque<std::uint64_t> addr_list = num_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    rule_addr::bs(num_deque[mid_index], addr_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  std::deque<std::uint64_t> recu_list = num_deque;
  auto recu_start = std::chrono::high_resolution_clock::now();
    rule_recu::bs(num_deque[mid_index], std::move(recu_list));
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

  std::deque<std::uint64_t> hand_list = num_deque;
  auto hand_start = std::chrono::high_resolution_clock::now();
    rule_hand::bs(num_deque[mid_index], hand_list);
  auto hand_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // 将 duration 转换为秒  
  double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  // print_list(copy_list);
  // print_list(addr_list);
  // print_list(recu_list);
  // print_list(hand_list);

}


void
RuleList::test_fib()
{
  for(uint64_t i=2; i<20; i++){
    cout<<i<<endl;
    auto copy_start = std::chrono::high_resolution_clock::now();
      rule_raw::fib(i);
    auto copy_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
    // 将 duration 转换为秒  
    double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

    auto addr_start = std::chrono::high_resolution_clock::now();
      rule_addr::fib(i);
    auto addr_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
    // 将 duration 转换为秒  
    double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

    auto recu_start = std::chrono::high_resolution_clock::now();
      rule_recu::fib(i);
    auto recu_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
    // 将 duration 转换为秒  
    double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

    auto hand_start = std::chrono::high_resolution_clock::now();
      rule_hand::fib(i);
    auto hand_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
    // 将 duration 转换为秒  
    double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** hand time: " << hand_seconds << " s "<<endl;
    cout<<endl;
  }

}
