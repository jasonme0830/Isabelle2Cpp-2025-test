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

  auto copy_start = std::chrono::high_resolution_clock::now();
    auto copy_list = list_raw::AddListHead(end_num, num_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  auto elapsed_1 = std::chrono::duration_cast<std::chrono::nanoseconds>(copy_end - copy_start);
  std::cout << "*** raw   time: " << elapsed_1.count() << "  ns "<<endl;

  auto addr_start = std::chrono::high_resolution_clock::now();
    auto res_addr = list_after::AddListHead(end_num, num_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  auto elapsed_2 = std::chrono::duration_cast<std::chrono::nanoseconds>(addr_end - addr_start);  
  std::cout << "*** after time: " << elapsed_2.count() << "  ns "<<endl;

  auto recu_start = std::chrono::high_resolution_clock::now();
    auto res_recu = deque_after::AddListHead(end_num, num_deque);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  auto elapsed_3 = std::chrono::duration_cast<std::chrono::nanoseconds>(recu_end - recu_start);  
  std::cout << "*** deque time: " << elapsed_3.count() << "  ns "<<endl;


  if(theConfig.get_data() == 0){
    print_list(num_list);
    print_list(copy_list);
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
  auto elapsed_1 = std::chrono::duration_cast<std::chrono::nanoseconds>(copy_end - copy_start);
  std::cout << "*** raw   time: " << elapsed_1.count() << "  ns "<<endl;

  auto addr_start = std::chrono::high_resolution_clock::now();
    auto res_addr = list_after::AddListTail(end_num, num_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  auto elapsed_2 = std::chrono::duration_cast<std::chrono::nanoseconds>(addr_end - addr_start);
  std::cout << "*** after time: " << elapsed_2.count() << "  ns "<<endl;

  auto recu_start = std::chrono::high_resolution_clock::now();
    auto res_recu = deque_after::AddListTail(end_num, num_deque);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  auto elapsed_3 = std::chrono::duration_cast<std::chrono::nanoseconds>(recu_end - recu_start);
  std::cout << "*** deque time: " << elapsed_3.count() << "  ns "<<endl;


  if(theConfig.get_data() == 0){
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
  auto elapsed_1 = std::chrono::duration_cast<std::chrono::nanoseconds>(copy_end - copy_start);
  std::cout << "*** raw   time: " << elapsed_1.count() << "  ns "<<endl;

  auto addr_start = std::chrono::high_resolution_clock::now();
    auto res_addr = list_after::AddListI(mid_index, end_num, num_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  auto elapsed_2 = std::chrono::duration_cast<std::chrono::nanoseconds>(addr_end - addr_start);
  std::cout << "*** after time: " << elapsed_2.count() << "  ns "<<endl;

  auto recu_start = std::chrono::high_resolution_clock::now();
    auto res_recu = deque_after::AddListI(mid_index, end_num, num_deque);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  auto elapsed_3 = std::chrono::duration_cast<std::chrono::nanoseconds>(recu_end - recu_start);
  std::cout << "*** deque time: " << elapsed_3.count() << "  ns "<<endl;


  if(theConfig.get_data() == 0){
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
  auto elapsed_1 = std::chrono::duration_cast<std::chrono::nanoseconds>(copy_end - copy_start);
  std::cout << "*** raw   time: " << elapsed_1.count() << "  ns "<<endl;

  auto addr_start = std::chrono::high_resolution_clock::now();
    auto res_addr = list_after::DelListHead(num_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  auto elapsed_2 = std::chrono::duration_cast<std::chrono::nanoseconds>(addr_end - addr_start);
  std::cout << "*** after time: " << elapsed_2.count() << "  ns "<<endl;

  auto recu_start = std::chrono::high_resolution_clock::now();
    auto res_recu = deque_after::DelListHead(num_deque);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  auto elapsed_3 = std::chrono::duration_cast<std::chrono::nanoseconds>(recu_end - recu_start);
  std::cout << "*** deque time: " << elapsed_3.count() << "  ns "<<endl;


  if(theConfig.get_data() == 0){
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
  auto elapsed_1 = std::chrono::duration_cast<std::chrono::nanoseconds>(copy_end - copy_start);
  std::cout << "*** raw   time: " << elapsed_1.count() << "  ns "<<endl;

  auto addr_start = std::chrono::high_resolution_clock::now();
    auto res_addr = list_after::DelListTail(num_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  auto elapsed_2 = std::chrono::duration_cast<std::chrono::nanoseconds>(addr_end - addr_start);
  std::cout << "*** after time: " << elapsed_2.count() << "  ns "<<endl;

  auto recu_start = std::chrono::high_resolution_clock::now();
    auto res_recu = deque_after::DelListTail(num_deque);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  auto elapsed_3 = std::chrono::duration_cast<std::chrono::nanoseconds>(recu_end - recu_start); 
  std::cout << "*** deque time: " << elapsed_3.count() << "  ns "<<endl;


  if(theConfig.get_data() == 0){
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
  auto elapsed_1 = std::chrono::duration_cast<std::chrono::nanoseconds>(copy_end - copy_start);
  std::cout << "*** raw   time: " << elapsed_1.count() << "  ns "<<endl;

  auto addr_start = std::chrono::high_resolution_clock::now();
    auto res_addr = list_after::DelListI(mid_index, num_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  auto elapsed_2 = std::chrono::duration_cast<std::chrono::nanoseconds>(addr_end - addr_start); 
  std::cout << "*** after time: " << elapsed_2.count() << "  ns "<<endl;

  auto recu_start = std::chrono::high_resolution_clock::now();
    auto res_recu = deque_after::DelListI(mid_index, num_deque);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  auto elapsed_3 = std::chrono::duration_cast<std::chrono::nanoseconds>(recu_end - recu_start);
  std::cout << "*** deque time: " << elapsed_3.count() << "  ns "<<endl;


  if(theConfig.get_data() == 0){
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
  auto elapsed_1 = std::chrono::duration_cast<std::chrono::nanoseconds>(copy_end - copy_start);
  std::cout << "*** raw   time: " << elapsed_1.count() << "  ns "<<endl;

  auto addr_start = std::chrono::high_resolution_clock::now();
    bool res_addr = list_after::SearchList(num_deque[mid_index], num_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  auto elapsed_2 = std::chrono::duration_cast<std::chrono::nanoseconds>(addr_end - addr_start);
  std::cout << "*** after time: " << elapsed_2.count() << "  ns "<<endl;

  auto recu_start = std::chrono::high_resolution_clock::now();
    bool res_recu = deque_after::SearchList(num_deque[mid_index], num_deque);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  auto elapsed_3 = std::chrono::duration_cast<std::chrono::nanoseconds>(recu_end - recu_start);
  std::cout << "*** deque time: " << elapsed_3.count() << "  ns "<<endl;


  // cout<<res_raw<<res_addr<<res_recu<<res_hand<<endl;
  cout<<"goal: " <<num_deque[mid_index] <<"   res: " << res_addr<<" "<<res_recu<<endl;
  if(theConfig.get_data() == 0){
    print_list(num_list);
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
  auto elapsed_1 = std::chrono::duration_cast<std::chrono::nanoseconds>(copy_end - copy_start);
  std::cout << "*** raw   time: " << elapsed_1.count() << "  ns "<<endl;

  auto addr_start = std::chrono::high_resolution_clock::now();
    auto res_addr = list_after::ModifyValue(num_deque[mid_index], uint64_t(0), num_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  auto elapsed_2 = std::chrono::duration_cast<std::chrono::nanoseconds>(addr_end - addr_start);
  std::cout << "*** after time: " << elapsed_2.count() << "  ns "<<endl;

  auto recu_start = std::chrono::high_resolution_clock::now();
    auto res_recu = deque_after::ModifyValue(num_deque[mid_index], uint64_t(0), num_deque);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  auto elapsed_3 = std::chrono::duration_cast<std::chrono::nanoseconds>(recu_end - recu_start);
  std::cout << "*** deque time: " << elapsed_3.count() << "  ns "<<endl;


  if(theConfig.get_data() == 0){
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
  auto elapsed_1 = std::chrono::duration_cast<std::chrono::nanoseconds>(copy_end - copy_start);
  std::cout << "*** raw   time: " << elapsed_1.count() << "  ns "<<endl;

  auto addr_start = std::chrono::high_resolution_clock::now();
    auto res_addr = list_after::ModifyIndex(mid_index, uint64_t(0), num_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  auto elapsed_2 = std::chrono::duration_cast<std::chrono::nanoseconds>(addr_end - addr_start);
  std::cout << "*** after time: " << elapsed_2.count() << "  ns "<<endl;

  auto recu_start = std::chrono::high_resolution_clock::now();
    auto res_recu = deque_after::ModifyIndex(mid_index, uint64_t(0), num_deque);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  auto elapsed_3 = std::chrono::duration_cast<std::chrono::nanoseconds>(recu_end - recu_start); 
  std::cout << "*** deque time: " << elapsed_3.count() << "  ns "<<endl;


  if(theConfig.get_data() == 0){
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
  auto elapsed_1 = std::chrono::duration_cast<std::chrono::nanoseconds>(copy_end - copy_start);
  std::cout << "*** raw   time: " << elapsed_1.count() << "  ns "<<endl;

  auto addr_start = std::chrono::high_resolution_clock::now();
  auto res_addr = list_after::app(num_list_one, num_list_two);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  auto elapsed_2 = std::chrono::duration_cast<std::chrono::nanoseconds>(addr_end - addr_start);
  std::cout << "*** after time: " << elapsed_2.count() << "  ns "<<endl;


  auto recu_start = std::chrono::high_resolution_clock::now();
    auto res_recu = deque_after::app(num_deque_one, num_deque_two);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  auto elapsed_3 = std::chrono::duration_cast<std::chrono::nanoseconds>(recu_end - recu_start);
  std::cout << "*** deque time: " << elapsed_3.count() << "  ns "<<endl;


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
  auto elapsed_1 = std::chrono::duration_cast<std::chrono::nanoseconds>(copy_end - copy_start);
  std::cout << "*** raw   time: " << elapsed_1.count() << "  ns "<<endl;

  auto addr_start = std::chrono::high_resolution_clock::now();
    auto res_addr = list_after::Reverse(num_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  auto elapsed_2 = std::chrono::duration_cast<std::chrono::nanoseconds>(addr_end - addr_start);
  std::cout << "*** after time: " << elapsed_2.count() << "  ns "<<endl;

  auto recu_start = std::chrono::high_resolution_clock::now();
    auto res_recu = deque_after::Reverse(std::move(num_deque));
  auto recu_end = std::chrono::high_resolution_clock::now();  
  auto elapsed_3 = std::chrono::duration_cast<std::chrono::nanoseconds>(recu_end - recu_start);
  std::cout << "*** deque time: " << elapsed_3.count() << "  ns "<<endl;


  if(theConfig.get_data() == 0){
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
  auto elapsed_1 = std::chrono::duration_cast<std::chrono::nanoseconds>(copy_end - copy_start); 
  std::cout << "*** raw   time: " << elapsed_1.count() << "  ns "<<endl;

  // std::deque<std::uint64_t> auto res_addr = num_deque;
  auto addr_start = std::chrono::high_resolution_clock::now();
    auto res_addr = list_after::Reverse2(num_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  auto elapsed_2 = std::chrono::duration_cast<std::chrono::nanoseconds>(addr_end - addr_start);
  std::cout << "*** after time: " << elapsed_2.count() << "  ns "<<endl;

  auto recu_start = std::chrono::high_resolution_clock::now();
    auto res_recu = deque_after::Reverse2(num_deque);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  auto elapsed_3 = std::chrono::duration_cast<std::chrono::nanoseconds>(recu_end - recu_start);
  std::cout << "*** deque time: " << elapsed_3.count() << "  ns "<<endl;


  if(theConfig.get_data() == 0){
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
  auto elapsed_1 = std::chrono::duration_cast<std::chrono::nanoseconds>(copy_end - copy_start);
  std::cout << "*** raw   time: " << elapsed_1.count() << "  ns "<<endl;

  auto addr_start = std::chrono::high_resolution_clock::now();
    auto res_addr = list_after::Insert(end_num, num_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  auto elapsed_2 = std::chrono::duration_cast<std::chrono::nanoseconds>(addr_end - addr_start);
  std::cout << "*** after time: " << elapsed_2.count() << "  ns "<<endl;

  auto recu_start = std::chrono::high_resolution_clock::now();
    auto res_recu = deque_after::Insert(end_num, num_deque);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  auto elapsed_3 = std::chrono::duration_cast<std::chrono::nanoseconds>(recu_end - recu_start);
  std::cout << "*** deque time: " << elapsed_3.count() << "  ns "<<endl;


  if(theConfig.get_data() == 0){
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
  auto elapsed_1 = std::chrono::duration_cast<std::chrono::nanoseconds>(copy_end - copy_start);
  std::cout << "*** raw   time: " << elapsed_1.count() << "  ns "<<endl;

  auto addr_start = std::chrono::high_resolution_clock::now();
    auto res_addr = list_after::InsertSort(num_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  auto elapsed_2 = std::chrono::duration_cast<std::chrono::nanoseconds>(addr_end - addr_start);
  std::cout << "*** after time: " << elapsed_2.count() << "  ns "<<endl;

  auto recu_start = std::chrono::high_resolution_clock::now();
    auto res_recu = deque_after::InsertSort(num_deque);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  auto elapsed_3 = std::chrono::duration_cast<std::chrono::nanoseconds>(recu_end - recu_start);
  std::cout << "*** deque time: " << elapsed_3.count() << "  ns "<<endl;


  if(theConfig.get_data() == 0){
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
  auto elapsed_1 = std::chrono::duration_cast<std::chrono::nanoseconds>(copy_end - copy_start);
  std::cout << "*** raw   time: " << elapsed_1.count() << "  ns "<<endl;

  auto addr_start = std::chrono::high_resolution_clock::now();
  auto res_addr = list_after::MergeSort(num_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  auto elapsed_2 = std::chrono::duration_cast<std::chrono::nanoseconds>(addr_end - addr_start);
  std::cout << "*** after time: " << elapsed_2.count() << "  ns "<<endl;

  auto recu_start = std::chrono::high_resolution_clock::now();
    auto res_recu = deque_after::MergeSort(num_deque);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  auto elapsed_3 = std::chrono::duration_cast<std::chrono::nanoseconds>(recu_end - recu_start);
  std::cout << "*** deque time: " << elapsed_3.count() << "  ns "<<endl;


  if(theConfig.get_data() == 0){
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
  // std::uint64_t goal = num_deque[mid_index];
  std::sort(num_deque.begin(), num_deque.end());
  // checkRandomDeque(num_deque);
  std::list<std::uint64_t> num_list = DequeToList(num_deque);

  auto copy_start = std::chrono::high_resolution_clock::now();
    for(auto goal : num_deque){
      list_raw::bs(goal, num_list);
    }
    // auto res_copy = list_raw::bs(goal, num_list);
  auto copy_end = std::chrono::high_resolution_clock::now();  
  auto elapsed_1 = std::chrono::duration_cast<std::chrono::nanoseconds>(copy_end - copy_start);
  std::cout << "*** raw   time: " << elapsed_1.count()/num_deque.size() << "  ns "<<endl;

  auto addr_start = std::chrono::high_resolution_clock::now();
    for(auto goal : num_deque){
      list_after::bs(goal, num_list);
    }
    // auto res_addr = list_after::bs(goal, num_list);
  auto addr_end = std::chrono::high_resolution_clock::now();  
  auto elapsed_2 = std::chrono::duration_cast<std::chrono::nanoseconds>(addr_end - addr_start);
  std::cout << "*** after time: " << elapsed_2.count()/num_deque.size() << "  ns "<<endl;

  auto recu_start = std::chrono::high_resolution_clock::now();
    for(auto goal : num_deque){
      deque_after::bs(goal, num_deque);
    }
    // auto res_recu = deque_after::bs(goal, num_deque);
  auto recu_end = std::chrono::high_resolution_clock::now();  
  auto elapsed_3 = std::chrono::duration_cast<std::chrono::nanoseconds>(recu_end - recu_start); 
  std::cout << "*** deque time: " << elapsed_3.count()/num_deque.size() << "  ns "<<endl;


  // cout << "goal: " << goal << "   res index: " << res_addr.value() << " " << res_recu.value() << endl;
  if(theConfig.get_data() == 0){
    print_list(num_list);
    // print_list(num_list);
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

