#include <chrono> //用于获取程序段运行的时间
#include <iomanip> // 用于 setprecision 和 fixed，获取精确的时间而不是科学计数法
#include <iostream>
#include <string>
#include <random>
#include <deque>
#include <type_traits> //获取引用指向的地址

#include "defi_type.hpp"


void DefiList::print_list(const slist<uint64_t> &argu){
  if(!argu.is_sNil()){
    cout<<argu.as_sCons().p1()<<" ";
    print_list(argu.as_sCons().p2());
  }
}
slist<uint64_t>
DefiList::receive_deque(slist<uint64_t> exam)
{
  return exam;
}

std::deque<std::uint64_t> 
DefiList::generateRandomNumbers(int count) {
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
DefiList::checkRandomDeque(const std::deque<std::uint64_t> &num_deque)
{
    cout<<"Size: "<<num_deque.size()<<endl;
    for(size_t i=0; i<num_deque.size();++i){
        if(i%100 == 0){cout <<endl;}
        cout<<num_deque[i]<<" ";
    }
    cout<<endl;
}


void
DefiList::test_AddListHead(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  // checkRandomDeque(num_deque);
  uint64_t end_num = num_deque.back();
  num_deque.pop_back();
  slist<uint64_t> defi_deque = slist<uint64_t>::sNil(); 
  for(size_t i=0;i<num_deque.size();i++){
    defi_deque = defi_recu::AddListTail((num_deque[i]),defi_deque);
  }

  slist<uint64_t> copy_list = defi_deque;
  auto copy_start = std::chrono::high_resolution_clock::now();
    copy_list = defi_raw::AddListHead(end_num, copy_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  slist<uint64_t> addr_list = defi_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    addr_list = defi_addr::AddListHead(end_num, addr_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  slist<uint64_t> recu_list = defi_deque;
  auto recu_start = std::chrono::high_resolution_clock::now();
    recu_list = defi_recu::AddListHead(end_num, recu_list);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

  slist<uint64_t> hand_list = defi_deque;
  auto hand_start = std::chrono::high_resolution_clock::now();
    hand_list = defi_recu::AddListHead(end_num, hand_list);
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
DefiList::test_AddListTail(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  // checkRandomDeque(num_deque);
  uint64_t end_num = (num_deque.back());
  num_deque.pop_back();
  slist<uint64_t> defi_deque = slist<uint64_t>::sNil(); 
  for(size_t i=0;i<num_deque.size();i++){
    defi_deque = defi_recu::AddListTail((num_deque[i]),defi_deque);
  }

  slist<uint64_t> copy_list = defi_deque;
  auto copy_start = std::chrono::high_resolution_clock::now();
    copy_list = defi_raw::AddListTail(end_num, copy_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  slist<uint64_t> addr_list = defi_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    addr_list = defi_addr::AddListTail(end_num, addr_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl; // print_list(addr_list);

  slist<uint64_t> recu_list = defi_deque;
  auto recu_start = std::chrono::high_resolution_clock::now();
    recu_list = defi_recu::AddListTail(end_num, recu_list);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

  slist<uint64_t> hand_list = defi_deque;
  auto hand_start = std::chrono::high_resolution_clock::now();
    hand_list = defi_hand::AddListTail(end_num, hand_list);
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
DefiList::test_AddListI(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  int mid_index = deque_size / 2;
  uint64_t defi_index = (mid_index);
  // checkRandomDeque(num_deque);
  uint64_t end_num = (num_deque.back());
  num_deque.pop_back();
  slist<uint64_t> defi_deque = slist<uint64_t>::sNil(); 
  for(size_t i=0;i<num_deque.size();i++){
    defi_deque = defi_recu::AddListTail((num_deque[i]),defi_deque);
  }

  slist<uint64_t> copy_list = defi_deque;
  auto copy_start = std::chrono::high_resolution_clock::now();
    copy_list = defi_raw::AddListI(defi_index, end_num, copy_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  slist<uint64_t> addr_list = defi_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    addr_list = defi_addr::AddListI(defi_index, end_num, addr_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  slist<uint64_t> recu_list = defi_deque;
  auto recu_start = std::chrono::high_resolution_clock::now();
    recu_list = defi_recu::AddListI(defi_index, end_num, recu_list);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

  slist<uint64_t> hand_list = defi_deque;
  auto hand_start = std::chrono::high_resolution_clock::now();
    hand_list = defi_hand::AddListI(defi_index, end_num, hand_list);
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
DefiList::test_DelListHead(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  // checkRandomDeque(num_deque);
  slist<uint64_t> defi_deque = slist<uint64_t>::sNil(); 
  for(size_t i=0;i<num_deque.size();i++){
    defi_deque = defi_recu::AddListTail((num_deque[i]),defi_deque);
  }

  slist<uint64_t> copy_list = defi_deque;
  auto copy_start = std::chrono::high_resolution_clock::now();
    copy_list = defi_raw::DelListHead(copy_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  slist<uint64_t> addr_list = defi_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    addr_list = defi_addr::DelListHead(addr_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  slist<uint64_t> recu_list = defi_deque;
  auto recu_start = std::chrono::high_resolution_clock::now();
    recu_list = defi_recu::DelListHead(recu_list);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

  slist<uint64_t> hand_list = defi_deque;
  auto hand_start = std::chrono::high_resolution_clock::now();
    hand_list = defi_hand::DelListHead(hand_list);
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
DefiList::test_DelListTail(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  // checkRandomDeque(num_deque);
  slist<uint64_t> defi_deque = slist<uint64_t>::sNil(); 
  for(size_t i=0;i<num_deque.size();i++){
    defi_deque = defi_recu::AddListTail((num_deque[i]),defi_deque);
  }

  slist<uint64_t> copy_list = defi_deque;
  auto copy_start = std::chrono::high_resolution_clock::now();
    copy_list = defi_raw::DelListTail(copy_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  slist<uint64_t> addr_list = defi_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    addr_list = defi_addr::DelListTail(addr_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  slist<uint64_t> recu_list = defi_deque;
  auto recu_start = std::chrono::high_resolution_clock::now();
    recu_list = defi_recu::DelListTail(recu_list);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

  slist<uint64_t> hand_list = defi_deque;
  auto hand_start = std::chrono::high_resolution_clock::now();
    hand_list = defi_hand::DelListTail(hand_list);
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
DefiList::test_DelListI(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  int mid_index = deque_size / 2;
  uint64_t defi_index = (mid_index);
  // checkRandomDeque(num_deque);
  slist<uint64_t> defi_deque = slist<uint64_t>::sNil(); 
  for(size_t i=0;i<num_deque.size();i++){
    defi_deque = defi_recu::AddListTail((num_deque[i]),defi_deque);
  }

  slist<uint64_t> copy_list = defi_deque;
  auto copy_start = std::chrono::high_resolution_clock::now();
    copy_list = defi_raw::DelListI(defi_index, copy_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  slist<uint64_t> addr_list = defi_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    addr_list = defi_addr::DelListI(defi_index, addr_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  slist<uint64_t> recu_list = defi_deque;
  auto recu_start = std::chrono::high_resolution_clock::now();
    recu_list = defi_recu::DelListI(defi_index, recu_list);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

  slist<uint64_t> hand_list = defi_deque;
  auto hand_start = std::chrono::high_resolution_clock::now();
    hand_list = defi_hand::DelListI(defi_index, hand_list);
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
DefiList::test_Modify1(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  int mid_index = deque_size / 2;
  uint64_t defi_index = (mid_index);
  // checkRandomDeque(num_deque);
  uint64_t end_num = (num_deque.back());
  num_deque.pop_back();
  slist<uint64_t> defi_deque = slist<uint64_t>::sNil(); 
  for(size_t i=0;i<num_deque.size();i++){
    defi_deque = defi_recu::AddListTail((num_deque[i]),defi_deque);
  }

  slist<uint64_t> copy_list = defi_deque;
  auto copy_start = std::chrono::high_resolution_clock::now();
    copy_list = defi_raw::Modify1(defi_index, end_num, copy_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  slist<uint64_t> addr_list = defi_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    addr_list = defi_addr::Modify1(defi_index, end_num, addr_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  slist<uint64_t> recu_list = defi_deque;
  auto recu_start = std::chrono::high_resolution_clock::now();
    recu_list = defi_recu::Modify1(defi_index, end_num, recu_list);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

  slist<uint64_t> hand_list = defi_deque;
  auto hand_start = std::chrono::high_resolution_clock::now();
    hand_list = defi_hand::Modify1(defi_index, end_num, hand_list);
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
DefiList::test_Modify2(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  int mid_index = deque_size / 2;
  uint64_t defi_index = (mid_index);
  // checkRandomDeque(num_deque);
  uint64_t end_num = (num_deque.back());
  num_deque.pop_back();
  slist<uint64_t> defi_deque = slist<uint64_t>::sNil(); 
  for(size_t i=0;i<num_deque.size();i++){
    defi_deque = defi_recu::AddListTail((num_deque[i]),defi_deque);
  }

  slist<uint64_t> copy_list = defi_deque;
  auto copy_start = std::chrono::high_resolution_clock::now();
    copy_list = defi_raw::Modify2(defi_index, end_num, copy_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  slist<uint64_t> addr_list = defi_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    addr_list = defi_addr::Modify2(defi_index, end_num, addr_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  slist<uint64_t> recu_list = defi_deque;
  auto recu_start = std::chrono::high_resolution_clock::now();
    recu_list = defi_recu::Modify2(defi_index, end_num, recu_list);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

  slist<uint64_t> hand_list = defi_deque;
  auto hand_start = std::chrono::high_resolution_clock::now();
    hand_list = defi_hand::Modify2(defi_index, end_num, hand_list);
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
DefiList::test_SearchList(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  // checkRandomDeque(num_deque);
  uint64_t end_num = (num_deque.back());
  num_deque.pop_back();
  slist<uint64_t> defi_deque = slist<uint64_t>::sNil(); 
  for(size_t i=0;i<num_deque.size();i++){
    defi_deque = defi_recu::AddListTail((num_deque[i]),defi_deque);
  }

  slist<uint64_t> copy_list = defi_deque;
  auto copy_start = std::chrono::high_resolution_clock::now();
    bool res_raw = defi_raw::SearchList(end_num, copy_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  slist<uint64_t> addr_list = defi_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    bool res_addr = defi_addr::SearchList(end_num, addr_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  slist<uint64_t> recu_list = defi_deque;
  auto recu_start = std::chrono::high_resolution_clock::now();
    bool res_recu = defi_recu::SearchList(end_num, recu_list);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** move time: " << recu_seconds << " s "<<endl;

  slist<uint64_t> hand_list = defi_deque;
  auto hand_start = std::chrono::high_resolution_clock::now();
    bool res_hand = defi_hand::SearchList(end_num, hand_list);
  auto hand_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // 将 duration 转换为秒  
  double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  cout<<res_raw<<res_addr<<res_recu<<res_hand<<endl;
  if(theConfig.get_data() == 0){
    print_list(copy_list); cout<<endl;
    print_list(addr_list); cout<<endl;
    print_list(recu_list); cout<<endl;
    print_list(hand_list); cout<<endl;
  }

}

void
DefiList::test_App(int deque_size)
{
  int mid_index = deque_size / 2;
  std::deque<std::uint64_t> one_deque = generateRandomNumbers(mid_index);
  std::deque<std::uint64_t> two_deque = generateRandomNumbers(mid_index);
  // checkRandomDeque(num_deque);

  slist<uint64_t> defi_deque_one = slist<uint64_t>::sNil(); 
  slist<uint64_t> defi_deque_two = slist<uint64_t>::sNil(); 
  for(size_t i=0;i<one_deque.size();i++){
    defi_deque_one = defi_recu::AddListTail((one_deque[i]),defi_deque_one);
    defi_deque_two = defi_recu::AddListTail((two_deque[i]),defi_deque_two);
  }

  auto copy_start = std::chrono::high_resolution_clock::now();
    slist<uint64_t> copy_list = defi_raw::app(defi_deque_one, defi_deque_two);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  auto addr_start = std::chrono::high_resolution_clock::now();
    slist<uint64_t> addr_list = defi_addr::app(defi_deque_one, defi_deque_two);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;
  
  auto recu_start = std::chrono::high_resolution_clock::now();
    slist<uint64_t> recu_list = defi_recu::app(defi_deque_one, defi_deque_two);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** move time: " << recu_seconds << " s "<<endl;

  auto hand_start = std::chrono::high_resolution_clock::now();
    slist<uint64_t> hand_list = defi_hand::app(defi_deque_one, defi_deque_two);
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
DefiList::test_Reverse(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  // checkRandomDeque(num_deque);
  slist<uint64_t> defi_deque = slist<uint64_t>::sNil(); 
  for(size_t i=0;i<num_deque.size();i++){
    defi_deque = defi_recu::AddListTail((num_deque[i]),defi_deque);
  }

  slist<uint64_t> copy_list = defi_deque;
  auto copy_start = std::chrono::high_resolution_clock::now();
    copy_list = defi_raw::Reverse(copy_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  slist<uint64_t> addr_list = defi_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    addr_list = defi_addr::Reverse(addr_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  slist<uint64_t> recu_list = defi_deque;
  auto recu_start = std::chrono::high_resolution_clock::now();
    recu_list = defi_recu::Reverse(recu_list);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** move time: " << recu_seconds << " s "<<endl;

  slist<uint64_t> hand_list = defi_deque;
  auto hand_start = std::chrono::high_resolution_clock::now();
    hand_list = defi_hand::Reverse(hand_list);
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
DefiList::test_list_func(int deque_size){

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
DefiList::test_deque_move(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  // checkRandomDeque(num_deque);
  slist<uint64_t> one_deque = slist<uint64_t>::sNil(); 
  for(size_t i=0;i<num_deque.size();i++){
    one_deque = defi_recu::AddListTail(num_deque[i], one_deque);
  }

  auto copy_start = std::chrono::high_resolution_clock::now();
    slist<uint64_t> copy_list = one_deque;
    // copy_list = receive_deque(copy_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;


  auto recu_start = std::chrono::high_resolution_clock::now();
    slist<uint64_t> recu_list = std::move(one_deque);
    // recu_list = receive_deque(std::move(recu_list));
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Move time: " << recu_seconds << " s "<<endl;

}


