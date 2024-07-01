#include <chrono> //用于获取程序段运行的时间
#include <iomanip> // 用于 setprecision 和 fixed，获取精确的时间而不是科学计数法
#include <iostream>
#include <string>
#include <random>
#include <deque>
#include <type_traits> //获取引用指向的地址

#include "defi_type.hpp"


void DefiList::print_list(const slist<snat> &argu){
  if(!argu.is_sNil()){
    cout<<defi_recu::natofsnat(argu.as_sCons().p1())<<" ";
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
    for(size_t i=0; i<num_deque.size();++i){
        if(i%100 == 0){cout <<endl;}
        cout<<num_deque[i]<<" ";
    }
    cout<<endl;
}

void
DefiList::test_array(int deque_size){

  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size, deque_max);
  for(size_t i=0; i<num_deque.size();i++){
    cout<<num_deque[i]<<" ";
  }
  cout<<endl;
  for(size_t i=0; i<num_deque.size();i++){
    auto temp = defi_recu::snatofnat(num_deque[i]);
    auto num = defi_recu::natofsnat(temp);
    cout<<num<<" ";
  }
  cout<<endl;

  std::deque<int> one_nums = {2,9,11,23,44};
  slist<snat> one_deque = slist<snat>::sNil(); 
  for(size_t i=0;i<one_nums.size();i++){
    one_deque = defi_recu::AddListTail(defi_recu::snatofnat(one_nums[i]),one_deque);
  }
  slist<snat> two_deque = one_deque;

  one_deque = defi_recu::AddListHead(defi_recu::snatofnat(3), one_deque);
  print_list(one_deque);  cout<<endl;
  one_deque = defi_recu::AddListTail(defi_recu::snatofnat(7), one_deque);
  print_list(one_deque);  cout<<endl;
  one_deque = defi_recu::AddListI(defi_recu::snatofnat(2), defi_recu::snatofnat(1), one_deque);
  print_list(one_deque);  cout<<endl;
  one_deque = defi_recu::DelListHead(one_deque);
  print_list(one_deque);  cout<<endl;
  one_deque = defi_recu::DelListTail(one_deque);
  print_list(one_deque);  cout<<endl;
  one_deque = defi_recu::DelListI(defi_recu::snatofnat(3), one_deque);
  print_list(one_deque);  cout<<endl;
  cout<<endl;

  cout<<defi_recu::SearchList(defi_recu::snatofnat(45), one_deque)<<endl;
  one_deque = defi_recu::Modify1(defi_recu::snatofnat(2), defi_recu::snatofnat(4), one_deque);
  print_list(one_deque);  cout<<endl;
  one_deque = defi_recu::Modify2(defi_recu::snatofnat(0), defi_recu::snatofnat(5), one_deque);
  print_list(one_deque);  cout<<endl;
  one_deque = defi_recu::Reverse(one_deque);
  print_list(one_deque);  cout<<endl;

  slist<snat> app_deque = defi_recu::app(one_deque, two_deque);
  print_list(app_deque);  cout<<endl;

}

void
DefiList::test_deque_move(int size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(size, deque_max);
  // checkRandomDeque(num_deque);
  slist<snat> one_deque = slist<snat>::sNil(); 
  for(size_t i=0;i<num_deque.size();i++){
    one_deque = defi_recu::AddListTail(defi_recu::snatofnat(num_deque[i]),one_deque);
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

void
DefiList::test_AddListHead(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size, deque_max);
  // checkRandomDeque(num_deque);
  snat end_num = defi_recu::snatofnat(num_deque.back());
  num_deque.pop_back();
  slist<snat> snat_deque = slist<snat>::sNil(); 
  for(size_t i=0;i<num_deque.size();i++){
    snat_deque = defi_recu::AddListTail(defi_recu::snatofnat(num_deque[i]),snat_deque);
  }

  slist<snat> copy_list = snat_deque;
  auto copy_start = std::chrono::high_resolution_clock::now();
    copy_list = defi_raw::AddListHead(end_num, copy_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  slist<snat> addr_list = snat_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    addr_list = defi_addr::AddListHead(end_num, addr_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  slist<snat> recu_list = snat_deque;
  auto recu_start = std::chrono::high_resolution_clock::now();
    recu_list = defi_recu::AddListHead(end_num, recu_list);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** move time: " << recu_seconds << " s "<<endl;

  if(theConfig.get_testModel() && theConfig.get_data()){
    print_list(copy_list); cout<<endl;
    print_list(addr_list); cout<<endl;
    print_list(recu_list); cout<<endl;
  }

}

void
DefiList::test_AddListTail(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size, deque_max);
  // checkRandomDeque(num_deque);
  snat end_num = defi_recu::snatofnat(num_deque.back());
  num_deque.pop_back();
  slist<snat> snat_deque = slist<snat>::sNil(); 
  for(size_t i=0;i<num_deque.size();i++){
    snat_deque = defi_recu::AddListTail(defi_recu::snatofnat(num_deque[i]),snat_deque);
  }

  slist<snat> copy_list = snat_deque;
  auto copy_start = std::chrono::high_resolution_clock::now();
    copy_list = defi_raw::AddListTail(end_num, copy_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  slist<snat> addr_list = snat_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    addr_list = defi_addr::AddListTail(end_num, addr_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl; // print_list(addr_list);

  slist<snat> recu_list = snat_deque;
  auto recu_start = std::chrono::high_resolution_clock::now();
    recu_list = defi_recu::AddListTail(end_num, std::move(recu_list));
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** move time: " << recu_seconds << " s "<<endl;

  slist<snat> hand_list = snat_deque;
  auto hand_start = std::chrono::high_resolution_clock::now();
    hand_list = defi_hand::AddListTail(end_num, hand_list);
  auto hand_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // 将 duration 转换为秒  
  double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_testModel() && theConfig.get_data()){
    print_list(copy_list); cout<<endl;
    print_list(addr_list); cout<<endl;
    print_list(recu_list); cout<<endl;
    print_list(hand_list); cout<<endl;
  }


}

void
DefiList::test_AddListI(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size, deque_max);
  int mid_index = deque_size / 2;
  snat snat_index = defi_recu::snatofnat(mid_index);
  // checkRandomDeque(num_deque);
  snat end_num = defi_recu::snatofnat(num_deque.back());
  num_deque.pop_back();
  slist<snat> snat_deque = slist<snat>::sNil(); 
  for(size_t i=0;i<num_deque.size();i++){
    snat_deque = defi_recu::AddListTail(defi_recu::snatofnat(num_deque[i]),snat_deque);
  }

  slist<snat> copy_list = snat_deque;
  auto copy_start = std::chrono::high_resolution_clock::now();
    copy_list = defi_raw::AddListI(snat_index, end_num, copy_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  slist<snat> addr_list = snat_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    addr_list = defi_addr::AddListI(snat_index, end_num, addr_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  slist<snat> recu_list = snat_deque;
  auto recu_start = std::chrono::high_resolution_clock::now();
    recu_list = defi_recu::AddListI(snat_index, end_num, recu_list);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

  slist<snat> hand_list = snat_deque;
  auto hand_start = std::chrono::high_resolution_clock::now();
    hand_list = defi_hand::AddListI(snat_index, end_num, hand_list);
  auto hand_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // 将 duration 转换为秒  
  double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_testModel() && theConfig.get_data()){
    print_list(copy_list); cout<<endl;
    print_list(addr_list); cout<<endl;
    print_list(recu_list); cout<<endl;
    print_list(hand_list); cout<<endl;
  }

}

void
DefiList::test_DelListHead(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size, deque_max);
  // checkRandomDeque(num_deque);
  slist<snat> snat_deque = slist<snat>::sNil(); 
  for(size_t i=0;i<num_deque.size();i++){
    snat_deque = defi_recu::AddListTail(defi_recu::snatofnat(num_deque[i]),snat_deque);
  }

  slist<snat> copy_list = snat_deque;
  auto copy_start = std::chrono::high_resolution_clock::now();
    copy_list = defi_raw::DelListHead(copy_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  slist<snat> addr_list = snat_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    addr_list = defi_addr::DelListHead(addr_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  slist<snat> recu_list = snat_deque;
  auto recu_start = std::chrono::high_resolution_clock::now();
    recu_list = defi_recu::DelListHead(recu_list);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

  slist<snat> hand_list = snat_deque;
  auto hand_start = std::chrono::high_resolution_clock::now();
    hand_list = defi_hand::DelListHead(hand_list);
  auto hand_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // 将 duration 转换为秒  
  double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_testModel() && theConfig.get_data()){
    print_list(copy_list); cout<<endl;
    print_list(addr_list); cout<<endl;
    print_list(recu_list); cout<<endl;
    print_list(hand_list); cout<<endl;
  }

}

void
DefiList::test_DelListTail(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size, deque_max);
  // checkRandomDeque(num_deque);
  slist<snat> snat_deque = slist<snat>::sNil(); 
  for(size_t i=0;i<num_deque.size();i++){
    snat_deque = defi_recu::AddListTail(defi_recu::snatofnat(num_deque[i]),snat_deque);
  }

  slist<snat> copy_list = snat_deque;
  auto copy_start = std::chrono::high_resolution_clock::now();
    copy_list = defi_raw::DelListTail(copy_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  slist<snat> addr_list = snat_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    addr_list = defi_addr::DelListTail(addr_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  slist<snat> recu_list = snat_deque;
  auto recu_start = std::chrono::high_resolution_clock::now();
    recu_list = defi_recu::DelListTail(recu_list);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** move time: " << recu_seconds << " s "<<endl;

  slist<snat> hand_list = snat_deque;
  auto hand_start = std::chrono::high_resolution_clock::now();
    hand_list = defi_hand::DelListTail(hand_list);
  auto hand_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // 将 duration 转换为秒  
  double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_testModel() && theConfig.get_data()){
    print_list(copy_list);  cout<<endl;
    print_list(addr_list);  cout<<endl;
    print_list(recu_list);  cout<<endl;
    print_list(hand_list);  cout<<endl;
  }

}

void
DefiList::test_DelListI(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size, deque_max);
  int mid_index = deque_size / 2;
  snat snat_index = defi_recu::snatofnat(mid_index);
  // checkRandomDeque(num_deque);
  slist<snat> snat_deque = slist<snat>::sNil(); 
  for(size_t i=0;i<num_deque.size();i++){
    snat_deque = defi_recu::AddListTail(defi_recu::snatofnat(num_deque[i]),snat_deque);
  }

  slist<snat> copy_list = snat_deque;
  auto copy_start = std::chrono::high_resolution_clock::now();
    copy_list = defi_raw::DelListI(snat_index, copy_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  slist<snat> addr_list = snat_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    addr_list = defi_addr::DelListI(snat_index, addr_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  slist<snat> recu_list = snat_deque;
  auto recu_start = std::chrono::high_resolution_clock::now();
    recu_list = defi_recu::DelListI(snat_index, recu_list);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

  slist<snat> hand_list = snat_deque;
  auto hand_start = std::chrono::high_resolution_clock::now();
    hand_list = defi_hand::DelListI(snat_index, hand_list);
  auto hand_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // 将 duration 转换为秒  
  double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_testModel() && theConfig.get_data()){
    print_list(copy_list); cout<<endl;
    print_list(addr_list); cout<<endl;
    print_list(recu_list); cout<<endl;
    print_list(hand_list); cout<<endl;
  }

}

void
DefiList::test_change(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size, deque_max);
  int mid_index = deque_size / 2;
  snat snat_index = defi_recu::snatofnat(mid_index);
  // checkRandomDeque(num_deque);
  snat end_num = defi_recu::snatofnat(num_deque.back());
  num_deque.pop_back();
  slist<snat> snat_deque = slist<snat>::sNil(); 
  for(size_t i=0;i<num_deque.size();i++){
    snat_deque = defi_recu::AddListTail(defi_recu::snatofnat(num_deque[i]),snat_deque);
  }

  slist<snat> copy_list = snat_deque;
  auto copy_start = std::chrono::high_resolution_clock::now();
    copy_list = defi_raw::Modify2(snat_index, end_num, copy_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  slist<snat> addr_list = snat_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    addr_list = defi_addr::Modify2(snat_index, end_num, addr_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  slist<snat> recu_list = snat_deque;
  auto recu_start = std::chrono::high_resolution_clock::now();
    recu_list = defi_recu::Modify2(snat_index, end_num, recu_list);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

  slist<snat> hand_list = snat_deque;
  auto hand_start = std::chrono::high_resolution_clock::now();
    hand_list = defi_hand::Modify2(snat_index, end_num, hand_list);
  auto hand_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // 将 duration 转换为秒  
  double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_testModel() && theConfig.get_data()){
    print_list(copy_list); cout<<endl;
    print_list(addr_list); cout<<endl;
    print_list(recu_list); cout<<endl;
    print_list(hand_list); cout<<endl;
  }
}

void
DefiList::test_search(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size, deque_max);
  // checkRandomDeque(num_deque);
  snat end_num = defi_recu::snatofnat(num_deque.back());
  num_deque.pop_back();
  slist<snat> snat_deque = slist<snat>::sNil(); 
  for(size_t i=0;i<num_deque.size();i++){
    snat_deque = defi_recu::AddListTail(defi_recu::snatofnat(num_deque[i]),snat_deque);
  }

  slist<snat> copy_list = snat_deque;
  auto copy_start = std::chrono::high_resolution_clock::now();
    defi_raw::SearchList(end_num, copy_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  slist<snat> addr_list = snat_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    defi_addr::SearchList(end_num, addr_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  slist<snat> recu_list = snat_deque;
  auto recu_start = std::chrono::high_resolution_clock::now();
    defi_recu::SearchList(end_num, recu_list);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** move time: " << recu_seconds << " s "<<endl;

  slist<snat> hand_list = snat_deque;
  auto hand_start = std::chrono::high_resolution_clock::now();
    defi_hand::SearchList(end_num, hand_list);
  auto hand_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // 将 duration 转换为秒  
  double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_testModel() && theConfig.get_data()){
    print_list(copy_list); cout<<endl;
    print_list(addr_list); cout<<endl;
    print_list(recu_list); cout<<endl;
    print_list(hand_list); cout<<endl;
  }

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
  for(size_t i=0;i<one_deque.size();i++){
    snat_deque_one = defi_recu::AddListTail(defi_recu::snatofnat(one_deque[i]),snat_deque_one);
    snat_deque_two = defi_recu::AddListTail(defi_recu::snatofnat(two_deque[i]),snat_deque_two);
  }

  auto copy_start = std::chrono::high_resolution_clock::now();
    slist<snat> copy_list = defi_raw::app(snat_deque_one, snat_deque_two);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  auto addr_start = std::chrono::high_resolution_clock::now();
    slist<snat> addr_list = defi_addr::app(snat_deque_one, snat_deque_two);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;
  
  auto recu_start = std::chrono::high_resolution_clock::now();
    slist<snat> recu_list = defi_recu::app(snat_deque_one, snat_deque_two);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** move time: " << recu_seconds << " s "<<endl;

  auto hand_start = std::chrono::high_resolution_clock::now();
    slist<snat> hand_list = defi_hand::app(snat_deque_one, snat_deque_two);
  auto hand_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // 将 duration 转换为秒  
  double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_testModel() && theConfig.get_data()){
    print_list(copy_list); cout<<endl;
    print_list(addr_list); cout<<endl;
    print_list(recu_list); cout<<endl;
    print_list(hand_list); cout<<endl;
  }
}

void
DefiList::test_reverse(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size, deque_max);
  // checkRandomDeque(num_deque);
  slist<snat> snat_deque = slist<snat>::sNil(); 
  for(size_t i=0;i<num_deque.size();i++){
    snat_deque = defi_recu::AddListTail(defi_recu::snatofnat(num_deque[i]),snat_deque);
  }

  slist<snat> copy_list = snat_deque;
  auto copy_start = std::chrono::high_resolution_clock::now();
    copy_list = defi_raw::Reverse(copy_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  slist<snat> addr_list = snat_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    addr_list = defi_addr::Reverse(addr_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  slist<snat> recu_list = snat_deque;
  auto recu_start = std::chrono::high_resolution_clock::now();
    recu_list = defi_recu::Reverse(recu_list);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  // 将 duration 转换为秒  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** move time: " << recu_seconds << " s "<<endl;

  slist<snat> hand_list = snat_deque;
  auto hand_start = std::chrono::high_resolution_clock::now();
    hand_list = defi_hand::Reverse(hand_list);
  auto hand_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
  // 将 duration 转换为秒  
  double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_testModel() && theConfig.get_data()){
    print_list(copy_list); cout<<endl;
    print_list(addr_list); cout<<endl;
    print_list(recu_list); cout<<endl;
    print_list(hand_list); cout<<endl;
  }
}

