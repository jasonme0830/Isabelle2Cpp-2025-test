#include <chrono> //用于获取程序段运行的时间
#include <iomanip> // 用于 setprecision 和 fixed，获取精确的时间而不是科学计数法
#include <iostream>
#include <string>
#include <random>
#include <deque>
#include <type_traits> //获取引用指向的地址

#include "snat_type.hpp"


void SnatList::print_list(const slist<snat> &argu){
  if(!argu.is_sNil()){
    cout<<snat_recu::natofsnat(argu.as_sCons().p1())<<" ";
    print_list(argu.as_sCons().p2());
  }
}
slist<snat>
SnatList::receive_deque(slist<snat> exam)
{
  return exam;
}

std::deque<std::uint64_t> 
SnatList::generateRandomNumbers(int count) {
    int max = 0;
    if(theConfig.get_dequeMax()){
      max = theConfig.get_dequeMax();
    }else{
      max = count;
    }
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
SnatList::checkRandomDeque(const std::deque<std::uint64_t> &num_deque)
{
    cout<<"Size: "<<num_deque.size()<<endl;
    for(size_t i=0; i<num_deque.size();++i){
        if(i%100 == 0){cout <<endl;}
        cout<<num_deque[i]<<" ";
    }
    cout<<endl;
}


void
SnatList::test_AddListHead(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  // checkRandomDeque(num_deque);
  snat end_num = snat_recu::snatofnat(num_deque.back());
  num_deque.pop_back();
  slist<snat> snat_deque = slist<snat>::sNil(); 
  for(size_t i=0;i<num_deque.size();i++){
    snat_deque = snat_recu::AddListTail(snat_recu::snatofnat(num_deque[i]),snat_deque);
  }

  slist<snat> copy_list = snat_deque;
  auto copy_start = std::chrono::high_resolution_clock::now();
    copy_list = snat_raw::AddListHead(end_num, copy_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  slist<snat> addr_list = snat_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    addr_list = snat_addr::AddListHead(end_num, addr_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  slist<snat> recu_list = snat_deque;
  auto recu_start = std::chrono::high_resolution_clock::now();
    recu_list = snat_recu::AddListHead(end_num, recu_list);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

  slist<snat> hand_list = snat_deque;
  auto hand_start = std::chrono::high_resolution_clock::now();
    hand_list = snat_hand::AddListHead(end_num, hand_list);
  auto hand_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // 将 duration 转换为秒  
  double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_data() == 0){
    print_list(copy_list); cout<<endl;
    print_list(addr_list); cout<<endl;
    print_list(recu_list); cout<<endl;
    print_list(hand_list); cout<<endl;
  }

}

void
SnatList::test_AddListTail(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  // checkRandomDeque(num_deque);
  snat end_num = snat_recu::snatofnat(num_deque.back());
  num_deque.pop_back();
  slist<snat> snat_deque = slist<snat>::sNil(); 
  for(size_t i=0;i<num_deque.size();i++){
    snat_deque = snat_recu::AddListTail(snat_recu::snatofnat(num_deque[i]),snat_deque);
  }

  slist<snat> copy_list = snat_deque;
  auto copy_start = std::chrono::high_resolution_clock::now();
    copy_list = snat_raw::AddListTail(end_num, copy_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  slist<snat> addr_list = snat_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    addr_list = snat_addr::AddListTail(end_num, addr_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl; // print_list(addr_list);

  slist<snat> recu_list = snat_deque;
  auto recu_start = std::chrono::high_resolution_clock::now();
    recu_list = snat_recu::AddListTail(end_num, recu_list);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

  slist<snat> hand_list = snat_deque;
  auto hand_start = std::chrono::high_resolution_clock::now();
    hand_list = snat_hand::AddListTail(end_num, hand_list);
  auto hand_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // 将 duration 转换为秒  
  double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_data() == 0){
    print_list(copy_list); cout<<endl;
    print_list(addr_list); cout<<endl;
    print_list(recu_list); cout<<endl;
    print_list(hand_list); cout<<endl;
  }


}

void
SnatList::test_AddListI(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  int mid_index = deque_size / 2;
  snat snat_index = snat_recu::snatofnat(mid_index);
  // checkRandomDeque(num_deque);
  snat end_num = snat_recu::snatofnat(num_deque.back());
  num_deque.pop_back();
  slist<snat> snat_deque = slist<snat>::sNil(); 
  for(size_t i=0;i<num_deque.size();i++){
    snat_deque = snat_recu::AddListTail(snat_recu::snatofnat(num_deque[i]),snat_deque);
  }

  slist<snat> copy_list = snat_deque;
  auto copy_start = std::chrono::high_resolution_clock::now();
    copy_list = snat_raw::AddListI(snat_index, end_num, copy_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  slist<snat> addr_list = snat_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    addr_list = snat_addr::AddListI(snat_index, end_num, addr_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  slist<snat> recu_list = snat_deque;
  auto recu_start = std::chrono::high_resolution_clock::now();
    recu_list = snat_recu::AddListI(snat_index, end_num, recu_list);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

  slist<snat> hand_list = snat_deque;
  auto hand_start = std::chrono::high_resolution_clock::now();
    hand_list = snat_hand::AddListI(snat_index, end_num, hand_list);
  auto hand_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // 将 duration 转换为秒  
  double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_data() == 0){
    print_list(copy_list); cout<<endl;
    print_list(addr_list); cout<<endl;
    print_list(recu_list); cout<<endl;
    print_list(hand_list); cout<<endl;
  }

}

void
SnatList::test_DelListHead(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  // checkRandomDeque(num_deque);
  slist<snat> snat_deque = slist<snat>::sNil(); 
  for(size_t i=0;i<num_deque.size();i++){
    snat_deque = snat_recu::AddListTail(snat_recu::snatofnat(num_deque[i]),snat_deque);
  }

  slist<snat> copy_list = snat_deque;
  auto copy_start = std::chrono::high_resolution_clock::now();
    copy_list = snat_raw::DelListHead(copy_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  slist<snat> addr_list = snat_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    addr_list = snat_addr::DelListHead(addr_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  slist<snat> recu_list = snat_deque;
  auto recu_start = std::chrono::high_resolution_clock::now();
    recu_list = snat_recu::DelListHead(recu_list);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

  slist<snat> hand_list = snat_deque;
  auto hand_start = std::chrono::high_resolution_clock::now();
    hand_list = snat_hand::DelListHead(hand_list);
  auto hand_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // 将 duration 转换为秒  
  double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_data() == 0){
    print_list(copy_list); cout<<endl;
    print_list(addr_list); cout<<endl;
    print_list(recu_list); cout<<endl;
    print_list(hand_list); cout<<endl;
  }

}

void
SnatList::test_DelListTail(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  // checkRandomDeque(num_deque);
  slist<snat> snat_deque = slist<snat>::sNil(); 
  for(size_t i=0;i<num_deque.size();i++){
    snat_deque = snat_recu::AddListTail(snat_recu::snatofnat(num_deque[i]),snat_deque);
  }

  slist<snat> copy_list = snat_deque;
  auto copy_start = std::chrono::high_resolution_clock::now();
    copy_list = snat_raw::DelListTail(copy_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  slist<snat> addr_list = snat_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    addr_list = snat_addr::DelListTail(addr_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  slist<snat> recu_list = snat_deque;
  auto recu_start = std::chrono::high_resolution_clock::now();
    recu_list = snat_recu::DelListTail(recu_list);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** move time: " << recu_seconds << " s "<<endl;

  slist<snat> hand_list = snat_deque;
  auto hand_start = std::chrono::high_resolution_clock::now();
    hand_list = snat_hand::DelListTail(hand_list);
  auto hand_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // 将 duration 转换为秒  
  double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_data() == 0){
    print_list(copy_list);  cout<<endl;
    print_list(addr_list);  cout<<endl;
    print_list(recu_list);  cout<<endl;
    print_list(hand_list);  cout<<endl;
  }

}

void
SnatList::test_DelListI(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  int mid_index = deque_size / 2;
  snat snat_index = snat_recu::snatofnat(mid_index);
  // checkRandomDeque(num_deque);
  slist<snat> snat_deque = slist<snat>::sNil(); 
  for(size_t i=0;i<num_deque.size();i++){
    snat_deque = snat_recu::AddListTail(snat_recu::snatofnat(num_deque[i]),snat_deque);
  }

  slist<snat> copy_list = snat_deque;
  auto copy_start = std::chrono::high_resolution_clock::now();
    copy_list = snat_raw::DelListI(snat_index, copy_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  slist<snat> addr_list = snat_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    addr_list = snat_addr::DelListI(snat_index, addr_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  slist<snat> recu_list = snat_deque;
  auto recu_start = std::chrono::high_resolution_clock::now();
    recu_list = snat_recu::DelListI(snat_index, recu_list);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

  slist<snat> hand_list = snat_deque;
  auto hand_start = std::chrono::high_resolution_clock::now();
    hand_list = snat_hand::DelListI(snat_index, hand_list);
  auto hand_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // 将 duration 转换为秒  
  double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_data() == 0){
    print_list(copy_list); cout<<endl;
    print_list(addr_list); cout<<endl;
    print_list(recu_list); cout<<endl;
    print_list(hand_list); cout<<endl;
  }

}

void
SnatList::test_Modify1(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  int mid_index = deque_size / 2;
  snat snat_index = snat_recu::snatofnat(mid_index);
  // checkRandomDeque(num_deque);
  snat end_num = snat_recu::snatofnat(num_deque.back());
  num_deque.pop_back();
  slist<snat> snat_deque = slist<snat>::sNil(); 
  for(size_t i=0;i<num_deque.size();i++){
    snat_deque = snat_recu::AddListTail(snat_recu::snatofnat(num_deque[i]),snat_deque);
  }

  slist<snat> copy_list = snat_deque;
  auto copy_start = std::chrono::high_resolution_clock::now();
    copy_list = snat_raw::Modify1(snat_index, end_num, copy_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  slist<snat> addr_list = snat_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    addr_list = snat_addr::Modify1(snat_index, end_num, addr_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  slist<snat> recu_list = snat_deque;
  auto recu_start = std::chrono::high_resolution_clock::now();
    recu_list = snat_recu::Modify1(snat_index, end_num, recu_list);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

  slist<snat> hand_list = snat_deque;
  auto hand_start = std::chrono::high_resolution_clock::now();
    hand_list = snat_hand::Modify1(snat_index, end_num, hand_list);
  auto hand_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // 将 duration 转换为秒  
  double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_data() == 0){
    print_list(copy_list); cout<<endl;
    print_list(addr_list); cout<<endl;
    print_list(recu_list); cout<<endl;
    print_list(hand_list); cout<<endl;
  }
}

void
SnatList::test_Modify2(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  int mid_index = deque_size / 2;
  snat snat_index = snat_recu::snatofnat(mid_index);
  // checkRandomDeque(num_deque);
  snat end_num = snat_recu::snatofnat(num_deque.back());
  num_deque.pop_back();
  slist<snat> snat_deque = slist<snat>::sNil(); 
  for(size_t i=0;i<num_deque.size();i++){
    snat_deque = snat_recu::AddListTail(snat_recu::snatofnat(num_deque[i]),snat_deque);
  }

  slist<snat> copy_list = snat_deque;
  auto copy_start = std::chrono::high_resolution_clock::now();
    copy_list = snat_raw::Modify2(snat_index, end_num, copy_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  slist<snat> addr_list = snat_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    addr_list = snat_addr::Modify2(snat_index, end_num, addr_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  slist<snat> recu_list = snat_deque;
  auto recu_start = std::chrono::high_resolution_clock::now();
    recu_list = snat_recu::Modify2(snat_index, end_num, recu_list);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

  slist<snat> hand_list = snat_deque;
  auto hand_start = std::chrono::high_resolution_clock::now();
    hand_list = snat_hand::Modify2(snat_index, end_num, hand_list);
  auto hand_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // 将 duration 转换为秒  
  double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_data() == 0){
    print_list(copy_list); cout<<endl;
    print_list(addr_list); cout<<endl;
    print_list(recu_list); cout<<endl;
    print_list(hand_list); cout<<endl;
  }
}

void
SnatList::test_SearchList(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  // checkRandomDeque(num_deque);
  snat end_num = snat_recu::snatofnat(num_deque.back());
  num_deque.pop_back();
  slist<snat> snat_deque = slist<snat>::sNil(); 
  for(size_t i=0;i<num_deque.size();i++){
    snat_deque = snat_recu::AddListTail(snat_recu::snatofnat(num_deque[i]),snat_deque);
  }

  slist<snat> copy_list = snat_deque;
  auto copy_start = std::chrono::high_resolution_clock::now();
    bool res_raw = snat_raw::SearchList(end_num, copy_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  slist<snat> addr_list = snat_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    bool res_addr = snat_addr::SearchList(end_num, addr_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  slist<snat> recu_list = snat_deque;
  auto recu_start = std::chrono::high_resolution_clock::now();
    bool res_recu = snat_recu::SearchList(end_num, recu_list);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

  slist<snat> hand_list = snat_deque;
  auto hand_start = std::chrono::high_resolution_clock::now();
    bool res_hand = snat_hand::SearchList(end_num, hand_list);
  auto hand_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // 将 duration 转换为秒  
  double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_data() == 0){
    cout<<res_raw<<res_addr<<res_recu<<res_hand<<endl;
  }

}

void
SnatList::test_App(int deque_size)
{
  int mid_index = deque_size / 2;
  std::deque<std::uint64_t> one_deque = generateRandomNumbers(mid_index);
  std::deque<std::uint64_t> two_deque = generateRandomNumbers(mid_index);
  // checkRandomDeque(num_deque);

  slist<snat> snat_deque_one = slist<snat>::sNil(); 
  slist<snat> snat_deque_two = slist<snat>::sNil(); 
  for(size_t i=0;i<one_deque.size();i++){
    snat_deque_one = snat_recu::AddListTail(snat_recu::snatofnat(one_deque[i]),snat_deque_one);
    snat_deque_two = snat_recu::AddListTail(snat_recu::snatofnat(two_deque[i]),snat_deque_two);
  }

  auto copy_start = std::chrono::high_resolution_clock::now();
    slist<snat> copy_list = snat_raw::app(snat_deque_one, snat_deque_two);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  auto addr_start = std::chrono::high_resolution_clock::now();
    slist<snat> addr_list = snat_addr::app(snat_deque_one, snat_deque_two);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;
  
  auto recu_start = std::chrono::high_resolution_clock::now();
    slist<snat> recu_list = snat_recu::app(snat_deque_one, snat_deque_two);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

  auto hand_start = std::chrono::high_resolution_clock::now();
    slist<snat> hand_list = snat_hand::app(snat_deque_one, snat_deque_two);
  auto hand_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // 将 duration 转换为秒  
  double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_data() == 0){
    print_list(copy_list); cout<<endl;
    print_list(addr_list); cout<<endl;
    print_list(recu_list); cout<<endl;
    print_list(hand_list); cout<<endl;
  }
}

void
SnatList::test_Reverse(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  // checkRandomDeque(num_deque);
  slist<snat> snat_deque = slist<snat>::sNil(); 
  for(size_t i=0;i<num_deque.size();i++){
    snat_deque = snat_recu::AddListTail(snat_recu::snatofnat(num_deque[i]),snat_deque);
  }

  slist<snat> copy_list = snat_deque;
  auto copy_start = std::chrono::high_resolution_clock::now();
    copy_list = snat_raw::Reverse(copy_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  slist<snat> addr_list = snat_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    addr_list = snat_addr::Reverse(addr_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  slist<snat> recu_list = snat_deque;
  auto recu_start = std::chrono::high_resolution_clock::now();
    recu_list = snat_recu::Reverse(recu_list);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

  slist<snat> hand_list = snat_deque;
  auto hand_start = std::chrono::high_resolution_clock::now();
    hand_list = snat_hand::Reverse(hand_list);
  auto hand_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // 将 duration 转换为秒  
  double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_data() == 0){
    print_list(copy_list); cout<<endl;
    print_list(addr_list); cout<<endl;
    print_list(recu_list); cout<<endl;
    print_list(hand_list); cout<<endl;
  }
}

void
SnatList::test_list_compare()
{
    snat snat_4 = snat_raw::snatofnat(std::uint64_t(24));
    snat snat_5 = snat_raw::snatofnat(std::uint64_t(5));
    snat snat_6 = snat_raw::snatofnat(std::uint64_t(16));
    snat snat_7 = snat_raw::snatofnat(std::uint64_t(37));

    // cout<<"0<0? "<< (snat_recu::snatofnat(0) < snat_recu::snatofnat(0))<<endl;
    // cout<<"0<1? "<< (snat_recu::snatofnat(0) < snat_recu::snatofnat(1))<<endl;
    // cout<<"1<0? "<< (snat_recu::snatofnat(1) < snat_recu::snatofnat(0))<<endl;
    // cout<<endl;

    // cout<<"2<3? "<< (snat_recu::snatofnat(2) < snat_recu::snatofnat(3))<<endl;
    // cout<<"3<3? "<< (snat_recu::snatofnat(3) < snat_recu::snatofnat(3))<<endl;
    // cout<<"4<3? "<< (snat_recu::snatofnat(4) < snat_recu::snatofnat(3))<<endl;
    // cout<<endl;

    // cout<<"2>3? "<< (snat_recu::snatofnat(2) > snat_recu::snatofnat(3))<<endl;
    // cout<<"3>3? "<< (snat_recu::snatofnat(3) > snat_recu::snatofnat(3))<<endl;
    // cout<<"4>3? "<< (snat_recu::snatofnat(4) > snat_recu::snatofnat(3))<<endl;
    // cout<<endl;

    // cout<<"2==3? "<< (snat_recu::snatofnat(2) == snat_recu::snatofnat(3))<<endl;
    // cout<<"3==3? "<< (snat_recu::snatofnat(3) == snat_recu::snatofnat(3))<<endl;
    // cout<<"4==3? "<< (snat_recu::snatofnat(4) == snat_recu::snatofnat(3))<<endl;
    // cout<<endl;

    // cout<<"2>=3? "<< (snat_recu::snatofnat(2) >= snat_recu::snatofnat(3))<<endl;
    // cout<<"3>=3? "<< (snat_recu::snatofnat(3) >= snat_recu::snatofnat(3))<<endl;
    // cout<<"4>=3? "<< (snat_recu::snatofnat(4) >= snat_recu::snatofnat(3))<<endl;
    // cout<<endl;

    // cout<<"2<=3? "<< (snat_recu::snatofnat(2) <= snat_recu::snatofnat(3))<<endl;
    // cout<<"3<=3? "<< (snat_recu::snatofnat(3) <= snat_recu::snatofnat(3))<<endl;
    // cout<<"4<=3? "<< (snat_recu::snatofnat(4) <= snat_recu::snatofnat(3))<<endl;
    cout<<endl;

    std::cout << std::fixed << std::setprecision(float_size);
    std::chrono::_V2::system_clock::time_point copy_start, copy_end;
    std::chrono::duration<double> copy_elapsed;
    double copy_seconds;

    copy_start = std::chrono::high_resolution_clock::now();
        bool res_10 = (snat_recu::snatofnat(10) < snat_recu::snatofnat(10));
    copy_end = std::chrono::high_resolution_clock::now();  
    copy_elapsed = copy_end - copy_start;  
    copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();    
    std::cout << "*** 10<10? " << res_10 << "  time: " << copy_seconds << " s "<<endl;

    copy_start = std::chrono::high_resolution_clock::now();
        bool res_20 = (snat_recu::snatofnat(20) < snat_recu::snatofnat(20));
    copy_end = std::chrono::high_resolution_clock::now();  
    copy_elapsed = copy_end - copy_start;  
    copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();    
    std::cout << "*** 20<20? " << res_20 << "  time: " << copy_seconds << " s "<<endl;

    copy_start = std::chrono::high_resolution_clock::now();
        bool res_30 = (snat_recu::snatofnat(30) <= snat_recu::snatofnat(30));
    copy_end = std::chrono::high_resolution_clock::now();  
    copy_elapsed = copy_end - copy_start;  
    copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();    
    std::cout << "*** 30<30? " << res_30 << "  time: " << copy_seconds << " s "<<endl;

    copy_start = std::chrono::high_resolution_clock::now();
        bool res_40 = (snat_recu::snatofnat(40) < snat_recu::snatofnat(40));
    copy_end = std::chrono::high_resolution_clock::now();  
    copy_elapsed = copy_end - copy_start;  
    copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();    
    std::cout << "*** 40<40? " << res_40 << "  time: " << copy_seconds << " s "<<endl;

    copy_start = std::chrono::high_resolution_clock::now();
        bool res_50 = (snat_recu::snatofnat(50) < snat_recu::snatofnat(50));
    copy_end = std::chrono::high_resolution_clock::now();  
    copy_elapsed = copy_end - copy_start;  
    copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();    
    std::cout << "*** 50<50? " << res_50 << "  time: " << copy_seconds << " s "<<endl;

    copy_start = std::chrono::high_resolution_clock::now();
        bool res_60 = (snat_recu::snatofnat(60) < snat_recu::snatofnat(60));
    copy_end = std::chrono::high_resolution_clock::now();  
    copy_elapsed = copy_end - copy_start;  
    copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();    
    std::cout << "*** 60<60? " << res_60 << "  time: " << copy_seconds << " s "<<endl;

    copy_start = std::chrono::high_resolution_clock::now();
        bool res_70 = (snat_recu::snatofnat(70) < snat_recu::snatofnat(70));
    copy_end = std::chrono::high_resolution_clock::now();  
    copy_elapsed = copy_end - copy_start;  
    copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();    
    std::cout << "*** 70<70? " << res_70 << "  time: " << copy_seconds << " s "<<endl;

    copy_start = std::chrono::high_resolution_clock::now();
        bool res_80 = (snat_recu::snatofnat(80) < snat_recu::snatofnat(80));
    copy_end = std::chrono::high_resolution_clock::now();  
    copy_elapsed = copy_end - copy_start;  
    copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();    
    std::cout << "*** 80<80? " << res_80 << "  time: " << copy_seconds << " s "<<endl;

    copy_start = std::chrono::high_resolution_clock::now();
        bool res_90 = (snat_recu::snatofnat(90) < snat_recu::snatofnat(90));
    copy_end = std::chrono::high_resolution_clock::now();  
    copy_elapsed = copy_end - copy_start;  
    copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();    
    std::cout << "*** 90<90? " << res_90 << "  time: " << copy_seconds << " s "<<endl;

    copy_start = std::chrono::high_resolution_clock::now();
        bool res_26 = (snat_recu::snatofnat(100) < snat_recu::snatofnat(100));
    copy_end = std::chrono::high_resolution_clock::now();  
    copy_elapsed = copy_end - copy_start;  
    copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();    
    std::cout << "*** 100<100? " << res_26 << "  time: " << copy_seconds << " s "<<endl;

    // copy_start = std::chrono::high_resolution_clock::now();
    //     bool res_27 = (snat_recu::snatofnat(200) <= snat_recu::snatofnat(200));
    // copy_end = std::chrono::high_resolution_clock::now();  
    // copy_elapsed = copy_end - copy_start;  
    // copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();    
    // std::cout << "*** 200<200? " << res_27 << "  time: " << copy_seconds << " s "<<endl;

    // copy_start = std::chrono::high_resolution_clock::now();
    //     bool res_28 = (snat_recu::snatofnat(400) <= snat_recu::snatofnat(400));
    // copy_end = std::chrono::high_resolution_clock::now();  
    // copy_elapsed = copy_end - copy_start;  
    // copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();    
    // std::cout << "*** 400<400? " << res_28 << "  time: " << copy_seconds << " s "<<endl;

    // copy_start = std::chrono::high_resolution_clock::now();
    //     bool res_29 = (snat_recu::snatofnat(600) <= snat_recu::snatofnat(600));
    // copy_end = std::chrono::high_resolution_clock::now();  
    // copy_elapsed = copy_end - copy_start;  
    // copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();    
    // std::cout << "*** 600<600? " << res_29 << "  time: " << copy_seconds << " s "<<endl;

    // copy_start = std::chrono::high_resolution_clock::now();
    //     bool res_30 = (snat_recu::snatofnat(800) <= snat_recu::snatofnat(800));
    // copy_end = std::chrono::high_resolution_clock::now();  
    // copy_elapsed = copy_end - copy_start;  
    // copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();    
    // std::cout << "*** 800<800? " << res_30 << "  time: " << copy_seconds << " s "<<endl;

    // copy_start = std::chrono::high_resolution_clock::now();
    //     bool res_31 = (snat_recu::snatofnat(1000) <= snat_recu::snatofnat(1000));
    // copy_end = std::chrono::high_resolution_clock::now();  
    // copy_elapsed = copy_end - copy_start;  
    // copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();    
    // std::cout << "*** 1000<1000? " << res_31 << "  time: " << copy_seconds << " s "<<endl;
}

void
SnatList::test_list_func(int deque_size){

  cout<<"AddListHead "<<endl;
  test_AddListHead(deque_size); cout<<endl;

  cout<<"AddListTail "<<endl;
  test_AddListTail(deque_size); cout<<endl;

  cout<<"AddListI "<<endl;
  test_AddListI(deque_size); cout<<endl;

  cout<<"DelListHead "<<endl;
  test_DelListHead(deque_size); cout<<endl;

  cout<<"DelListTail "<<endl;
  test_DelListTail(deque_size); cout<<endl;

  cout<<"DelListI "<<endl;
  test_DelListI(deque_size); cout<<endl;

  cout<<"Modify1 "<<endl;
  test_Modify1(deque_size); cout<<endl;

  cout<<"Modify2 "<<endl;
  test_Modify2(deque_size); cout<<endl;

  cout<<"SearchList "<<endl;
  test_SearchList(deque_size); cout<<endl;

  cout<<"AppList "<<endl;
  test_App(deque_size); cout<<endl;

  cout<<"ReverseList "<<endl;
  test_Reverse(deque_size); cout<<endl;

}

void
SnatList::test_deque_move(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  // checkRandomDeque(num_deque);
  slist<snat> one_deque = slist<snat>::sNil(); 
  for(size_t i=0;i<num_deque.size();i++){
    one_deque = snat_recu::AddListTail(snat_recu::snatofnat(num_deque[i]),one_deque);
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


  auto recu_start = std::chrono::high_resolution_clock::now();
    slist<snat> recu_list = std::move(one_deque);
    // recu_list = receive_deque(std::move(recu_list));
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Move time: " << recu_seconds << " s "<<endl;

}

