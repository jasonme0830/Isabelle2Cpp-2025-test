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
RuleList::generateRandomNumbers(int count) {
    int deque_max = 0;
    if(theConfig.get_dequeMax()){
      deque_max = theConfig.get_dequeMax();
    }else{
      deque_max = count;
    }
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

std::list<std::uint64_t> 
RuleList::DequeToList(std::deque<uint64_t> &deques){
  std::list<std::uint64_t> randomNumbers;
  for(int num : deques){
    randomNumbers.push_back(num);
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
RuleList::print_list(const list<T1> &num_list)
{
    for(auto num : num_list){
        cout<<num<<" ";
    }
    cout<<endl;
}
template<typename T1>
void
RuleList::print_deque(const deque<T1> &num_deque)
{
    for(auto num : num_deque){
        cout<<num<<" ";
    }
    cout<<endl;
}

void
RuleList::test_AddListHead(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  // checkRandomDeque(num_deque);
  std::uint64_t end_num = num_deque.back();
  num_deque.pop_back();
  std::list<std::uint64_t> num_list = DequeToList(num_deque);

  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 

  // std::deque<std::uint64_t> copy_list = num_deque;
  // auto copy_start = std::chrono::high_resolution_clock::now();
  //   copy_list = rule_raw::AddListHead(end_num, copy_list);
  // auto copy_end = std::chrono::high_resolution_clock::now();  
  // std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // // 将 duration 转换为秒  
  // double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  // std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  // std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  auto addr_start = std::chrono::high_resolution_clock::now();
    auto res_addr = rule_addr::AddListHead(end_num, num_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  auto recu_start = std::chrono::high_resolution_clock::now();
    auto res_recu = rule_recu::AddListHead(end_num, num_deque);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

  // std::deque<std::uint64_t> hand_list = num_deque;
  // auto hand_start = std::chrono::high_resolution_clock::now();
  //   hand_list = rule_hand::AddListHead(end_num, hand_list);
  // auto hand_end = std::chrono::high_resolution_clock::now();  
  // std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // // 将 duration 转换为秒  
  // double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_data() == 0){
    print_deque(num_deque);
    print_list(num_list);
    print_list(res_addr);
    print_deque(res_recu);
  }
}

void
RuleList::test_AddListTail(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  // checkRandomDeque(num_deque);
  std::uint64_t end_num = num_deque.back();
  num_deque.pop_back();
  std::list<std::uint64_t> num_list = DequeToList(num_deque);

  // std::deque<std::uint64_t> copy_list = num_deque;
  // auto copy_start = std::chrono::high_resolution_clock::now();
  //   copy_list = rule_raw::AddListTail(end_num, copy_list);
  // auto copy_end = std::chrono::high_resolution_clock::now();  
  // std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // // 将 duration 转换为秒  
  // double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  // std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  // std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  auto addr_start = std::chrono::high_resolution_clock::now();
    auto res_addr = rule_addr::AddListTail(end_num, num_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  auto recu_start = std::chrono::high_resolution_clock::now();
    auto res_recu = rule_recu::AddListTail(end_num, num_deque);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

  // std::deque<std::uint64_t> hand_list = num_deque;
  // auto hand_start = std::chrono::high_resolution_clock::now();
  //   hand_list = rule_hand::AddListTail(end_num, hand_list);
  // auto hand_end = std::chrono::high_resolution_clock::now();  
  // std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // // 将 duration 转换为秒  
  // double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  // std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  // std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_data() == 0){
    print_deque(num_deque);
    print_list(num_list);
    print_list(res_addr);
    print_deque(res_recu);
  }
}

void
RuleList::test_AddListI(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  uint64_t mid_index = deque_size / 2;
  uint64_t end_num = num_deque.back();
  num_deque.pop_back();
  // checkRandomDeque(num_deque);
  std::list<std::uint64_t> num_list = DequeToList(num_deque);

  // std::deque<std::uint64_t> copy_list = num_deque;
  // auto copy_start = std::chrono::high_resolution_clock::now();
  //   copy_list = rule_raw::AddListI(mid_index, end_num, copy_list);
  // auto copy_end = std::chrono::high_resolution_clock::now();  
  // std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // // 将 duration 转换为秒  
  // double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  // std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  // std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  auto addr_start = std::chrono::high_resolution_clock::now();
    auto res_addr = rule_addr::AddListI(mid_index, end_num, num_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  auto recu_start = std::chrono::high_resolution_clock::now();
    auto res_recu = rule_recu::AddListI(mid_index, end_num, num_deque);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

  // std::deque<std::uint64_t> hand_list = num_deque;
  // auto hand_start = std::chrono::high_resolution_clock::now();
  //   hand_list = rule_hand::AddListI(mid_index, end_num, hand_list);
  // auto hand_end = std::chrono::high_resolution_clock::now();  
  // std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // // 将 duration 转换为秒  
  // double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  // std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  // std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_data() == 0){
    print_deque(num_deque);
    print_list(num_list);
    print_list(res_addr);
    print_deque(res_recu);
  }
}

void
RuleList::test_DelListHead(int deque_size)
{

  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  // checkRandomDeque(num_deque);
  std::list<std::uint64_t> num_list = DequeToList(num_deque);

  // std::deque<std::uint64_t> copy_list = num_deque;
  // auto copy_start = std::chrono::high_resolution_clock::now();
  //   copy_list = rule_raw::DelListHead(copy_list);
  // auto copy_end = std::chrono::high_resolution_clock::now();  
  // std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // // 将 duration 转换为秒  
  // double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  // std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  // std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  auto addr_start = std::chrono::high_resolution_clock::now();
    auto res_addr = rule_addr::DelListHead(num_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  auto recu_start = std::chrono::high_resolution_clock::now();
    auto res_recu = rule_recu::DelListHead(num_deque);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

  // std::deque<std::uint64_t> hand_list = num_deque;
  // auto hand_start = std::chrono::high_resolution_clock::now();
  //   hand_list = rule_hand::DelListHead(hand_list);
  // auto hand_end = std::chrono::high_resolution_clock::now();  
  // std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // // 将 duration 转换为秒  
  // double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  // std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  // std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_data() == 0){
    print_deque(num_deque);
    print_list(num_list);
    print_list(res_addr);
    print_deque(res_recu);
  }
}

void
RuleList::test_DelListTail(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  // checkRandomDeque(num_deque);
  std::list<std::uint64_t> num_list = DequeToList(num_deque);

  // std::deque<std::uint64_t> copy_list = num_deque;
  // auto copy_start = std::chrono::high_resolution_clock::now();
  //   copy_list = rule_raw::DelListTail(copy_list);
  // auto copy_end = std::chrono::high_resolution_clock::now();  
  // std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // // 将 duration 转换为秒  
  // double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  // std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  // std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  auto addr_start = std::chrono::high_resolution_clock::now();
    auto res_addr = rule_addr::DelListTail(num_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  auto recu_start = std::chrono::high_resolution_clock::now();
    auto res_recu = rule_recu::DelListTail(num_deque);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

  // std::deque<std::uint64_t> hand_list = num_deque;
  // auto hand_start = std::chrono::high_resolution_clock::now();
  //   hand_list = rule_hand::DelListTail(hand_list);
  // auto hand_end = std::chrono::high_resolution_clock::now();  
  // std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // // 将 duration 转换为秒  
  // double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  // std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  // std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_data() == 0){
    print_deque(num_deque);
    print_list(num_list);
    print_list(res_addr);
    print_deque(res_recu);
  }
}

void
RuleList::test_DelListI(int deque_size)
{

  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  uint64_t mid_index = deque_size / 2;
  // checkRandomDeque(num_deque);
  std::list<std::uint64_t> num_list = DequeToList(num_deque);

  // std::deque<std::uint64_t> copy_list = num_deque;
  // auto copy_start = std::chrono::high_resolution_clock::now();
  //   copy_list = rule_raw::DelListI(mid_index, copy_list);
  // auto copy_end = std::chrono::high_resolution_clock::now();  
  // std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // // 将 duration 转换为秒  
  // double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  // std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  // std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  // std::deque<std::uint64_t> auto res_addr = num_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    auto res_addr = rule_addr::DelListI(mid_index, num_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  auto recu_start = std::chrono::high_resolution_clock::now();
    auto res_recu = rule_recu::DelListI(mid_index, num_deque);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

  // std::deque<std::uint64_t> hand_list = num_deque;
  // auto hand_start = std::chrono::high_resolution_clock::now();
  //   hand_list = rule_hand::DelListI(mid_index, hand_list);
  // auto hand_end = std::chrono::high_resolution_clock::now();  
  // std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // // 将 duration 转换为秒  
  // double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  // std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  // std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_data() == 0){
    print_deque(num_deque);
    print_list(num_list);
    print_list(res_addr);
    print_deque(res_recu);
  }
}

void
RuleList::test_SearchList(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  size_t mid_index = deque_size / 2;
  // checkRandomDeque(num_deque);
  std::list<std::uint64_t> num_list = DequeToList(num_deque);

  // std::deque<std::uint64_t> copy_list = num_deque;
  // auto copy_start = std::chrono::high_resolution_clock::now();
  //   bool res_raw = rule_raw::SearchList(num_deque[mid_index], copy_list);
  // auto copy_end = std::chrono::high_resolution_clock::now();  
  // std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // // 将 duration 转换为秒  
  // double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  // std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  // std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  // std::deque<std::uint64_t> auto res_addr = num_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    bool res_addr = rule_addr::SearchList(num_deque[mid_index], num_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  auto recu_start = std::chrono::high_resolution_clock::now();
    bool res_recu = rule_recu::SearchList(num_deque[mid_index], num_deque);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

  // std::deque<std::uint64_t> hand_list = num_deque;
  // auto hand_start = std::chrono::high_resolution_clock::now();
  //   bool res_hand = rule_hand::SearchList(num_deque[mid_index], hand_list);
  // auto hand_end = std::chrono::high_resolution_clock::now();  
  // std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // // 将 duration 转换为秒  
  // double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  // std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  // std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  // cout<<res_raw<<res_addr<<res_recu<<res_hand<<endl;
  cout<<res_addr<<" "<<res_recu<<endl;
  if(theConfig.get_data() == 0){
    // print_list(copy_list);
    // print_list(num_list);
    // print_list(num_deque);
    // print_list(hand_list);
  }
}

void
RuleList::test_ModifyValue(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  uint64_t mid_index = deque_size / 2; 
  // checkRandomDeque(num_deque);
  std::list<std::uint64_t> num_list = DequeToList(num_deque);

  // std::deque<std::uint64_t> copy_list = num_deque;
  // auto copy_start = std::chrono::high_resolution_clock::now();
  //   copy_list = rule_raw::Modify1(num_deque[mid_index], uint64_t(0), copy_list);
  // auto copy_end = std::chrono::high_resolution_clock::now();  
  // std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // // 将 duration 转换为秒  
  // double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  // std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  // std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  // std::deque<std::uint64_t> auto res_addr = num_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    auto res_addr = rule_addr::ModifyValue(num_deque[mid_index], uint64_t(0), num_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  auto recu_start = std::chrono::high_resolution_clock::now();
    auto res_recu = rule_recu::ModifyValue(num_deque[mid_index], uint64_t(0), num_deque);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

  // std::deque<std::uint64_t> hand_list = num_deque;
  // auto hand_start = std::chrono::high_resolution_clock::now();
  //   hand_list = rule_hand::Modify1(num_deque[mid_index], uint64_t(0), hand_list);
  // auto hand_end = std::chrono::high_resolution_clock::now();  
  // std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // // 将 duration 转换为秒  
  // double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  // std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  // std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_data() == 0){
    print_deque(num_deque);
    print_list(num_list);
    print_list(res_addr);
    print_deque(res_recu);
  }
}

void
RuleList::test_ModifyIndex(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  uint64_t mid_index = deque_size / 2; 
  // checkRandomDeque(num_deque);
  std::list<std::uint64_t> num_list = DequeToList(num_deque);

  // std::deque<std::uint64_t> copy_list = num_deque;
  // auto copy_start = std::chrono::high_resolution_clock::now();
  //   copy_list = rule_raw::Modify2(mid_index, uint64_t(0), copy_list);
  // auto copy_end = std::chrono::high_resolution_clock::now();  
  // std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // // 将 duration 转换为秒  
  // double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  // std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  // std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  // std::deque<std::uint64_t> auto res_addr = num_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    auto res_addr = rule_addr::ModifyIndex(mid_index, uint64_t(0), num_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  auto recu_start = std::chrono::high_resolution_clock::now();
    auto res_recu = rule_recu::ModifyIndex(mid_index, uint64_t(0), num_deque);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

  // std::deque<std::uint64_t> hand_list = num_deque;
  // auto hand_start = std::chrono::high_resolution_clock::now();
  //   hand_list = rule_hand::Modify2(mid_index, uint64_t(0), hand_list);
  // auto hand_end = std::chrono::high_resolution_clock::now();  
  // std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // // 将 duration 转换为秒  
  // double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  // std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  // std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_data() == 0){
    print_deque(num_deque);
    print_list(num_list);
    print_list(res_addr);
    print_deque(res_recu);
  }
}

void
RuleList::test_App(int deque_size)
{
   std::deque<std::uint64_t> num_deque_one = generateRandomNumbers(deque_size/2);
   std::deque<std::uint64_t> num_deque_two = generateRandomNumbers(deque_size/2);
  // checkRandomDeque(num_deque);
  std::list<std::uint64_t> num_list_one = DequeToList(num_deque_one);
  std::list<std::uint64_t> num_list_two = DequeToList(num_deque_two);

  // std::deque<std::uint64_t> copy_rule_one = num_deque_one;
  // std::deque<std::uint64_t> copy_rule_two = num_deque_two;
  // auto copy_start = std::chrono::high_resolution_clock::now();
  //   std::deque<std::uint64_t> copy_list = rule_raw::app(copy_rule_one, copy_rule_two);
  // auto copy_end = std::chrono::high_resolution_clock::now();  
  // std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // // 将 duration 转换为秒  
  // double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  // std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  // std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  auto recu_start = std::chrono::high_resolution_clock::now();
    auto res_recu = rule_recu::app(num_deque_one, num_deque_two);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  
  auto addr_start = std::chrono::high_resolution_clock::now();
    auto res_addr = rule_addr::app(num_list_one, num_list_two);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 

  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;
  std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

  // std::deque<std::uint64_t> hand_rule_one = num_deque_one;
  // std::deque<std::uint64_t> hand_rule_two = num_deque_two;
  // auto hand_start = std::chrono::high_resolution_clock::now();
  //   std::deque<std::uint64_t> hand_list = rule_hand::app(hand_rule_one, hand_rule_two);
  // auto hand_end = std::chrono::high_resolution_clock::now();  
  // std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // // 将 duration 转换为秒  
  // double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  // std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  // std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_data() == 0){
    print_deque(num_deque_one);
    print_list(num_list_two);
    print_list(res_addr);
    print_deque(res_recu);
  }
}

void
RuleList::test_Reverse(int deque_size)
{
   std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  // checkRandomDeque(num_deque);
  std::list<std::uint64_t> num_list = DequeToList(num_deque);

  // std::deque<std::uint64_t> copy_list = num_deque;
  // auto copy_start = std::chrono::high_resolution_clock::now();
  //   copy_list = rule_raw::Reverse(copy_list);
  // auto copy_end = std::chrono::high_resolution_clock::now();  
  // std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // // 将 duration 转换为秒  
  // double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  // std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  // std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  // std::deque<std::uint64_t> auto res_addr = num_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    auto res_addr = rule_addr::Reverse(num_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  auto recu_start = std::chrono::high_resolution_clock::now();
    auto res_recu = rule_recu::Reverse(std::move(num_deque));
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

  // std::deque<std::uint64_t> hand_list = num_deque;
  // auto hand_start = std::chrono::high_resolution_clock::now();
  //   hand_list = rule_hand::Reverse(hand_list);
  // auto hand_end = std::chrono::high_resolution_clock::now();  
  // std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // // 将 duration 转换为秒  
  // double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  // std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  // std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_data() == 0){
    print_deque(num_deque);
    print_list(num_list);
    print_list(res_addr);
    print_deque(res_recu);
  }
}

void
RuleList::test_Reverse2(int deque_size)
{
   std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  // checkRandomDeque(num_deque);
  std::list<std::uint64_t> num_list = DequeToList(num_deque);

  // std::deque<std::uint64_t> copy_list = num_deque;
  // auto copy_start = std::chrono::high_resolution_clock::now();
  //   copy_list = rule_raw::Reverse2(copy_list);
  // auto copy_end = std::chrono::high_resolution_clock::now();  
  // std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // // 将 duration 转换为秒  
  // double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  // std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  // std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  // std::deque<std::uint64_t> auto res_addr = num_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    auto res_addr = rule_addr::Reverse2(num_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  auto recu_start = std::chrono::high_resolution_clock::now();
    auto res_recu = rule_recu::Reverse2(num_deque);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

  // std::deque<std::uint64_t> hand_list = num_deque;
  // auto hand_start = std::chrono::high_resolution_clock::now();
  //   hand_list = rule_hand::Reverse2(hand_list);
  // auto hand_end = std::chrono::high_resolution_clock::now();  
  // std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // // 将 duration 转换为秒  
  // double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  // std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  // std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_data() == 0){
    print_deque(num_deque);
    print_list(num_list);
    print_list(res_addr);
    print_deque(res_recu);
  }
}

void
RuleList::test_Insert(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  // checkRandomDeque(num_deque);
  std::uint64_t end_num = num_deque.back();
  num_deque.pop_back();
  std::sort(num_deque.begin(), num_deque.end());
  std::list<std::uint64_t> num_list = DequeToList(num_deque);

  // std::deque<std::uint64_t> copy_list = num_deque;
  // auto copy_start = std::chrono::high_resolution_clock::now();
  //   copy_list = rule_raw::Insert(end_num, copy_list);
  // auto copy_end = std::chrono::high_resolution_clock::now();  
  // std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // // 将 duration 转换为秒  
  // double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  // std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  // std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  // std::deque<std::uint64_t> auto res_addr = num_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    auto res_addr = rule_addr::Insert(end_num, num_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  auto recu_start = std::chrono::high_resolution_clock::now();
    auto res_recu = rule_recu::Insert(end_num, num_deque);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

  // std::deque<std::uint64_t> hand_list = num_deque;
  // auto hand_start = std::chrono::high_resolution_clock::now();
  //   hand_list = rule_hand::Insert(end_num, hand_list);
  // auto hand_end = std::chrono::high_resolution_clock::now();  
  // std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // // 将 duration 转换为秒  
  // double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  // std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  // std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_data() == 0){
    print_deque(num_deque);
    print_list(num_list);
    print_list(res_addr);
    print_deque(res_recu);
  }
}

void 
RuleList::test_InsertSort(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  // checkRandomDeque(num_deque);
  std::list<std::uint64_t> num_list = DequeToList(num_deque);

  // std::deque<std::uint64_t> copy_list = num_deque;
  // auto copy_start = std::chrono::high_resolution_clock::now();
  //   copy_list = rule_raw::InsertSort(copy_list);
  // auto copy_end = std::chrono::high_resolution_clock::now();  
  // std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // // 将 duration 转换为秒  
  // double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  // std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  // std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  // std::deque<std::uint64_t> auto res_addr = num_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    auto res_addr = rule_addr::InsertSort(num_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  auto recu_start = std::chrono::high_resolution_clock::now();
    auto res_recu = rule_recu::InsertSort(num_deque);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

  // std::deque<std::uint64_t> hand_list = num_deque;
  // auto hand_start = std::chrono::high_resolution_clock::now();
  //   hand_list = rule_hand::InsertSort(hand_list);
  // auto hand_end = std::chrono::high_resolution_clock::now();  
  // std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // // 将 duration 转换为秒  
  // double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  // std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  // std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_data() == 0){
    print_deque(num_deque);
    print_list(num_list);
    print_list(res_addr);
    print_deque(res_recu);
  }
}


void
RuleList::test_Slength(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  // checkRandomDeque(num_deque);
  std::list<std::uint64_t> num_list = DequeToList(num_deque);

  // auto raw_start = std::chrono::high_resolution_clock::now();
  //   auto raw_list = rule_raw::slength(num_deque);
  // auto raw_end = std::chrono::high_resolution_clock::now();  
  // std::chrono::duration<double> raw_elapsed = raw_end - raw_start;  
  // // 将 duration 转换为秒  
  // double raw_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(raw_elapsed).count();  
  // // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  // std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  // std::cout << "*** raw time: " << raw_seconds << " s "<<endl;

  auto list_start = std::chrono::high_resolution_clock::now();
    uint64_t list_num = rule_addr::slength(num_list);
  auto list_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> list_elapsed = list_end - list_start;  
  // 将 duration 转换为秒  
  double list_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(list_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** list  time: " << list_seconds << " s "<<endl;

  // auto deque_start = std::chrono::high_resolution_clock::now();
  //   uint64_t deque_num = rule_recu::slength(num_deque);
  // auto deque_end = std::chrono::high_resolution_clock::now();  
  // std::chrono::duration<double> deque_elapsed = deque_end - deque_start;  
  // // 将 duration 转换为秒  
  // double deque_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(deque_elapsed).count();  
  // // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  // std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  // std::cout << "*** deque time: " << deque_seconds << " s "<<endl;

  auto hand_start = std::chrono::high_resolution_clock::now();
    uint64_t hand_num = rule_hand::slength(num_list);
  auto hand_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // 将 duration 转换为秒  
  double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** hand  time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_data() == 0){
    cout << "length: " << list_num << " " << hand_num << endl;
  }
}

void
RuleList::test_Stake(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  uint64_t mid_index = deque_size / 2;
  // checkRandomDeque(num_deque);
  std::list<std::uint64_t> num_list = DequeToList(num_deque);

  // auto raw_start = std::chrono::high_resolution_clock::now();
  //   auto raw_list = rule_raw::stake(mid_index, num_deque);
  // auto raw_end = std::chrono::high_resolution_clock::now();  
  // std::chrono::duration<double> raw_elapsed = raw_end - raw_start;  
  // // 将 duration 转换为秒  
  // double raw_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(raw_elapsed).count();  
  // // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  // std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  // std::cout << "*** raw time: " << raw_seconds << " s "<<endl;

  auto list_start = std::chrono::high_resolution_clock::now();
    auto list_res = rule_addr::stake(mid_index, num_list);
  auto list_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> list_elapsed = list_end - list_start;  
  // 将 duration 转换为秒  
  double list_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(list_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** list  time: " << list_seconds << " s "<<endl;

  // auto deque_start = std::chrono::high_resolution_clock::now();
  //   auto deque_res = rule_recu::stake(mid_index, num_deque);
  // auto deque_end = std::chrono::high_resolution_clock::now();  
  // std::chrono::duration<double> deque_elapsed = deque_end - deque_start;  
  // // 将 duration 转换为秒  
  // double deque_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(deque_elapsed).count();  
  // // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  // std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  // std::cout << "*** deque time: " << deque_seconds << " s "<<endl;

  auto hand_start = std::chrono::high_resolution_clock::now();
    auto hand_res = rule_hand::stake(mid_index, num_list);
  auto hand_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // 将 duration 转换为秒  
  double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** hand  time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_data() == 0){
    print_deque(num_deque);
    print_list(list_res);
    // print_deque(deque_res);
    print_list(hand_res);
  }
}

void
RuleList::test_Sdrop(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  uint64_t mid_index = deque_size / 2;
  // checkRandomDeque(num_deque);
  std::list<std::uint64_t> num_list = DequeToList(num_deque);

  // auto raw_start = std::chrono::high_resolution_clock::now();
  //   auto raw_list = rule_raw::sdrop(mid_index, num_deque);
  // auto raw_end = std::chrono::high_resolution_clock::now();  
  // std::chrono::duration<double> raw_elapsed = raw_end - raw_start;  
  // // 将 duration 转换为秒  
  // double raw_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(raw_elapsed).count();  
  // // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  // std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  // std::cout << "*** raw time: " << raw_seconds << " s "<<endl;

  auto list_start = std::chrono::high_resolution_clock::now();
    auto list_res = rule_addr::sdrop(mid_index, num_list);
  auto list_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> list_elapsed = list_end - list_start;  
  // 将 duration 转换为秒  
  double list_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(list_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** list  time: " << list_seconds << " s "<<endl;

  // auto deque_start = std::chrono::high_resolution_clock::now();
  //   auto deque_res = rule_recu::sdrop(mid_index, num_deque);
  // auto deque_end = std::chrono::high_resolution_clock::now();  
  // std::chrono::duration<double> deque_elapsed = deque_end - deque_start;  
  // // 将 duration 转换为秒  
  // double deque_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(deque_elapsed).count();  
  // // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  // std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  // std::cout << "*** deque time: " << deque_seconds << " s "<<endl;

  auto hand_start = std::chrono::high_resolution_clock::now();
    auto hand_res = rule_hand::sdrop(mid_index, num_list);
  auto hand_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // 将 duration 转换为秒  
  double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** hand  time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_data() == 0){
    print_deque(num_deque);
    print_list(list_res);
    // print_deque(deque_res);
    print_list(hand_res);
  }
}

void
RuleList::test_Supto(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(4);
  uint64_t start_num = num_deque.front();
  uint64_t end_num = start_num + deque_size;
  // checkRandomDeque(num_deque);
  std::list<std::uint64_t> num_list = DequeToList(num_deque);

  // auto raw_start = std::chrono::high_resolution_clock::now();
  //   auto raw_list = rule_raw::supto(start_num, end_num);
  // auto raw_end = std::chrono::high_resolution_clock::now();  
  // std::chrono::duration<double> raw_elapsed = raw_end - raw_start;  
  // // 将 duration 转换为秒  
  // double raw_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(raw_elapsed).count();  
  // // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  // std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  // std::cout << "*** raw time: " << raw_seconds << " s "<<endl;

  auto list_start = std::chrono::high_resolution_clock::now();
    auto list_res = rule_addr::supto(start_num, end_num);
  auto list_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> list_elapsed = list_end - list_start;  
  // 将 duration 转换为秒  
  double list_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(list_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** list  time: " << list_seconds << " s "<<endl;

  // auto deque_start = std::chrono::high_resolution_clock::now();
  //   auto deque_res = rule_recu::supto(start_num, end_num);
  // auto deque_end = std::chrono::high_resolution_clock::now();  
  // std::chrono::duration<double> deque_elapsed = deque_end - deque_start;  
  // // 将 duration 转换为秒  
  // double deque_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(deque_elapsed).count();  
  // // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  // std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  // std::cout << "*** deque time: " << deque_seconds << " s "<<endl;

  auto hand_start = std::chrono::high_resolution_clock::now();
    auto hand_res = rule_hand::supto(start_num, end_num);
  auto hand_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // 将 duration 转换为秒  
  double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** hand  time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_data() == 0){
    print_deque(num_deque);
    print_list(list_res);
    // print_deque(deque_res);
    print_list(hand_res);
  }
}

void
RuleList::test_Snth(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  uint64_t mid_index = deque_size / 2;
  // checkRandomDeque(num_deque);
  std::list<std::uint64_t> num_list = DequeToList(num_deque);

  // auto raw_start = std::chrono::high_resolution_clock::now();
  //   auto raw_list = rule_raw::snth(num_deque, mid_index);
  // auto raw_end = std::chrono::high_resolution_clock::now();  
  // std::chrono::duration<double> raw_elapsed = raw_end - raw_start;  
  // // 将 duration 转换为秒  
  // double raw_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(raw_elapsed).count();  
  // // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  // std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  // std::cout << "*** raw time: " << raw_seconds << " s "<<endl;

  auto list_start = std::chrono::high_resolution_clock::now();
    auto list_res = rule_addr::snth(num_list, mid_index);
  auto list_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> list_elapsed = list_end - list_start;  
  // 将 duration 转换为秒  
  double list_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(list_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** list  time: " << list_seconds << " s "<<endl;

  // auto deque_start = std::chrono::high_resolution_clock::now();
  //   auto deque_res = rule_recu::snth(num_deque, mid_index);
  // auto deque_end = std::chrono::high_resolution_clock::now();  
  // std::chrono::duration<double> deque_elapsed = deque_end - deque_start;  
  // // 将 duration 转换为秒  
  // double deque_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(deque_elapsed).count();  
  // // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  // std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  // std::cout << "*** deque time: " << deque_seconds << " s "<<endl;

  auto hand_start = std::chrono::high_resolution_clock::now();
    auto hand_res = rule_hand::snth(num_list, mid_index);
  auto hand_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // 将 duration 转换为秒  
  double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** hand  time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_data() == 0){
    cout << "num: "  << " " << list_res <<" "<< hand_res << endl;
  }
}

void
RuleList::test_fiveRuleFunc(int deque_size)
{
  cout << endl << "length: " << endl;
  test_Slength(deque_size);

  cout << endl << "take: " << endl;
  test_Stake(deque_size);

  cout << endl << "drop: " << endl;
  test_Sdrop(deque_size);

  cout << endl << "upto: " << endl;
  test_Supto(deque_size);

  cout << endl << "nth: " << endl;
  test_Snth(deque_size);
}

void
RuleList::test_MergeSort(int deque_size)
{
   std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  // checkRandomDeque(num_deque);
  std::list<std::uint64_t> num_list = DequeToList(num_deque);

  // std::deque<std::uint64_t> copy_list;
  // auto copy_start = std::chrono::high_resolution_clock::now();
  //   copy_list = rule_raw::MergeSort(num_deque);
  // auto copy_end = std::chrono::high_resolution_clock::now();  
  // std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // // 将 duration 转换为秒  
  // double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  // std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  // std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  auto recu_start = std::chrono::high_resolution_clock::now();
    auto res_recu = rule_recu::MergeSort(num_deque);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 


  auto addr_start = std::chrono::high_resolution_clock::now();
    auto res_addr = rule_addr::MergeSort(num_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 


  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;
  std::cout << "*** recu time: " << recu_seconds << " s "<<endl;



  // std::deque<std::uint64_t> hand_list;
  // auto hand_start = std::chrono::high_resolution_clock::now();
  //   hand_list = rule_hand::MergeSort(num_deque);
  // auto hand_end = std::chrono::high_resolution_clock::now();  
  // std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // // 将 duration 转换为秒  
  // double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  // std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  // std::cout << "*** recu time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_data() == 0){
    print_deque(num_deque);
    print_list(num_list);
    print_list(res_addr);
    print_deque(res_recu);
  }
}

void
RuleList::test_Bs(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  size_t mid_index = deque_size / 2;
  std::uint64_t goal = num_deque[mid_index];
  std::sort(num_deque.begin(), num_deque.end());
  // checkRandomDeque(num_deque);
  std::list<std::uint64_t> num_list = DequeToList(num_deque);

  // std::deque<std::uint64_t> copy_list = num_deque;
  // auto copy_start = std::chrono::high_resolution_clock::now();
  //   rule_raw::bs(num_deque[mid_index], copy_list);
  // auto copy_end = std::chrono::high_resolution_clock::now();  
  // std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // // 将 duration 转换为秒  
  // double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  // std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  // std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  auto addr_start = std::chrono::high_resolution_clock::now();
    auto res_addr = rule_addr::bs(goal, num_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  auto recu_start = std::chrono::high_resolution_clock::now();
    auto res_recu = rule_recu::bs(goal, num_deque);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

  // std::deque<std::uint64_t> hand_list = num_deque;
  // auto hand_start = std::chrono::high_resolution_clock::now();
  //   rule_hand::bs(num_deque[mid_index], hand_list);
  // auto hand_end = std::chrono::high_resolution_clock::now();  
  // std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // // 将 duration 转换为秒  
  // double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  // std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  // std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  cout << "res: " << res_addr.value() << " " << res_recu.value() << endl;

  if(theConfig.get_data() == 0){
    // print_list(copy_list);
    // print_list(num_list);
    // print_list(num_deque);
    // print_list(hand_list);
  }

}

void
RuleList::test_Fib(int deque_size)
{
  // for(uint64_t i=2; i<uint64_t(deque_size); i++){
    cout<<deque_size<<endl;
    auto copy_start = std::chrono::high_resolution_clock::now();
      rule_raw::fib(deque_size);
    auto copy_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
    // 将 duration 转换为秒  
    double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

    // auto addr_start = std::chrono::high_resolution_clock::now();
    //   rule_addr::fib(i);
    // auto addr_end = std::chrono::high_resolution_clock::now();  
    // std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
    // // 将 duration 转换为秒  
    // double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
    // // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    // std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    // std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

    auto recu_start = std::chrono::high_resolution_clock::now();
      rule_recu::fib(deque_size);
    auto recu_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
    // 将 duration 转换为秒  
    double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

    // auto hand_start = std::chrono::high_resolution_clock::now();
    //   rule_hand::fib(i);
    // auto hand_end = std::chrono::high_resolution_clock::now();  
    // std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
    // // 将 duration 转换为秒  
    // double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
    // // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    // std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    // std::cout << "*** hand time: " << hand_seconds << " s "<<endl;
    cout<<endl;
  // }

}

void
RuleList::test_list_func(int deque_size){
  cout<<"addListHead "<<endl;
  test_AddListHead(deque_size); cout<<endl;
  cout<<"addListTail "<<endl;
  test_AddListTail(deque_size); cout<<endl;
  cout<<"addListI "<<endl;
  test_AddListI(deque_size); cout<<endl;

  cout<<"delListHead "<<endl;
  test_DelListHead(deque_size); cout<<endl;
  cout<<"delListTail "<<endl;
  test_DelListTail(deque_size); cout<<endl;
  cout<<"delListI "<<endl;
  test_DelListI(deque_size); cout<<endl;

  cout<<"SearchList "<<endl;
  test_SearchList(deque_size); cout<<endl;
  cout<<"ModifyValue "<<endl;
  test_ModifyValue(deque_size); cout<<endl;
  cout<<"ModifyIndex "<<endl;
  test_ModifyIndex(deque_size); cout<<endl;


  cout<<"appL "<<endl;
  test_App(deque_size); cout<<endl;
  cout<<"reverse1 "<<endl;
  test_Reverse(deque_size); cout<<endl;
  cout<<"reverse2 "<<endl;
  test_Reverse2(deque_size); cout<<endl;
  cout<<"insertSort"<<endl;
  test_InsertSort(deque_size); cout<<endl;

  cout<<"mergeSortL "<<endl;
  test_MergeSort(deque_size); cout<<endl;

  cout<<"bs "<<endl;
  test_Bs(deque_size); cout<<endl;

  // cout<<"fib "<<endl;
  // test_fib(); cout<<endl;

}

void
RuleList::test_deque_move(int deque_size)
{
   std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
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
    auto res_recu = std::move(num_deque);
    // auto res_recu = receive_deque(std::move(num_deque));
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Use move time: " << recu_seconds << " s "<<endl;

}

