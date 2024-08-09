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
RuleList::test_AddListHead(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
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

  if(theConfig.get_data() == 0){
    print_list(num_deque);
    print_list(copy_list);
    print_list(addr_list);
    print_list(recu_list);
    print_list(hand_list);
  }
}

void
RuleList::test_AddListTail(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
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

  if(theConfig.get_data() == 0){
    print_list(num_deque);
    print_list(copy_list);
    print_list(addr_list);
    print_list(recu_list);
    print_list(hand_list);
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

  if(theConfig.get_data() == 0){
    print_list(num_deque);
    print_list(copy_list);
    print_list(addr_list);
    print_list(recu_list);
    print_list(hand_list);
  }
}

void
RuleList::test_DelListHead(int deque_size)
{

  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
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

  if(theConfig.get_data() == 0){
    print_list(num_deque);
    print_list(copy_list);
    print_list(addr_list);
    print_list(recu_list);
    print_list(hand_list);
  }
}

void
RuleList::test_DelListTail(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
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

  if(theConfig.get_data() == 0){
    print_list(num_deque);
    print_list(copy_list);
    print_list(addr_list);
    print_list(recu_list);
    print_list(hand_list);
  }
}

void
RuleList::test_DelListI(int deque_size)
{

  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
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

  if(theConfig.get_data() == 0){
    print_list(num_deque);
    print_list(copy_list);
    print_list(addr_list);
    print_list(hand_list);
    print_list(recu_list);
  }
}

void
RuleList::test_SearchList(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  size_t mid_index = deque_size / 2;
  // checkRandomDeque(num_deque);

  std::deque<std::uint64_t> copy_list = num_deque;
  auto copy_start = std::chrono::high_resolution_clock::now();
    bool res_raw = rule_raw::SearchList(num_deque[mid_index], copy_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  std::deque<std::uint64_t> addr_list = num_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    bool res_addr = rule_addr::SearchList(num_deque[mid_index], addr_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  std::deque<std::uint64_t> recu_list = num_deque;
  auto recu_start = std::chrono::high_resolution_clock::now();
    bool res_recu = rule_recu::SearchList(num_deque[mid_index], recu_list);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

  std::deque<std::uint64_t> hand_list = num_deque;
  auto hand_start = std::chrono::high_resolution_clock::now();
    bool res_hand = rule_hand::SearchList(num_deque[mid_index], hand_list);
  auto hand_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // 将 duration 转换为秒  
  double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  cout<<res_raw<<res_addr<<res_recu<<res_hand<<endl;
  if(theConfig.get_data() == 0){
    // print_list(copy_list);
    // print_list(addr_list);
    // print_list(recu_list);
    // print_list(hand_list);
  }
}

void
RuleList::test_Modify1(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  uint64_t mid_index = deque_size / 2; 
  // checkRandomDeque(num_deque);

  std::deque<std::uint64_t> copy_list = num_deque;
  auto copy_start = std::chrono::high_resolution_clock::now();
    copy_list = rule_raw::Modify1(num_deque[mid_index], uint64_t(0), copy_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  std::deque<std::uint64_t> addr_list = num_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    addr_list = rule_addr::Modify1(num_deque[mid_index], uint64_t(0), addr_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  std::deque<std::uint64_t> recu_list = num_deque;
  auto recu_start = std::chrono::high_resolution_clock::now();
    recu_list = rule_recu::Modify1(num_deque[mid_index], uint64_t(0), recu_list);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

  std::deque<std::uint64_t> hand_list = num_deque;
  auto hand_start = std::chrono::high_resolution_clock::now();
    hand_list = rule_hand::Modify1(num_deque[mid_index], uint64_t(0), hand_list);
  auto hand_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // 将 duration 转换为秒  
  double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_data() == 0){
    print_list(num_deque);
    print_list(copy_list);
    print_list(addr_list);
    print_list(recu_list);
    print_list(hand_list);
  }
}

void
RuleList::test_Modify2(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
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

  if(theConfig.get_data() == 0){
    print_list(num_deque);
    print_list(copy_list);
    print_list(addr_list);
    print_list(hand_list);
    print_list(recu_list);
  }
}

void
RuleList::test_App(int deque_size)
{
   std::deque<std::uint64_t> num_deque_one = generateRandomNumbers(deque_size/2);
   std::deque<std::uint64_t> num_deque_two = generateRandomNumbers(deque_size/2);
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
    std::deque<std::uint64_t> recu_list = rule_recu::app(recu_rule_one, recu_rule_two);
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

  if(theConfig.get_data() == 0){
    print_list(num_deque_one);
    print_list(num_deque_two);
    print_list(copy_list);
    print_list(addr_list);
    print_list(hand_list);
    print_list(recu_list);
  }
}

void
RuleList::test_Reverse(int deque_size)
{
   std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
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

  if(theConfig.get_data() == 0){
    print_list(num_deque);
    print_list(copy_list);
    print_list(addr_list);
    print_list(recu_list);
    print_list(hand_list);
  }
}

void
RuleList::test_Reverse2(int deque_size)
{
   std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  // checkRandomDeque(num_deque);

  std::deque<std::uint64_t> copy_list = num_deque;
  auto copy_start = std::chrono::high_resolution_clock::now();
    copy_list = rule_raw::Reverse2(copy_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  std::deque<std::uint64_t> addr_list = num_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    addr_list = rule_addr::Reverse2(addr_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  std::deque<std::uint64_t> recu_list = num_deque;
  auto recu_start = std::chrono::high_resolution_clock::now();
    recu_list = rule_recu::Reverse2(recu_list);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

  std::deque<std::uint64_t> hand_list = num_deque;
  auto hand_start = std::chrono::high_resolution_clock::now();
    hand_list = rule_hand::Reverse2(hand_list);
  auto hand_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // 将 duration 转换为秒  
  double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_data() == 0){
    print_list(num_deque);
    print_list(copy_list);
    print_list(addr_list);
    print_list(recu_list);
    print_list(hand_list);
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

  std::deque<std::uint64_t> copy_list = num_deque;
  auto copy_start = std::chrono::high_resolution_clock::now();
    copy_list = rule_raw::Insert(end_num, copy_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  std::deque<std::uint64_t> addr_list = num_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    addr_list = rule_addr::Insert(end_num, addr_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  std::deque<std::uint64_t> recu_list = num_deque;
  auto recu_start = std::chrono::high_resolution_clock::now();
    recu_list = rule_recu::Insert(end_num, recu_list);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

  std::deque<std::uint64_t> hand_list = num_deque;
  auto hand_start = std::chrono::high_resolution_clock::now();
    hand_list = rule_hand::Insert(end_num, hand_list);
  auto hand_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // 将 duration 转换为秒  
  double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_data() == 0){
    print_list(copy_list);
    print_list(addr_list);
    print_list(recu_list);
    print_list(hand_list);
  }
}

void
RuleList::test_InsertSortPart(int deque_size)
{
  std::deque<std::uint64_t> num_deque_one = generateRandomNumbers(deque_size/2);
  std::deque<std::uint64_t> num_deque_two = generateRandomNumbers(deque_size/2);
  // std::sort(num_deque_one.begin(), num_deque_one.end());
  // std::sort(num_deque_two.begin(), num_deque_two.end());

  std::deque<std::uint64_t> copy_rule_one = num_deque_one;
  std::deque<std::uint64_t> copy_rule_two = num_deque_two;
  auto copy_start = std::chrono::high_resolution_clock::now();
    std::deque<std::uint64_t> copy_list = rule_raw::InsertSortPart(copy_rule_one, copy_rule_two);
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
    std::deque<std::uint64_t> addr_list = rule_addr::InsertSortPart(addr_rule_one, addr_rule_two);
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
    std::deque<std::uint64_t> recu_list = rule_recu::InsertSortPart(recu_rule_one, recu_rule_two);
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
    std::deque<std::uint64_t> hand_list = rule_hand::InsertSortPart(hand_rule_one, hand_rule_two);
  auto hand_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // 将 duration 转换为秒  
  double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_data() == 0){
    print_list(copy_list);
    print_list(addr_list);
    print_list(hand_list);
    print_list(recu_list);
  }
}

void 
RuleList::test_InsertSort(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  // checkRandomDeque(num_deque);

  std::deque<std::uint64_t> copy_list = num_deque;
  auto copy_start = std::chrono::high_resolution_clock::now();
    copy_list = rule_raw::InsertSort(copy_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  std::deque<std::uint64_t> addr_list = num_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    addr_list = rule_addr::InsertSort(addr_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  std::deque<std::uint64_t> recu_list = num_deque;
  auto recu_start = std::chrono::high_resolution_clock::now();
    recu_list = rule_recu::InsertSort(recu_list);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

  std::deque<std::uint64_t> hand_list = num_deque;
  auto hand_start = std::chrono::high_resolution_clock::now();
    hand_list = rule_hand::InsertSort(hand_list);
  auto hand_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // 将 duration 转换为秒  
  double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_data() == 0){
    print_list(num_deque);
    print_list(copy_list);
    print_list(addr_list);
    print_list(recu_list);
    print_list(hand_list);
  }
}

void
RuleList::test_Ssize(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  // checkRandomDeque(num_deque);

  std::deque<std::uint64_t> copy_list = num_deque;
  auto copy_start = std::chrono::high_resolution_clock::now();
    uint64_t copy_num = rule_raw::ssize(copy_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  std::deque<std::uint64_t> addr_list = num_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    uint64_t addr_num = rule_addr::ssize(addr_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  std::deque<std::uint64_t> recu_list = num_deque;
  auto recu_start = std::chrono::high_resolution_clock::now();
    uint64_t recu_num = rule_recu::ssize(recu_list);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

  std::deque<std::uint64_t> hand_list = num_deque;
  auto hand_start = std::chrono::high_resolution_clock::now();
    uint64_t hand_num = rule_hand::ssize(hand_list);
  auto hand_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // 将 duration 转换为秒  
  double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  cout<< copy_num <<" "<<addr_num<<" "<<recu_num<<" "<<hand_num<<endl;
  if(theConfig.get_data() == 0){
    // print_list(copy_list);
    // print_list(addr_list);
    // print_list(recu_list);
    // print_list(hand_list);
  }
}

void
RuleList::test_Slength(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  // checkRandomDeque(num_deque);

  std::deque<std::uint64_t> copy_list = num_deque;
  auto copy_start = std::chrono::high_resolution_clock::now();
    uint64_t copy_num = rule_raw::slength(copy_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  std::deque<std::uint64_t> addr_list = num_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    uint64_t addr_num = rule_addr::slength(addr_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  std::deque<std::uint64_t> recu_list = num_deque;
  auto recu_start = std::chrono::high_resolution_clock::now();
    uint64_t recu_num = rule_recu::slength(recu_list);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

  std::deque<std::uint64_t> hand_list = num_deque;
  auto hand_start = std::chrono::high_resolution_clock::now();
    uint64_t hand_num = rule_hand::slength(hand_list);
  auto hand_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // 将 duration 转换为秒  
  double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  cout<< copy_num <<" "<<addr_num<<" "<<recu_num<<" "<<hand_num<<endl;
  if(theConfig.get_data() == 0){
    // print_list(copy_list);
    // print_list(addr_list);
    // print_list(recu_list);
    // print_list(hand_list);
  }
}

void
RuleList::test_Stake(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  uint64_t mid_index = deque_size / 2;
  // checkRandomDeque(num_deque);

  std::deque<std::uint64_t> copy_list = num_deque;
  auto copy_start = std::chrono::high_resolution_clock::now();
    copy_list = rule_raw::stake(mid_index, copy_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  std::deque<std::uint64_t> addr_list = num_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    addr_list = rule_addr::stake(mid_index, addr_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  std::deque<std::uint64_t> recu_list = num_deque;
  auto recu_start = std::chrono::high_resolution_clock::now();
    recu_list = rule_recu::stake(mid_index, recu_list);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

  std::deque<std::uint64_t> hand_list = num_deque;
  auto hand_start = std::chrono::high_resolution_clock::now();
    hand_list = rule_hand::stake(mid_index, hand_list);
  auto hand_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // 将 duration 转换为秒  
  double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_data() == 0){
    print_list(num_deque);
    print_list(copy_list);
    print_list(addr_list);
    print_list(hand_list);
    print_list(recu_list);
  }
}

void
RuleList::test_Sdrop(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  uint64_t mid_index = deque_size / 2;
  // checkRandomDeque(num_deque);

  std::deque<std::uint64_t> copy_list = num_deque;
  auto copy_start = std::chrono::high_resolution_clock::now();
    copy_list = rule_raw::sdrop(mid_index, copy_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  std::deque<std::uint64_t> addr_list = num_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    addr_list = rule_addr::sdrop(mid_index, addr_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  std::deque<std::uint64_t> recu_list = num_deque;
  auto recu_start = std::chrono::high_resolution_clock::now();
    recu_list = rule_recu::sdrop(mid_index, recu_list);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

  std::deque<std::uint64_t> hand_list = num_deque;
  auto hand_start = std::chrono::high_resolution_clock::now();
    hand_list = rule_hand::sdrop(mid_index, hand_list);
  auto hand_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // 将 duration 转换为秒  
  double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_data() == 0){
    print_list(num_deque);
    print_list(copy_list);
    print_list(addr_list);
    print_list(hand_list);
    print_list(recu_list);
  }
}

void
RuleList::test_MergeSort(int deque_size)
{
   std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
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

  if(theConfig.get_data() == 0){
    print_list(num_deque);
    print_list(copy_list);
    print_list(addr_list);
    print_list(recu_list);
    print_list(hand_list);
  }
}

void
RuleList::test_Bs(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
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
    rule_recu::bs(num_deque[mid_index], recu_list);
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

  if(theConfig.get_data() == 0){
    // print_list(copy_list);
    // print_list(addr_list);
    // print_list(recu_list);
    // print_list(hand_list);
  }

}

void
RuleList::test_Fib(int deque_size)
{
  for(uint64_t i=2; i<uint64_t(deque_size); i++){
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
      rule_recu::fib(i);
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
  }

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
  cout<<"Modify1 "<<endl;
  test_Modify1(deque_size); cout<<endl;
  cout<<"Modify2 "<<endl;
  test_Modify2(deque_size); cout<<endl;


  cout<<"appL "<<endl;
  test_App(deque_size); cout<<endl;
  cout<<"reverse1 "<<endl;
  test_Reverse(deque_size); cout<<endl;
  cout<<"reverse2 "<<endl;
  test_Reverse2(deque_size); cout<<endl;
  cout<<"insertSort"<<endl;
  test_InsertSort(deque_size); cout<<endl;

  cout<<"ssize"<<endl;
  test_Ssize(deque_size); cout<<endl;
  cout<<"slength"<<endl;
  test_Slength(deque_size); cout<<endl;
  cout<<"stake"<<endl;
  test_Stake(deque_size); cout<<endl;
  cout<<"sdrop"<<endl;
  test_Sdrop(deque_size); cout<<endl;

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

