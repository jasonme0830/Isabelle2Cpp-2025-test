// #pragma once

// #include <chrono> //用于获取程序段运行的时间
// #include <iomanip> // 用于 setprecision 和 fixed，获取精确的时间而不是科学计数法
// #include <iostream>
// #include <string>
// #include <random>
// #include <type_traits> //获取引用指向的地址
// #include <list>

// #include "defi/stree.hpp"

// class DefiTree{

//   bool copy;
//   bool linklist;
//   int float_size = 18;

//   template<typename T1>
//   void print_list(const std::deque<T1> &);
//   tree<int> create_tree_one();
//   tree<int> create_stree_raw();

//   string depth_recu_tree(const tree<int> &);
//   void print_tree(const tree<int> &);
//   tree<int> receive_tree(tree<int>);

//   string depth_recu_listtree(const tree<deque<int>> &);
//   void print_listtree(const tree<deque<int>>&);

//   std::deque<int> generateRandomNumbers(int);
//   void checkRandomDeque(const deque<int>&);

// public:
//   DefiTree(){
//       copy = false;
//       linklist = false;
//   }

//   void test_copy();

//   void test_tree_copy();
//   void test_tree_move(int);
//   void test_tree_func();
//   void test_tree_insert(int);
//   void test_tree_delete(int);
//   void test_tree_change(int);
//   void test_tree_search(int);
//   void test_tree_delroot(int);
//   void test_tree_tolist(int);
//   void test_tree_sort(int);

// };

// template<typename T1>
// void DefiTree::print_list(const std::deque<T1> &argu){
//     for(int i=0;i<argu.size();i++){
//         cout<<argu[i]<<" ";
//     }
//     cout<<endl;
// }

// void
// DefiTree::test_copy(){

//     std::list<int> alist;
//     for(int i=0;i<1000000;++i){
//         alist.push_back(i);
//     }
//     std::list<int> blist;
//     for(int i=0;i<1000000;++i){
//         blist.push_back(1111111);
//     }
//     std::list<int> clist;
//     for(int i=0;i<1000000; ++i){
//         clist.push_back(2222222);
//     }

//     tree<list<int>> one_tree = tree<list<int>>::Node(
//         tree<list<int>>::Node(tree<list<int>>::Tip(),blist,tree<list<int>>::Tip()),
//         alist,
//         tree<list<int>>::Node(tree<list<int>>::Tip(),clist,tree<list<int>>::Tip())
//     );



//     auto copy_start = std::chrono::high_resolution_clock::now();
//     tree<list<int>> copy_tree = one_tree;
//     auto copy_end = std::chrono::high_resolution_clock::now();  
//     std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
//     // 将 duration 转换为秒  
//     double elapsed_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
//     // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//     std::cout << std::fixed << std::setprecision(20); // 例如，设置为n位小数 
//     std::cout << "*** Copy time: " << elapsed_seconds << " s "<<endl;


//     auto move_start = std::chrono::high_resolution_clock::now();
//     tree<list<int>> move_tree = std::move(one_tree);
//     auto move_end = std::chrono::high_resolution_clock::now();  
//     std::chrono::duration<double> move_elapsed = move_end - move_start;  
//     // 将 duration 转换为秒  
//     double move_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(move_elapsed).count();  
//     // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//     std::cout << std::fixed << std::setprecision(20); // 例如，设置为n位小数 
//     std::cout << "*** Move time: " << move_seconds << " s "<<endl;

// }


// tree<int>
// DefiTree::create_tree_one(){
// /*
// Node    (Node 
//             (Node Tip 5 Tip) 
//             3 
//             (Node Tip 8 Tip) ) 
//         1 
//         (Node 
//             (Node Tip 6 Tip) 
//             2 
//             (Node Tip 7 Tip) )" 

// */
//     return tree<int>::Node(
//         tree<int>::Node(
//             tree<int>::Node(tree<int>::Tip(), 5, tree<int>::Tip()),
//             3,
//             tree<int>::Node(tree<int>::Tip(), 8, tree<int>::Tip())
//         ),
//         1,
//         tree<int>::Node(
//             tree<int>::Node(tree<int>::Tip(), 6, tree<int>::Tip()),
//             2,
//             tree<int>::Node(tree<int>::Tip(), 7, tree<int>::Tip())            
//         )
//     );
// }
// tree<int>
// DefiTree::create_stree_raw(){
// /*
//  Node Tip 5 Tip
// */
//     return tree<int>::Node(tree<int>::Tip(), 5, tree<int>::Tip());
// }
// string
// DefiTree::depth_recu_tree(const tree<int> &binary_tree){
//     string line = "";
//     if(binary_tree.is_Tip()){
//         line = "Tip";
//     }
//     if(binary_tree.is_Node()){
//         line += "(";
//         line += depth_recu_tree(binary_tree.as_Node().p1());
//         line += " "+std::to_string(binary_tree.as_Node().p2())+" ";
//         line += depth_recu_tree(binary_tree.as_Node().p3());
//         line += ")";
//     }
//     return line;
// }
// void
// DefiTree::print_tree(const tree<int> &binary_tree){
//     string tree_str = depth_recu_tree(binary_tree);
//     cout << tree_str << endl;
// }

// tree<int>
// DefiTree::receive_tree(tree<int> tree)
// {
//     return tree;
// }

// string 
// DefiTree::depth_recu_listtree(const tree<deque<int>> &init_tree)
// {
//     string line = "";
//     if(init_tree.is_Tip()){
//         line = "Tip";
//     }
//     if(init_tree.is_Node()){
//         line += "(";
//         line += depth_recu_listtree(init_tree.as_Node().p1());
//         line += " "+std::to_string(init_tree.as_Node().p2().size())+" ";
//         line += depth_recu_listtree(init_tree.as_Node().p3());
//         line += ")";
//     }
//     return line;    
// }
// void 
// DefiTree::print_listtree(const tree<deque<int>>& init_tree)
// {
//     cout << depth_recu_listtree(init_tree) << endl;
// }
// void
// DefiTree::test_tree_copy(){
//     //证明copy功能没有问题
//     tree<int> init_tree = create_stree_raw();

//     init_tree = stree_recu::inserttree(6, init_tree);
//     init_tree = stree_recu::inserttree(2, init_tree);
//     init_tree = stree_recu::inserttree(20, init_tree);
//     init_tree = stree_recu::inserttree(40, init_tree);
//     init_tree = stree_recu::inserttree(29, init_tree);
//     tree<int> copy_tree = init_tree;
//     // print_tree(init_tree);
//     // print_tree(copy_tree);

//     copy_tree = stree_recu::inserttree(8, copy_tree);
//     copy_tree = stree_recu::inserttree(1, copy_tree);

//     tree<int> move_tree = copy_tree;
//     copy_tree = stree_recu::changetree(6,7,copy_tree);
//     move_tree = stree_recu::changetree(2,3,move_tree);
//     // print_tree(init_tree);
//     print_tree(copy_tree);
//     print_tree(move_tree);
//     cout<<endl;

//     tree<int> left_copy_tree = copy_tree.as_Node().p3();
//     tree<int> left_move_tree = std::move(*move_tree.as_Node().p3_);
//     // tree<int> left_func_tree = std::move(copy_tree.as_Node().p1());
//     print_tree(left_copy_tree);
//     print_tree(left_move_tree);
//     // print_tree(left_func_tree);
//     // print_tree(copy_tree);

// }
// void
// DefiTree::test_tree_move(int deque_size)
// {
//     //测试move功能没有问题
//     std::deque<int> num_deque = generateRandomNumbers(deque_size);
//     // checkRandomDeque(num_deque);

//     tree<int> copy_tree = tree<int>::Tip();
//     tree<int> move_tree = tree<int>::Tip();
//     for(int num : num_deque){
//         copy_tree = stree_recu::inserttree(num, std::move(copy_tree));
//         move_tree = stree_recu::inserttree(num, std::move(move_tree)) ;
//     }
//     // print_tree(copy_tree);
//     // print_tree(move_tree);

//     auto copy_start = std::chrono::high_resolution_clock::now();
//     tree<int> copy_tree_left = copy_tree.as_Node().p1();
//     // tree<int> copy_tree_two = receive_tree(copy_tree);
//     auto copy_end = std::chrono::high_resolution_clock::now();  
//     std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
//     // 将 duration 转换为秒  
//     double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
//     // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//     std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//     std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;


//     auto move_start = std::chrono::high_resolution_clock::now();
//     tree<int> move_tree_left = std::move(*move_tree.as_Node().p1_);
//     // tree<int> move_tree_two = receive_tree(std::move(move_tree));
//     auto move_end = std::chrono::high_resolution_clock::now();  
//     std::chrono::duration<double> move_elapsed = move_end - move_start;  
//     // 将 duration 转换为秒  
//     double move_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(move_elapsed).count();  
//     // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//     std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//     std::cout << "*** move time: " << move_seconds << " s "<<endl;

//     // print_tree(copy_tree_two);
//     // print_tree(move_tree_two);
// }

// std::deque<int> 
// DefiTree::generateRandomNumbers(int count) {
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
// DefiTree::checkRandomDeque(const std::deque<int> &num_deque)
// {
//     cout<<"Size: "<<num_deque.size()<<endl;
//     for(int i=0; i<num_deque.size();++i){
//         if(i%100 == 0){cout <<endl;}
//         cout<<num_deque[i]<<" ";
//     }
//     cout<<endl;
// }

// void
// DefiTree::test_tree_func()
// {
//     tree<int> one_tree = create_tree_one();
//     cout<<stree_recu::searchtree1(1, one_tree)<<endl;
//     print_tree(stree_recu::inserttree(5, one_tree)); //更改了new_Node静态函数出现错误，还需要添加class的默认构造函数
//     print_list(stree_recu::transtolist(one_tree));
//     cout<<stree_recu::rightest(one_tree)<<endl;   //if表达式中条件判断出现失误
//     print_tree(stree_recu::deltreeroot(one_tree));  //移动赋值运算符if语句改成std::holds_alternative<_Node>(other.value_)
//     print_list(stree_recu::sorttree(one_tree));
//     cout<<endl;

//     tree<int> ord_tree = stree_recu::inserttree(5,stree_recu::inserttree(9,
//                          stree_recu::inserttree(2,stree_recu::inserttree
//                                     (3,stree_recu::inserttree(6,create_stree_raw())))));
//     print_tree(stree_recu::inserttree(7,ord_tree));   
//     print_tree(stree_recu::changetree(6, 7, ord_tree));
//     print_tree(stree_recu::deltree(5, ord_tree));  //和deltreeroot问题一样
//     print_tree(stree_recu::rightestleft(stree_recu::inserttree(8, ord_tree)));
// }
// void
// DefiTree::test_tree_insert(int deque_size)
// {
//     std::deque<int> num_deque = generateRandomNumbers(deque_size);
//     // checkRandomDeque(num_deque);

//     tree<int> copy_tree = tree<int>::Tip();
//     for(int i=0; i<num_deque.size()-1; ++i){
//         copy_tree = stree_raw::inserttree(num_deque[i], copy_tree);
//     }
//     tree<int> addr_tree = copy_tree;
//     tree<int> all_tree = copy_tree;
//     tree<int> move_tree = copy_tree;
    
//     auto copy_start = std::chrono::high_resolution_clock::now();
//         copy_tree = stree_raw::inserttree(num_deque[deque_size-1], copy_tree);
//     auto copy_end = std::chrono::high_resolution_clock::now();  
//     std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
//     // 将 duration 转换为秒  
//     double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
//     // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//     std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//     std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;
//     // print_tree(copy_tree);


//     auto addr_start = std::chrono::high_resolution_clock::now();
//         addr_tree =  stree_addr::inserttree(num_deque[deque_size-1], addr_tree) ;
//     auto addr_end = std::chrono::high_resolution_clock::now();  
//     std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
//     // 将 duration 转换为秒  
//     double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
//     // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//     std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//     std::cout << "*** addr time: " << addr_seconds << " s "<<endl;
//     // print_tree(addr_tree);


//     auto all_start = std::chrono::high_resolution_clock::now();
//         all_tree =  stree_recu::inserttree(num_deque[deque_size-1], all_tree) ;
//     auto all_end = std::chrono::high_resolution_clock::now();  
//     std::chrono::duration<double> all_elapsed = all_end - all_start;  
//     // 将 duration 转换为秒  
//     double all_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(all_elapsed).count();  
//     // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//     std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//     std::cout << "*** recu time: " << all_seconds << " s "<<endl;
//     // print_tree(move_tree);


//     // auto move_start = std::chrono::high_resolution_clock::now();
//     //     move_tree =  stree_recu::inserttree(num_deque[deque_size-1], std::move(move_tree)) ;
//     // auto move_end = std::chrono::high_resolution_clock::now();  
//     // std::chrono::duration<double> move_elapsed = move_end - move_start;  
//     // // 将 duration 转换为秒  
//     // double move_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(move_elapsed).count();  
//     // // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//     // std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//     // std::cout << "*** move time: " << move_seconds << " s "<<endl;
//     // print_tree(move_tree);

// }
// void
// DefiTree::test_tree_delete(int deque_size)
// {
//     std::deque<int> num_deque = generateRandomNumbers(deque_size);
//     int mid_num = deque_size /2;
//     // checkRandomDeque(num_deque);

//     tree<int> copy_tree = tree<int>::Tip();
//     for(int num : num_deque){
//         copy_tree = stree_recu::inserttree(num, std::move(copy_tree));
//     }
//     tree<int> addr_tree = copy_tree;
//     tree<int> all_tree = copy_tree;
//     tree<int> move_tree = copy_tree;
//     // print_tree(copy_tree);

//     auto copy_start = std::chrono::high_resolution_clock::now();
//         copy_tree = stree_raw::deltree(num_deque[mid_num], copy_tree);
//     auto copy_end = std::chrono::high_resolution_clock::now();  
//     std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
//     // 将 duration 转换为秒  
//     double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
//     // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//     std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//     std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;
//     // print_tree(copy_tree);

//     auto addr_start = std::chrono::high_resolution_clock::now();
//         addr_tree = stree_addr::deltree(num_deque[mid_num], addr_tree);
//     auto addr_end = std::chrono::high_resolution_clock::now();  
//     std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
//     // 将 duration 转换为秒  
//     double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
//     // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//     std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//     std::cout << "*** addr time: " << addr_seconds << " s "<<endl;    
//     // print_tree(addr_tree);

    
//     auto all_start = std::chrono::high_resolution_clock::now();
//         all_tree = stree_recu::deltree(num_deque[mid_num], all_tree);
//     auto all_end = std::chrono::high_resolution_clock::now();  
//     std::chrono::duration<double> all_elapsed = all_end - all_start;  
//     // 将 duration 转换为秒  
//     double all_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(all_elapsed).count();  
//     // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//     std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//     std::cout << "*** recu time: " << all_seconds << " s "<<endl;
//     // print_tree(all_tree);


//     auto move_start = std::chrono::high_resolution_clock::now();
//         move_tree = stree_recu::deltree(num_deque[mid_num], std::move(move_tree));
//     auto move_end = std::chrono::high_resolution_clock::now();  
//     std::chrono::duration<double> move_elapsed = move_end - move_start;  
//     // 将 duration 转换为秒  
//     double move_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(move_elapsed).count();  
//     // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//     std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//     std::cout << "*** move time: " << move_seconds << " s "<<endl;
//     // print_tree(move_tree);

// }
// void
// DefiTree::test_tree_change(int deque_size)
// {
//     std::deque<int> num_deque = generateRandomNumbers(deque_size);
//     int mid_num = deque_size /2;
//     // checkRandomDeque(num_deque);

//     tree<int> copy_tree = tree<int>::Tip();
//     for(int num : num_deque){
//         copy_tree = stree_recu::inserttree(num, std::move(copy_tree));
//     }
//     tree<int> addr_tree = copy_tree;
//     tree<int> move_tree = copy_tree;
//     tree<int> all_tree = copy_tree;
//     // print_tree(copy_tree);

//     auto copy_start = std::chrono::high_resolution_clock::now();
//         copy_tree = stree_raw::changetree(num_deque[mid_num], 0, copy_tree);
//     auto copy_end = std::chrono::high_resolution_clock::now();  
//     std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
//     // 将 duration 转换为秒  
//     double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
//     // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//     std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//     std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;


//     auto addr_start = std::chrono::high_resolution_clock::now();
//         addr_tree = stree_addr::changetree(num_deque[mid_num], 0, addr_tree);
//     auto addr_end = std::chrono::high_resolution_clock::now();  
//     std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
//     // 将 duration 转换为秒  
//     double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
//     // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//     std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//     std::cout << "*** addr time: " << addr_seconds << " s "<<endl;


//     auto all_start = std::chrono::high_resolution_clock::now();
//         all_tree = stree_recu::changetree(num_deque[mid_num], 0, all_tree);
//     auto all_end = std::chrono::high_resolution_clock::now();  
//     std::chrono::duration<double> all_elapsed = all_end - all_start;  
//     // 将 duration 转换为秒  
//     double all_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(all_elapsed).count();  
//     // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//     std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//     std::cout << "*** recu time: " << all_seconds << " s "<<endl;


//     auto move_start = std::chrono::high_resolution_clock::now();
//         move_tree = stree_recu::changetree(num_deque[mid_num], 0, std::move(move_tree));
//     auto move_end = std::chrono::high_resolution_clock::now();  
//     std::chrono::duration<double> move_elapsed = move_end - move_start;  
//     // 将 duration 转换为秒  
//     double move_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(move_elapsed).count();  
//     // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//     std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//     std::cout << "*** move time: " << move_seconds << " s "<<endl;

//     // print_tree(copy_tree);
//     // print_tree(addr_tree);
//     // print_tree(all_tree);
//     // print_tree(move_tree);

// }
// void
// DefiTree::test_tree_search(int deque_size)
// {
//     std::deque<int> num_deque = generateRandomNumbers(deque_size);
//     int mid_num = deque_size /2;
//     // checkRandomDeque(num_deque);

//     tree<int> copy_tree = tree<int>::Tip();
//     for(int num : num_deque){
//         copy_tree = stree_recu::inserttree(num, std::move(copy_tree));
//     }
//     tree<int> move_tree = copy_tree;
//     tree<int> all_tree = copy_tree;
//     // print_tree(copy_tree);

//     auto copy_start = std::chrono::high_resolution_clock::now();
//         stree_raw::searchtree1(num_deque[mid_num], copy_tree);
//     auto copy_end = std::chrono::high_resolution_clock::now();  
//     std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
//     // 将 duration 转换为秒  
//     double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
//     // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//     std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//     std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;


//     auto move_start = std::chrono::high_resolution_clock::now();
//         stree_addr::searchtree1(num_deque[mid_num], move_tree);
//     auto move_end = std::chrono::high_resolution_clock::now();  
//     std::chrono::duration<double> move_elapsed = move_end - move_start;  
//     // 将 duration 转换为秒  
//     double move_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(move_elapsed).count();  
//     // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//     std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//     std::cout << "*** addr time: " << move_seconds << " s "<<endl;


//     auto all_start = std::chrono::high_resolution_clock::now();
//         stree_recu::searchtree1(num_deque[mid_num], std::move(all_tree));
//     auto all_end = std::chrono::high_resolution_clock::now();  
//     std::chrono::duration<double> all_elapsed = all_end - all_start;  
//     // 将 duration 转换为秒  
//     double all_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(all_elapsed).count();  
//     // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//     std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//     std::cout << "*** recu time: " << all_seconds << " s "<<endl;

//     // print_tree(copy_tree);
//     // print_tree(move_tree);
//     // print_tree(all_tree);
// }
// void
// DefiTree::test_tree_delroot(int deque_size)
// {
//     std::deque<int> num_deque = generateRandomNumbers(deque_size);
//     int mid_num = deque_size /2;
//     // checkRandomDeque(num_deque);

//     tree<int> copy_tree = tree<int>::Tip();
//     for(int num : num_deque){
//         copy_tree = stree_recu::inserttree(num, std::move(copy_tree));
//     }
//     tree<int> move_tree = copy_tree;
//     tree<int> all_tree = copy_tree;


//     auto copy_start = std::chrono::high_resolution_clock::now();
//         copy_tree = stree_raw::deltreeroot(copy_tree);
//     auto copy_end = std::chrono::high_resolution_clock::now();  
//     std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
//     // 将 duration 转换为秒  
//     double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
//     // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//     std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//     std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;


//     auto move_start = std::chrono::high_resolution_clock::now();
//         move_tree = stree_addr::deltreeroot(move_tree);
//     auto move_end = std::chrono::high_resolution_clock::now();  
//     std::chrono::duration<double> move_elapsed = move_end - move_start;  
//     // 将 duration 转换为秒  
//     double move_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(move_elapsed).count();  
//     // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//     std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//     std::cout << "*** addr time: " << move_seconds << " s "<<endl;


//     auto all_start = std::chrono::high_resolution_clock::now();
//         all_tree = stree_recu::deltreeroot(std::move(all_tree));
//     auto all_end = std::chrono::high_resolution_clock::now();  
//     std::chrono::duration<double> all_elapsed = all_end - all_start;  
//     // 将 duration 转换为秒  
//     double all_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(all_elapsed).count();  
//     // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//     std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//     std::cout << "*** recu time: " << all_seconds << " s "<<endl;

//     // print_tree(copy_tree);
//     // print_tree(copy_tree);
//     // print_tree(move_tree);
//     // print_tree(all_tree);

// }
// void
// DefiTree::test_tree_tolist(int deque_size)
// {
//     std::deque<int> num_deque = generateRandomNumbers(deque_size);
//     int mid_num = deque_size /2;
//     // checkRandomDeque(num_deque);

//     tree<int> copy_tree = tree<int>::Tip();
//     for(int num : num_deque){
//         copy_tree = stree_recu::inserttree(num, std::move(copy_tree));
//     }
//     // print_tree(copy_tree);

//     auto copy_start = std::chrono::high_resolution_clock::now();
//         std::deque<int> copy_list = stree_raw::transtolist(copy_tree);
//     auto copy_end = std::chrono::high_resolution_clock::now();  
//     std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
//     // 将 duration 转换为秒  
//     double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
//     // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//     std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//     std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;


//     auto move_start = std::chrono::high_resolution_clock::now();
//         std::deque<int> move_list = stree_addr::transtolist(copy_tree);
//     auto move_end = std::chrono::high_resolution_clock::now();  
//     std::chrono::duration<double> move_elapsed = move_end - move_start;  
//     // 将 duration 转换为秒  
//     double move_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(move_elapsed).count();  
//     // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//     std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//     std::cout << "*** addr time: " << move_seconds << " s "<<endl;


//     auto all_start = std::chrono::high_resolution_clock::now();
//         std::deque<int> all_list = stree_recu::transtolist(std::move(copy_tree));
//     auto all_end = std::chrono::high_resolution_clock::now();  
//     std::chrono::duration<double> all_elapsed = all_end - all_start;  
//     // 将 duration 转换为秒  
//     double all_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(all_elapsed).count();  
//     // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//     std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//     std::cout << "*** recu time: " << all_seconds << " s "<<endl;

//     // print_list(copy_list);
//     // print_list(move_list);
//     // print_list(all_list);
// }
// void
// DefiTree::test_tree_sort(int deque_size)
// {
//     std::deque<int> num_deque = generateRandomNumbers(deque_size);
//     int mid_num = deque_size /2;
//     // checkRandomDeque(num_deque);

//     tree<int> copy_tree = tree<int>::Tip();
//     for(int num : num_deque){
//         copy_tree = stree_recu::inserttree(num, std::move(copy_tree));
//     }
//     // print_tree(copy_tree);

//     auto copy_start = std::chrono::high_resolution_clock::now();
//         std::deque<int> copy_list = stree_raw::sorttree(copy_tree);
//     auto copy_end = std::chrono::high_resolution_clock::now();  
//     std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
//     // 将 duration 转换为秒  
//     double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
//     // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//     std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//     std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;


//     auto move_start = std::chrono::high_resolution_clock::now();
//         std::deque<int> move_list = stree_addr::sorttree(copy_tree);
//     auto move_end = std::chrono::high_resolution_clock::now();  
//     std::chrono::duration<double> move_elapsed = move_end - move_start;  
//     // 将 duration 转换为秒  
//     double move_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(move_elapsed).count();  
//     // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//     std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//     std::cout << "*** addr time: " << move_seconds << " s "<<endl;


//     auto all_start = std::chrono::high_resolution_clock::now();
//         std::deque<int> all_list = stree_recu::sorttree(copy_tree);
//     auto all_end = std::chrono::high_resolution_clock::now();  
//     std::chrono::duration<double> all_elapsed = all_end - all_start;  
//     // 将 duration 转换为秒  
//     double all_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(all_elapsed).count();  
//     // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
//     std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
//     std::cout << "*** recu time: " << all_seconds << " s "<<endl;

//     // print_list(copy_list);
//     // print_list(move_list);
//     // print_list(all_list);

// }
