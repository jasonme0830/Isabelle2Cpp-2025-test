// #pragma once

// #include <chrono> //用于获取程序段运行的时间
// #include <iomanip> // 用于 setprecision 和 fixed，获取精确的时间而不是科学计数法
// #include <iostream>
// #include <string>
// #include <random>
// #include <type_traits> //获取引用指向的地址

// #include "rule/list.hpp"

// class RuleList{

//   bool copy;
//   bool linklist;
//   int float_size = 18;
  
//   template<typename T1>
//   void print_list(const std::deque<T1> &);
//   std::deque<int> receive_deque(std::deque<int>);

//   std::deque<int> generateRandomNumbers(int);
//   void checkRandomDeque(const std::deque<int>&);


// public:
//   RuleList(){
//       copy = false;
//       linklist = false;
//   }

//   void test_linklist();
//   void test_array();
//   void test_deque_move();

//   void test_AddListHead(int);
//   void test_AddListTail(int);
//   void test_AddListI(int);
//   void test_DelListHead(int);
//   void test_DelListTail(int);
//   void test_DelListI(int);
//   void test_change(int);
//   void test_search(int);

//   void test_app(int);
//   void test_reverse(int);
//   void test_mergeSort(int);
// };


// template<typename T>
// void getListIntByIndex(DoublyLinkedList<T> list_three, int TEST_INDEX){

//     cout<<list_three.getSize()<<endl;
//     cout<<"test move data right: "<<list_three.getByIndex(TEST_INDEX)->data<<endl;
// }
// template<typename T1>
// void RuleList::print_list(const std::deque<T1> &argu){
//     for(int i=0;i<argu.size();i++){
//         cout<<argu[i]<<" ";
//     }
//     cout<<endl;
// }
// std::deque<int>
// RuleList::receive_deque(std::deque<int> exam)
// {
//   return exam;
// }

// std::deque<int> 
// RuleList::generateRandomNumbers(int count) {
//     std::deque<int> randomNumbers;
//     // randomNumbers.reserve(count); // 预分配空间以避免多次分配和重新分配

//     // 定义随机数生成器
//     std::random_device rd;
//     std::mt19937 gen(rd());
    
//     // 定义随机数分布范围，这里使用均匀分布
//     std::uniform_int_distribution<> dis(1, count); // 生成1到n之间的随机数

//     // 生成随机数并添加到向量中
//     for (int i = 0; i < count; ++i) {
//         randomNumbers.push_back(dis(gen));
//     }

//     return randomNumbers;
// }
// void
// RuleList::checkRandomDeque(const std::deque<int> &num_deque)
// {
//     cout<<"Size: "<<num_deque.size()<<endl;
//     for(int i=0; i<num_deque.size();++i){
//         if(i%100 == 0){cout <<endl;}
//         cout<<num_deque[i]<<" ";
//     }
//     cout<<endl;
// }

// void
// RuleList::test_array(){
//     std::deque<int> one_deque = {2,9,11,23,44};
//     std::deque<int> two_deque = {99,89,72,77,81};

//     one_deque = list_recu::AddListHead(3, one_deque);
//     print_list(one_deque);
//     one_deque = list_recu::AddListTail(7, one_deque);
//     print_list(one_deque);
//     one_deque = list_recu::AddListI(2, 1, one_deque);
//     print_list(one_deque);
//     one_deque = list_recu::DelListHead(one_deque);
//     print_list(one_deque);
//     one_deque = list_recu::DelListTail(one_deque);
//     print_list(one_deque);
//     one_deque = list_recu::DelListI(3, one_deque);
//     print_list(one_deque);
//     cout<<endl;

//     cout<<list_recu::SearchList(45, one_deque)<<endl;
//     one_deque = list_recu::Modify1(11, 12, one_deque);
//     print_list(one_deque);
//     one_deque = list_recu::Modify2(3, 50, one_deque);
//     print_list(one_deque);
//     one_deque = list_recu::Reverse2(one_deque);
//     print_list(one_deque);
//     one_deque = list_recu::Reverse(one_deque);
//     print_list(one_deque);
//     std::deque<int> temp_deque = list_recu::app(one_deque, two_deque);
//     print_list(temp_deque);
//     cout<<endl;

//     temp_deque = list_recu::MergeSort(temp_deque);
//     print_list(temp_deque);
//     temp_deque = list_recu::Insert(56, temp_deque);
//     print_list(temp_deque);
//     one_deque = list_recu::MergeSort(one_deque);
//     two_deque = list_recu::MergeSort(two_deque);
//     temp_deque = list_recu::InsertSortPart(two_deque, one_deque);
//     print_list(temp_deque);
// }
// void
// RuleList::test_deque_move()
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
// RuleList::test_AddListHead(int deque_size)
// {
//   std::deque<int> num_deque = generateRandomNumbers(deque_size);
//   // checkRandomDeque(num_deque);
//   int end_num = num_deque.back();
//   num_deque.pop_back();

//   std::deque<int> copy_list = num_deque;
//   auto copy_start = std::chrono::high_resolution_clock::now();
//     copy_list = list_raw::AddListHead(end_num, copy_list);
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
//     move_list = list_recu::AddListHead(end_num, move_list);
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
// RuleList::test_AddListTail(int deque_size)
// {
//    std::deque<int> num_deque = generateRandomNumbers(deque_size);
//   // checkRandomDeque(num_deque);
//   int end_num = num_deque.back();
//   num_deque.pop_back();

//   std::deque<int> copy_list = num_deque;
//   auto copy_start = std::chrono::high_resolution_clock::now();
//     copy_list = list_raw::AddListTail(end_num, copy_list);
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
//     addr_list = list_addr::AddListTail(end_num, addr_list);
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
//     all_list = list_recu::AddListTail(end_num, all_list);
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
//     move_list = list_recu::AddListTail(end_num, std::move(move_list));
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
// RuleList::test_AddListI(int deque_size)
// {
//   std::deque<int> num_deque = generateRandomNumbers(deque_size);
//   int mid_index = deque_size / 2;
//   int end_num = num_deque.back();
//   num_deque.pop_back();
//   // checkRandomDeque(num_deque);

//   std::deque<int> copy_list = num_deque;
//   auto copy_start = std::chrono::high_resolution_clock::now();
//     copy_list = list_raw::AddListI(mid_index, end_num, copy_list);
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
//     addr_list = list_addr::AddListI(mid_index, end_num, addr_list);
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
//     all_list = list_recu::AddListI(mid_index, end_num, all_list);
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
//     move_list = list_recu::AddListI(mid_index, end_num, std::move(move_list));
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
// RuleList::test_DelListHead(int deque_size)
// {
//   std::deque<int> num_deque = generateRandomNumbers(deque_size);
//   // checkRandomDeque(num_deque);

//   std::deque<int> copy_list = num_deque;
//   auto copy_start = std::chrono::high_resolution_clock::now();
//     copy_list = list_raw::DelListHead(copy_list);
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
//     move_list = list_recu::DelListHead(move_list);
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
// RuleList::test_DelListTail(int deque_size)
// {
//    std::deque<int> num_deque = generateRandomNumbers(deque_size);
//   // checkRandomDeque(num_deque);

//   std::deque<int> copy_list = num_deque;
//   auto copy_start = std::chrono::high_resolution_clock::now();
//     copy_list = list_raw::DelListTail(copy_list);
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
//     addr_list = list_addr::DelListTail(addr_list);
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
//     all_list = list_recu::DelListTail(all_list);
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
//     move_list = list_recu::DelListTail(std::move(move_list));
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
// RuleList::test_DelListI(int deque_size)
// {
//   std::deque<int> num_deque = generateRandomNumbers(deque_size);
//   int mid_index = deque_size / 2; 
//   // checkRandomDeque(num_deque);

//   std::deque<int> copy_list = num_deque;
//   auto copy_start = std::chrono::high_resolution_clock::now();
//     copy_list = list_raw::DelListI(mid_index, copy_list);
//   auto copy_end = std::chrono::high_resolution_clock::now();  
//   std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
//   // 将 duration 转换为秒  
//   double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
//   // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//   std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//   std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;


//   std::deque<int> addr_list = num_deque;
//   auto addr_start = std::chrono::high_resolution_clock::now();
//     addr_list = list_addr::DelListI(mid_index, addr_list);
//   auto addr_end = std::chrono::high_resolution_clock::now();  
//   std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
//   // 将 duration 转换为秒  
//   double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
//   // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//   std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//   std::cout << "*** addr time: " << addr_seconds << " s "<<endl;


//   std::deque<int> all_list = num_deque;
//   auto all_start = std::chrono::high_resolution_clock::now();
//     all_list = list_recu::DelListI(mid_index, all_list);
//   auto all_end = std::chrono::high_resolution_clock::now();  
//   std::chrono::duration<double> all_elapsed = all_end - all_start;  
//   // 将 duration 转换为秒  
//   double all_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(all_elapsed).count();  
//   // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//   std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//   std::cout << "*** recu time: " << all_seconds << " s "<<endl;


//   std::deque<int> move_list = num_deque;
//   auto move_start = std::chrono::high_resolution_clock::now();
//     move_list = list_recu::DelListI(mid_index, std::move(move_list));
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
// RuleList::test_change(int deque_size)
// {
//   std::deque<int> num_deque = generateRandomNumbers(deque_size);
//   int mid_index = deque_size / 2; 
//   // checkRandomDeque(num_deque);

//   std::deque<int> copy_list = num_deque;
//   auto copy_start = std::chrono::high_resolution_clock::now();
//     copy_list = list_raw::Modify2(mid_index, -1, copy_list);
//   auto copy_end = std::chrono::high_resolution_clock::now();  
//   std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
//   // 将 duration 转换为秒  
//   double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
//   // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//   std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//   std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

//   std::deque<int> addr_list = num_deque;
//   auto addr_start = std::chrono::high_resolution_clock::now();
//     addr_list = list_addr::Modify2(mid_index, -1, addr_list);
//   auto addr_end = std::chrono::high_resolution_clock::now();  
//   std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
//   // 将 duration 转换为秒  
//   double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
//   // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//   std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//   std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

//   std::deque<int> all_list = num_deque;
//   auto all_start = std::chrono::high_resolution_clock::now();
//     all_list = list_recu::Modify2(mid_index, -1, all_list);
//   auto all_end = std::chrono::high_resolution_clock::now();  
//   std::chrono::duration<double> all_elapsed = all_end - all_start;  
//   // 将 duration 转换为秒  
//   double all_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(all_elapsed).count();  
//   // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//   std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//   std::cout << "*** recu time: " << all_seconds << " s "<<endl;


//   std::deque<int> move_list = num_deque;
//   auto move_start = std::chrono::high_resolution_clock::now();
//     move_list = list_recu::Modify2(mid_index, -1, std::move(move_list));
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
// RuleList::test_search(int deque_size)
// {
//   std::deque<int> num_deque = generateRandomNumbers(deque_size);
//   int mid_index = deque_size / 2;
//   // checkRandomDeque(num_deque);

//   std::deque<int> copy_list = num_deque;
//   auto copy_start = std::chrono::high_resolution_clock::now();
//     list_raw::SearchList(num_deque[mid_index], copy_list);
//   auto copy_end = std::chrono::high_resolution_clock::now();  
//   std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
//   // 将 duration 转换为秒  
//   double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
//   // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//   std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//   std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

//   std::deque<int> addr_list = num_deque;
//   auto addr_start = std::chrono::high_resolution_clock::now();
//     list_addr::SearchList(num_deque[mid_index], addr_list);
//   auto addr_end = std::chrono::high_resolution_clock::now();  
//   std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
//   // 将 duration 转换为秒  
//   double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
//   // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//   std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//   std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

//   std::deque<int> all_list = num_deque;
//   auto all_start = std::chrono::high_resolution_clock::now();
//     list_recu::SearchList(num_deque[mid_index], all_list);
//   auto all_end = std::chrono::high_resolution_clock::now();  
//   std::chrono::duration<double> all_elapsed = all_end - all_start;  
//   // 将 duration 转换为秒  
//   double all_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(all_elapsed).count();  
//   // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//   std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//   std::cout << "*** recu time: " << all_seconds << " s "<<endl;

//   std::deque<int> move_list = num_deque;
//   auto move_start = std::chrono::high_resolution_clock::now();
//     list_recu::SearchList(num_deque[mid_index], std::move(move_list));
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
// RuleList::test_app(int deque_size)
// {
//    std::deque<int> num_deque_one = generateRandomNumbers(deque_size/2);
//    std::deque<int> num_deque_two = generateRandomNumbers(deque_size/2);
//   // checkRandomDeque(num_deque);

//   std::deque<int> copy_list_one = num_deque_one;
//   std::deque<int> copy_list_two = num_deque_two;
//   auto copy_start = std::chrono::high_resolution_clock::now();
//     std::deque<int> copy_list = list_raw::app(copy_list_one, copy_list_two);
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
//     std::deque<int> addr_list = list_addr::app(addr_list_one, addr_list_two);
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
//     std::deque<int> all_list = list_recu::app(all_list_one, all_list_two);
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
//     std::deque<int> move_list = list_recu::app(std::move(move_list_one), std::move(move_list_two));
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
// RuleList::test_reverse(int deque_size)
// {
//    std::deque<int> num_deque = generateRandomNumbers(deque_size);
//   // checkRandomDeque(num_deque);

//   std::deque<int> copy_list = num_deque;
//   auto copy_start = std::chrono::high_resolution_clock::now();
//     copy_list = list_raw::Reverse(copy_list);
//   auto copy_end = std::chrono::high_resolution_clock::now();  
//   std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
//   // 将 duration 转换为秒  
//   double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
//   // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//   std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//   std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;


//   std::deque<int> addr_list = num_deque;
//   auto addr_start = std::chrono::high_resolution_clock::now();
//     addr_list = list_addr::Reverse(addr_list);
//   auto addr_end = std::chrono::high_resolution_clock::now();  
//   std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
//   // 将 duration 转换为秒  
//   double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
//   // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//   std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//   std::cout << "*** addr time: " << addr_seconds << " s "<<endl;


//   std::deque<int> all_list = num_deque;
//   auto all_start = std::chrono::high_resolution_clock::now();
//     all_list = list_recu::Reverse(all_list);
//   auto all_end = std::chrono::high_resolution_clock::now();  
//   std::chrono::duration<double> all_elapsed = all_end - all_start;  
//   // 将 duration 转换为秒  
//   double all_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(all_elapsed).count();  
//   // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//   std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//   std::cout << "*** recu time: " << all_seconds << " s "<<endl;


//   std::deque<int> move_list = num_deque;
//   auto move_start = std::chrono::high_resolution_clock::now();
//     move_list = list_recu::Reverse(std::move(move_list));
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

// void
// RuleList::test_mergeSort(int deque_size)
// {
//    std::deque<int> num_deque = generateRandomNumbers(deque_size);
//   // checkRandomDeque(num_deque);

//   std::deque<int> copy_list;
//   auto copy_start = std::chrono::high_resolution_clock::now();
//     copy_list = list_raw::MergeSort(num_deque);
//   auto copy_end = std::chrono::high_resolution_clock::now();  
//   std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
//   // 将 duration 转换为秒  
//   double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
//   // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//   std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//   std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;


//   std::deque<int> move_list;
//   auto move_start = std::chrono::high_resolution_clock::now();
//     move_list = list_addr::MergeSort(num_deque);
//   auto move_end = std::chrono::high_resolution_clock::now();  
//   std::chrono::duration<double> move_elapsed = move_end - move_start;  
//   // 将 duration 转换为秒  
//   double move_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(move_elapsed).count();  
//   // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//   std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//   std::cout << "*** addr time: " << move_seconds << " s "<<endl;


//   std::deque<int> all_list;
//   auto all_start = std::chrono::high_resolution_clock::now();
//     all_list = list_recu::MergeSort(num_deque);
//   auto all_end = std::chrono::high_resolution_clock::now();  
//   std::chrono::duration<double> all_elapsed = all_end - all_start;  
//   // 将 duration 转换为秒  
//   double all_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(all_elapsed).count();  
//   // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//   std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//   std::cout << "*** recu time: " << all_seconds << " s "<<endl;

//   // print_list(copy_list);
//   // print_list(move_list);
//   // print_list(all_list);

// }

