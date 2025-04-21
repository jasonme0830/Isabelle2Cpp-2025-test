#include "gen_code/list_func.hpp"
#include "call.hpp"

std::deque<std::uint64_t>
TestList::receive_deque(std::deque<std::uint64_t> exam)
{
  return exam;
}

std::deque<std::uint64_t> 
TestList::generateRandomNumbers(int count) {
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
TestList::DequeToList(std::deque<uint64_t> &deques){
  std::list<std::uint64_t> randomNumbers;
  for(int num : deques){
    randomNumbers.push_back(num);
  }
  return randomNumbers;
}
void
TestList::checkRandomDeque(const std::deque<std::uint64_t> &num_deque)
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
TestList::print_list(const list<T1> &num_list)
{
    for(auto num : num_list){
        cout<<num<<" ";
    }
    cout<<endl;
}
template<typename T1>
void
TestList::print_deque(const deque<T1> &num_deque)
{
    for(auto num : num_deque){
        cout<<num<<" ";
    }
    cout<<endl;
}

void
TestList::test_AddListHead(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  // checkRandomDeque(num_deque);
  std::uint64_t end_num = num_deque.back();
  num_deque.pop_back();
  std::list<std::uint64_t> num_list = DequeToList(num_deque);

  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 

  auto copy_start = std::chrono::high_resolution_clock::now();
    auto copy_list = list_raw::AddListHead(end_num, num_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  auto addr_start = std::chrono::high_resolution_clock::now();
    auto res_addr = list_after::AddListHead(end_num, num_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  auto recu_start = std::chrono::high_resolution_clock::now();
    auto res_recu = deque_after::AddListHead(end_num, num_deque);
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
TestList::test_AddListTail(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  // checkRandomDeque(num_deque);
  std::uint64_t end_num = num_deque.back();
  num_deque.pop_back();
  std::list<std::uint64_t> num_list = DequeToList(num_deque);

  auto copy_start = std::chrono::high_resolution_clock::now();
    auto copy_list = list_raw::AddListTail(end_num, num_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  auto addr_start = std::chrono::high_resolution_clock::now();
    auto res_addr = list_after::AddListTail(end_num, num_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  auto recu_start = std::chrono::high_resolution_clock::now();
    auto res_recu = deque_after::AddListTail(end_num, num_deque);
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
TestList::test_AddListI(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  uint64_t mid_index = deque_size / 2;
  uint64_t end_num = num_deque.back();
  num_deque.pop_back();
  // checkRandomDeque(num_deque);
  std::list<std::uint64_t> num_list = DequeToList(num_deque);

  auto copy_start = std::chrono::high_resolution_clock::now();
    auto copy_list = list_raw::AddListI(mid_index, end_num, num_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  auto addr_start = std::chrono::high_resolution_clock::now();
    auto res_addr = list_after::AddListI(mid_index, end_num, num_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  auto recu_start = std::chrono::high_resolution_clock::now();
    auto res_recu = deque_after::AddListI(mid_index, end_num, num_deque);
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
TestList::test_DelListHead(int deque_size)
{

  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  // checkRandomDeque(num_deque);
  std::list<std::uint64_t> num_list = DequeToList(num_deque);

  auto copy_start = std::chrono::high_resolution_clock::now();
    auto copy_list = list_raw::DelListHead(num_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  auto addr_start = std::chrono::high_resolution_clock::now();
    auto res_addr = list_after::DelListHead(num_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  auto recu_start = std::chrono::high_resolution_clock::now();
    auto res_recu = deque_after::DelListHead(num_deque);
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
TestList::test_DelListTail(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  // checkRandomDeque(num_deque);
  std::list<std::uint64_t> num_list = DequeToList(num_deque);

  auto copy_start = std::chrono::high_resolution_clock::now();
    auto copy_list = list_raw::DelListTail(num_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  auto addr_start = std::chrono::high_resolution_clock::now();
    auto res_addr = list_after::DelListTail(num_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  auto recu_start = std::chrono::high_resolution_clock::now();
    auto res_recu = deque_after::DelListTail(num_deque);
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
TestList::test_DelListI(int deque_size)
{

  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  uint64_t mid_index = deque_size / 2;
  // checkRandomDeque(num_deque);
  std::list<std::uint64_t> num_list = DequeToList(num_deque);

  auto copy_start = std::chrono::high_resolution_clock::now();
    auto copy_list = list_raw::DelListI(mid_index, num_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  auto addr_start = std::chrono::high_resolution_clock::now();
    auto res_addr = list_after::DelListI(mid_index, num_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;   
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  auto recu_start = std::chrono::high_resolution_clock::now();
    auto res_recu = deque_after::DelListI(mid_index, num_deque);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;   
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();   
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
TestList::test_SearchList(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  size_t mid_index = deque_size / 2;
  // checkRandomDeque(num_deque);
  std::list<std::uint64_t> num_list = DequeToList(num_deque);

  auto copy_start = std::chrono::high_resolution_clock::now();
    bool res_raw = list_raw::SearchList(num_deque[mid_index], num_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  auto addr_start = std::chrono::high_resolution_clock::now();
    bool res_addr = list_after::SearchList(num_deque[mid_index], num_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;   
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  auto recu_start = std::chrono::high_resolution_clock::now();
    bool res_recu = deque_after::SearchList(num_deque[mid_index], num_deque);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;   
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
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
TestList::test_ModifyValue(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  uint64_t mid_index = deque_size / 2; 
  // checkRandomDeque(num_deque);
  std::list<std::uint64_t> num_list = DequeToList(num_deque);

  auto copy_start = std::chrono::high_resolution_clock::now();
    auto copy_list = list_raw::ModifyValue(num_deque[mid_index], uint64_t(0), num_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  auto addr_start = std::chrono::high_resolution_clock::now();
    auto res_addr = list_after::ModifyValue(num_deque[mid_index], uint64_t(0), num_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  auto recu_start = std::chrono::high_resolution_clock::now();
    auto res_recu = deque_after::ModifyValue(num_deque[mid_index], uint64_t(0), num_deque);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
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
TestList::test_ModifyIndex(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  uint64_t mid_index = deque_size / 2; 
  // checkRandomDeque(num_deque);
  std::list<std::uint64_t> num_list = DequeToList(num_deque);

  auto copy_start = std::chrono::high_resolution_clock::now();
    auto copy_list = list_raw::ModifyIndex(mid_index, uint64_t(0), num_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  // std::deque<std::uint64_t> auto res_addr = num_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    auto res_addr = list_after::ModifyIndex(mid_index, uint64_t(0), num_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;   
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  auto recu_start = std::chrono::high_resolution_clock::now();
    auto res_recu = deque_after::ModifyIndex(mid_index, uint64_t(0), num_deque);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;   
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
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
TestList::test_App(int deque_size)
{
   std::deque<std::uint64_t> num_deque_one = generateRandomNumbers(deque_size/2);
   std::deque<std::uint64_t> num_deque_two = generateRandomNumbers(deque_size/2);
  // checkRandomDeque(num_deque);
  std::list<std::uint64_t> num_list_one = DequeToList(num_deque_one);
  std::list<std::uint64_t> num_list_two = DequeToList(num_deque_two);

  auto copy_start = std::chrono::high_resolution_clock::now();
    auto copy_list = list_raw::app(num_list_one, num_list_two);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  auto addr_start = std::chrono::high_resolution_clock::now();
  auto res_addr = list_after::app(num_list_one, num_list_two);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 

  auto recu_start = std::chrono::high_resolution_clock::now();
    auto res_recu = deque_after::app(num_deque_one, num_deque_two);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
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
TestList::test_Reverse(int deque_size)
{
   std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  // checkRandomDeque(num_deque);
  std::list<std::uint64_t> num_list = DequeToList(num_deque);

  auto copy_start = std::chrono::high_resolution_clock::now();
    auto copy_list = list_raw::Reverse(num_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  auto addr_start = std::chrono::high_resolution_clock::now();
    auto res_addr = list_after::Reverse(num_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;   
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  auto recu_start = std::chrono::high_resolution_clock::now();
    auto res_recu = deque_after::Reverse(std::move(num_deque));
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;   
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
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
TestList::test_Reverse2(int deque_size)
{
   std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  // checkRandomDeque(num_deque);
  std::list<std::uint64_t> num_list = DequeToList(num_deque);

  auto copy_start = std::chrono::high_resolution_clock::now();
    auto copy_list = list_raw::Reverse2(num_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  // std::deque<std::uint64_t> auto res_addr = num_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    auto res_addr = list_after::Reverse2(num_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  // 将 duration 转换为秒  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  auto recu_start = std::chrono::high_resolution_clock::now();
    auto res_recu = deque_after::Reverse2(num_deque);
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
TestList::test_Insert(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  // checkRandomDeque(num_deque);
  std::uint64_t end_num = num_deque.back();
  num_deque.pop_back();
  std::sort(num_deque.begin(), num_deque.end());
  std::list<std::uint64_t> num_list = DequeToList(num_deque);

  auto copy_start = std::chrono::high_resolution_clock::now();
    auto copy_list = list_raw::Insert(end_num, num_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  auto addr_start = std::chrono::high_resolution_clock::now();
    auto res_addr = list_after::Insert(end_num, num_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;   
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();    
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  auto recu_start = std::chrono::high_resolution_clock::now();
    auto res_recu = deque_after::Insert(end_num, num_deque);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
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
TestList::test_InsertSort(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  // checkRandomDeque(num_deque);
  std::list<std::uint64_t> num_list = DequeToList(num_deque);

  auto copy_start = std::chrono::high_resolution_clock::now();
    auto copy_list = list_raw::InsertSort(num_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  auto addr_start = std::chrono::high_resolution_clock::now();
    auto res_addr = list_after::InsertSort(num_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  auto recu_start = std::chrono::high_resolution_clock::now();
    auto res_recu = deque_after::InsertSort(num_deque);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;   
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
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
TestList::test_MergeSort(int deque_size)
{
   std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  // checkRandomDeque(num_deque);
  std::list<std::uint64_t> num_list = DequeToList(num_deque);

  auto copy_start = std::chrono::high_resolution_clock::now();
    auto copy_list = list_raw::MergeSort(num_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  auto addr_start = std::chrono::high_resolution_clock::now();
  auto res_addr = list_after::MergeSort(num_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();   
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 

  auto recu_start = std::chrono::high_resolution_clock::now();
    auto res_recu = deque_after::MergeSort(num_deque);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();   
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
TestList::test_Bs(int deque_size)
{
  std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
  size_t mid_index = deque_size / 2;
  std::uint64_t goal = num_deque[mid_index];
  std::sort(num_deque.begin(), num_deque.end());
  // checkRandomDeque(num_deque);
  std::list<std::uint64_t> num_list = DequeToList(num_deque);

  auto copy_start = std::chrono::high_resolution_clock::now();
    auto res_copy = list_raw::bs(num_deque[mid_index], num_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
  // 将 duration 转换为秒  
  double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
  // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

  auto addr_start = std::chrono::high_resolution_clock::now();
    auto res_addr = list_after::bs(goal, num_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> addr_elapsed = addr_end - addr_start;   
  double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();   
  std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
  std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

  auto recu_start = std::chrono::high_resolution_clock::now();
    auto res_recu = deque_after::bs(goal, num_deque);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
  double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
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
TestList::test_deque_move(int deque_size)
{
  
}

void
TestList::test_list_func(int deque_size)
{

}

