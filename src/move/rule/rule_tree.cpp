#include <chrono> //用于获取程序段运行的时间
#include <iomanip> // 用于 setprecision 和 fixed，获取精确的时间而不是科学计数法
#include <iostream>
#include <string>
#include <random>
#include <type_traits> //获取引用指向的地址
#include <list>

#include "rule_type.hpp"

std::deque<std::uint64_t> 
RuleTree::generateRandomNumbers(int count) {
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
RuleTree::checkRandomDeque(const std::deque<std::uint64_t> &num_deque)
{
    cout<<"Size: "<<num_deque.size()<<endl;
    for(size_t i=0; i<num_deque.size();++i){
        if(i%100 == 0){cout <<endl;}
        cout<<num_deque[i]<<" ";
    }
    cout<<endl;
}

tree<uint64_t>
RuleTree::receive_tree(tree<uint64_t> tree)
{
    return tree;
}

template<typename T1>
void
RuleTree::print_list(const deque<T1> &num_deque)
{
    for(auto num : num_deque){
        cout<<num<<" ";
    }
    cout<<endl;
}

void
RuleTree::print_tree(const tree<uint64_t> &tree)
{
    if(tree.is_Tip()) return;
    cout<<tree.as_Node().p2()<<" ";

    print_tree(tree.as_Node().p1());
    print_tree(tree.as_Node().p3());
}

void
RuleTree::test_copy()
{
    //证明copy功能没有问题
    tree<uint64_t> init_tree = tree<uint64_t>::Tip();

    init_tree = rule_recu::inserttree(uint64_t(6), init_tree);
    init_tree = rule_recu::inserttree(uint64_t(2), init_tree);
    init_tree = rule_recu::inserttree(uint64_t(20), init_tree);
    init_tree = rule_recu::inserttree(uint64_t(40), init_tree);
    init_tree = rule_recu::inserttree(uint64_t(29), init_tree);
    tree<uint64_t> copy_tree = init_tree;
    // print_tree(init_tree);
    // print_tree(copy_tree);

    copy_tree = rule_recu::inserttree(uint64_t(8), copy_tree);
    copy_tree = rule_recu::inserttree(uint64_t(1), copy_tree);

    tree<uint64_t> hand_tree = copy_tree;
    copy_tree = rule_recu::changetree(uint64_t(6),uint64_t(7),copy_tree);
    hand_tree = rule_recu::changetree(uint64_t(2),uint64_t(3),hand_tree);
    // print_tree(init_tree);
    print_tree(copy_tree);
    print_tree(hand_tree);
    cout<<endl;

    tree<uint64_t> left_copy_tree = copy_tree.as_Node().p3();
    tree<uint64_t> left_hand_tree = std::move(*hand_tree.as_Node().p3_);
    // tree<uint64_t> left_func_tree = std::move(copy_tree.as_Node().p1());
    print_tree(left_copy_tree);
    print_tree(left_hand_tree);
    // print_tree(left_func_tree);
    // print_tree(copy_tree);

}

void
RuleTree::test_all_func(int deque_size){
    cout<<"search1 "<<endl;
    test_tree_search1(deque_size);  cout<<endl;

    cout<<"insert "<<endl;
    test_tree_insert(deque_size);  cout<<endl;

    cout<<"rightest "<<endl;
    test_tree_rightest(deque_size);  cout<<endl;

    cout<<"rightestleft "<<endl;
    test_tree_rightestleft(deque_size);  cout<<endl;

    cout<<"delroot "<<endl;
    test_tree_delroot(deque_size);  cout<<endl;

    cout<<"delete "<<endl;
    test_tree_delete(deque_size);  cout<<endl;

    cout<<"change "<<endl;
    test_tree_change(deque_size);  cout<<endl;

    cout<<"search2 "<<endl;
    test_tree_search2(deque_size);  cout<<endl;

    cout<<"search3 "<<endl;
    test_tree_search3(deque_size);  cout<<endl;

    cout<<"tolist "<<endl;
    test_tree_tolist(deque_size);  cout<<endl;

    cout<<"sorttree "<<endl;
    test_tree_sort(deque_size);  cout<<endl;
}

void
RuleTree::test_tree_move(int deque_size)
{
    //测试move功能没有问题
    std::deque<uint64_t> num_deque = generateRandomNumbers(deque_size);
    // checkRandomDeque(num_deque);

    tree<uint64_t> init_tree = tree<uint64_t>::Tip();
    for(uint64_t num : num_deque){
        init_tree = rule_recu::inserttree(num, init_tree);
    }
    // print_tree(init_tree);  cout<<endl;

    tree<uint64_t> copy_tree;
    auto copy_start = std::chrono::high_resolution_clock::now();
        copy_tree = init_tree;
        // tree<uint64_t> copy_tree_left = copy_tree.as_Node().p1();
        // tree<uint64_t> copy_tree_two = receive_tree(copy_tree);
    auto copy_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
    // 将 duration 转换为秒  
    double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

    tree<uint64_t> hand_tree;
    auto hand_start = std::chrono::high_resolution_clock::now();
        hand_tree = std::move(init_tree);
        // tree<uint64_t> hand_tree_left = std::move(*hand_tree.as_Node().p1_);
        // tree<uint64_t> hand_tree_two = receive_tree(std::move(hand_tree));
    auto hand_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
    // 将 duration 转换为秒  
    double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** move time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_testModel() && theConfig.get_data()){
    // print_tree(copy_tree_two);   cout<<endl;
    // print_tree(hand_tree_two);   cout<<endl;
  }
}

void
RuleTree::test_tree_insert(int deque_size)
{
    std::deque<uint64_t> num_deque = generateRandomNumbers(deque_size);
    // checkRandomDeque(num_deque);

    tree<uint64_t> copy_tree = tree<uint64_t>::Tip();
    for(size_t i=0; i<num_deque.size()-1; ++i){
        copy_tree = rule_raw::inserttree(num_deque[i], copy_tree);
    }
    tree<uint64_t> addr_tree = copy_tree;
    tree<uint64_t> recu_tree = copy_tree;
    tree<uint64_t> hand_tree = copy_tree;
    
    auto copy_start = std::chrono::high_resolution_clock::now();
        copy_tree = rule_raw::inserttree(num_deque[deque_size-1], copy_tree);
    auto copy_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
    // 将 duration 转换为秒  
    double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

    auto addr_start = std::chrono::high_resolution_clock::now();
        addr_tree =  rule_addr::inserttree(num_deque[deque_size-1], addr_tree) ;
    auto addr_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
    // 将 duration 转换为秒  
    double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

    auto recu_start = std::chrono::high_resolution_clock::now();
        recu_tree =  rule_recu::inserttree(num_deque[deque_size-1], recu_tree) ;
    auto recu_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
    // 将 duration 转换为秒  
    double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

    auto hand_start = std::chrono::high_resolution_clock::now();
        hand_tree =  rule_hand::inserttree(num_deque[deque_size-1], hand_tree) ;
    auto hand_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
    // 将 duration 转换为秒  
    double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_testModel() && theConfig.get_data()){
    print_tree(copy_tree);
    print_tree(addr_tree);
    print_tree(hand_tree);
    print_tree(hand_tree);
  }
}

void
RuleTree::test_tree_delete(int deque_size)
{
    std::deque<uint64_t> num_deque = generateRandomNumbers(deque_size);
    int mid_num = deque_size /2;
    // checkRandomDeque(num_deque);

    tree<uint64_t> copy_tree = tree<uint64_t>::Tip();
    for(uint64_t num : num_deque){
        copy_tree = rule_recu::inserttree(num, std::move(copy_tree));
    }
    tree<uint64_t> addr_tree = copy_tree;
    tree<uint64_t> recu_tree = copy_tree;
    tree<uint64_t> hand_tree = copy_tree;
    // print_tree(copy_tree);

    auto copy_start = std::chrono::high_resolution_clock::now();
        copy_tree = rule_raw::deltree(num_deque[mid_num], copy_tree);
    auto copy_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
    // 将 duration 转换为秒  
    double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

    auto addr_start = std::chrono::high_resolution_clock::now();
        addr_tree = rule_addr::deltree(num_deque[mid_num], addr_tree);
    auto addr_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
    // 将 duration 转换为秒  
    double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** addr time: " << addr_seconds << " s "<<endl;    
    
    auto recu_start = std::chrono::high_resolution_clock::now();
        recu_tree = rule_recu::deltree(num_deque[mid_num], recu_tree);
    auto recu_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
    // 将 duration 转换为秒  
    double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

    auto hand_start = std::chrono::high_resolution_clock::now();
        hand_tree = rule_hand::deltree(num_deque[mid_num], hand_tree);
    auto hand_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
    // 将 duration 转换为秒  
    double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_testModel() && theConfig.get_data()){
    print_tree(copy_tree);  cout<<endl;
    print_tree(addr_tree);  cout<<endl;
    print_tree(recu_tree);  cout<<endl;
    print_tree(hand_tree);  cout<<endl;
  }
}

void
RuleTree::test_tree_rightest(int deque_size)
{
    std::deque<uint64_t> num_deque = generateRandomNumbers(deque_size);
    // checkRandomDeque(num_deque);

    tree<uint64_t> copy_tree = tree<uint64_t>::Tip();
    for(uint64_t num : num_deque){
        copy_tree = rule_recu::inserttree(num, std::move(copy_tree));
    }

    auto copy_start = std::chrono::high_resolution_clock::now();
        uint64_t copy_num = rule_raw::rightest(copy_tree);
    auto copy_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
    // 将 duration 转换为秒  
    double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

    auto addr_start = std::chrono::high_resolution_clock::now();
        uint64_t addr_num = rule_addr::rightest(copy_tree);
    auto addr_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
    // 将 duration 转换为秒  
    double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

    auto recu_start = std::chrono::high_resolution_clock::now();
        uint64_t recu_num = rule_recu::rightest(copy_tree);
    auto recu_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
    // 将 duration 转换为秒  
    double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

    auto hand_start = std::chrono::high_resolution_clock::now();
        uint64_t hand_num = rule_hand::rightest(copy_tree);
    auto hand_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
    // 将 duration 转换为秒  
    double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

    cout<<copy_num<<" "<<addr_num<<" "<<recu_num<<" "<<hand_num<<endl;
}

void
RuleTree::test_tree_rightestleft(int deque_size)
{
    std::deque<uint64_t> num_deque = generateRandomNumbers(deque_size);
    int mid_num = deque_size /2;
    // checkRandomDeque(num_deque);

    tree<uint64_t> copy_tree = tree<uint64_t>::Tip();
    for(uint64_t num : num_deque){
        copy_tree = rule_recu::inserttree(num, std::move(copy_tree));
    }
    tree<uint64_t> addr_tree = copy_tree;
    tree<uint64_t> hand_tree = copy_tree;
    tree<uint64_t> recu_tree = copy_tree;

    auto copy_start = std::chrono::high_resolution_clock::now();
        copy_tree = rule_raw::rightestleft(copy_tree);
    auto copy_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
    // 将 duration 转换为秒  
    double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

    auto addr_start = std::chrono::high_resolution_clock::now();
        addr_tree = rule_addr::rightestleft(addr_tree);
    auto addr_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
    // 将 duration 转换为秒  
    double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

    auto recu_start = std::chrono::high_resolution_clock::now();
        recu_tree = rule_recu::rightestleft(recu_tree);
    auto recu_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
    // 将 duration 转换为秒  
    double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

    auto hand_start = std::chrono::high_resolution_clock::now();
        hand_tree = rule_hand::rightestleft(hand_tree);
    auto hand_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
    // 将 duration 转换为秒  
    double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_testModel() && theConfig.get_data()){
    print_tree(copy_tree);   cout<<endl;
    print_tree(addr_tree);   cout<<endl;
    print_tree(hand_tree);   cout<<endl;
    print_tree(recu_tree);   cout<<endl;
  }
}

void
RuleTree::test_tree_change(int deque_size)
{
    std::deque<uint64_t> num_deque = generateRandomNumbers(deque_size);
    int mid_num = deque_size /2;
    // checkRandomDeque(num_deque);

    tree<uint64_t> init_tree = tree<uint64_t>::Tip();
    for(uint64_t num : num_deque){
        init_tree = rule_recu::inserttree(num, std::move(init_tree));
    }
    tree<uint64_t> copy_tree = init_tree;
    tree<uint64_t> addr_tree = init_tree;
    tree<uint64_t> hand_tree = init_tree;
    tree<uint64_t> recu_tree = init_tree;
    // print_tree(copy_tree);

    auto copy_start = std::chrono::high_resolution_clock::now();
        copy_tree = rule_raw::changetree(num_deque[mid_num], uint64_t(0), copy_tree);
    auto copy_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
    // 将 duration 转换为秒  
    double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

    auto addr_start = std::chrono::high_resolution_clock::now();
        addr_tree = rule_addr::changetree(num_deque[mid_num], uint64_t(0), addr_tree);
    auto addr_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
    // 将 duration 转换为秒  
    double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

    auto recu_start = std::chrono::high_resolution_clock::now();
        recu_tree = rule_recu::changetree(num_deque[mid_num], uint64_t(0), recu_tree);
    auto recu_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
    // 将 duration 转换为秒  
    double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

    auto hand_start = std::chrono::high_resolution_clock::now();
        hand_tree = rule_hand::changetree(num_deque[mid_num], uint64_t(0), hand_tree);
    auto hand_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
    // 将 duration 转换为秒  
    double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_testModel() && theConfig.get_data()){
    print_tree(init_tree);   cout<<endl;
    print_tree(copy_tree);   cout<<endl;
    print_tree(addr_tree);   cout<<endl;
    print_tree(recu_tree);   cout<<endl;
    print_tree(hand_tree);   cout<<endl;
  }
}

void
RuleTree::test_tree_search1(int deque_size)
{
    std::deque<uint64_t> num_deque = generateRandomNumbers(deque_size);
    int mid_num = deque_size /2;
    // checkRandomDeque(num_deque);

    tree<uint64_t> copy_tree = tree<uint64_t>::Tip();
    for(uint64_t num : num_deque){
        copy_tree = rule_recu::inserttree(num, std::move(copy_tree));
    }
    tree<uint64_t> addr_tree = copy_tree;
    tree<uint64_t> hand_tree = copy_tree;
    tree<uint64_t> recu_tree = copy_tree;
    // print_tree(copy_tree);

    auto copy_start = std::chrono::high_resolution_clock::now();
        bool res_raw = rule_raw::searchtree1(num_deque[mid_num], copy_tree);
    auto copy_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
    // 将 duration 转换为秒  
    double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

    auto addr_start = std::chrono::high_resolution_clock::now();
        bool res_addr = rule_addr::searchtree1(num_deque[mid_num], addr_tree);
    auto addr_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
    // 将 duration 转换为秒  
    double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

    auto recu_start = std::chrono::high_resolution_clock::now();
        bool res_recu = rule_recu::searchtree1(num_deque[mid_num], recu_tree);
    auto recu_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
    // 将 duration 转换为秒  
    double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

    auto hand_start = std::chrono::high_resolution_clock::now();
        bool res_hand = rule_hand::searchtree1(num_deque[mid_num], hand_tree);
    auto hand_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
    // 将 duration 转换为秒  
    double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

    if(theConfig.get_testModel() && theConfig.get_data()){
        cout<< res_raw << res_addr << res_recu << res_hand <<endl;
    // print_tree(copy_tree);
    // print_tree(addr_tree);
    // print_tree(hand_tree);
    // print_tree(recu_tree);
    }
}

void
RuleTree::test_tree_search2(int deque_size)
{
    std::deque<uint64_t> num_deque = generateRandomNumbers(deque_size);
    int mid_num = deque_size /2;
    // checkRandomDeque(num_deque);

    tree<uint64_t> copy_tree = tree<uint64_t>::Tip();
    for(uint64_t num : num_deque){
        copy_tree = rule_recu::inserttree(num, std::move(copy_tree));
    }
    tree<uint64_t> addr_tree = copy_tree;
    tree<uint64_t> hand_tree = copy_tree;
    tree<uint64_t> recu_tree = copy_tree;
    // print_tree(copy_tree);

    auto copy_start = std::chrono::high_resolution_clock::now();
        bool res_raw = rule_raw::searchtree2(num_deque[mid_num], copy_tree);
    auto copy_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
    // 将 duration 转换为秒  
    double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;


    auto addr_start = std::chrono::high_resolution_clock::now();
        bool res_addr = rule_addr::searchtree2(num_deque[mid_num], addr_tree);
    auto addr_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
    // 将 duration 转换为秒  
    double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** addr time: " << addr_seconds << " s "<<endl;


    auto recu_start = std::chrono::high_resolution_clock::now();
        bool res_recu = rule_recu::searchtree2(num_deque[mid_num], recu_tree);
    auto recu_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
    // 将 duration 转换为秒  
    double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

    auto hand_start = std::chrono::high_resolution_clock::now();
        bool res_hand = rule_hand::searchtree2(num_deque[mid_num], hand_tree);
    auto hand_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
    // 将 duration 转换为秒  
    double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

    if(theConfig.get_testModel() && theConfig.get_data()){
        cout<< res_raw << res_addr << res_recu << res_hand <<endl;
    // print_tree(copy_tree);
    // print_tree(addr_tree);
    // print_tree(hand_tree);
    // print_tree(recu_tree);
    }
}

void
RuleTree::test_tree_search3(int deque_size)
{
    std::deque<uint64_t> num_deque = generateRandomNumbers(deque_size);
    int mid_num = deque_size /2;
    // checkRandomDeque(num_deque);

    tree<uint64_t> copy_tree = tree<uint64_t>::Tip();
    for(uint64_t num : num_deque){
        copy_tree = rule_recu::inserttree(num, std::move(copy_tree));
    }
    tree<uint64_t> addr_tree = copy_tree;
    tree<uint64_t> hand_tree = copy_tree;
    tree<uint64_t> recu_tree = copy_tree;
    // print_tree(copy_tree);

    auto copy_start = std::chrono::high_resolution_clock::now();
        bool res_raw = rule_raw::searchtree3(num_deque[mid_num], copy_tree);
    auto copy_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
    // 将 duration 转换为秒  
    double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

    auto addr_start = std::chrono::high_resolution_clock::now();
        bool res_addr = rule_addr::searchtree3(num_deque[mid_num], addr_tree);
    auto addr_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
    // 将 duration 转换为秒  
    double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** addr time: " << addr_seconds << " s "<<endl;


    auto recu_start = std::chrono::high_resolution_clock::now();
        bool res_recu = rule_recu::searchtree3(num_deque[mid_num], recu_tree);
    auto recu_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
    // 将 duration 转换为秒  
    double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

    auto hand_start = std::chrono::high_resolution_clock::now();
        bool res_hand = rule_hand::searchtree3(num_deque[mid_num], hand_tree);
    auto hand_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
    // 将 duration 转换为秒  
    double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

    if(theConfig.get_testModel() && theConfig.get_data()){
        cout<< res_raw << res_addr << res_recu << res_hand <<endl;
    // print_tree(copy_tree);
    // print_tree(addr_tree);
    // print_tree(hand_tree);
    // print_tree(recu_tree);
    }
}

void
RuleTree::test_tree_delroot(int deque_size)
{
    std::deque<uint64_t> num_deque = generateRandomNumbers(deque_size);
    int mid_num = deque_size /2;
    // checkRandomDeque(num_deque);

    tree<uint64_t> copy_tree = tree<uint64_t>::Tip();
    for(uint64_t num : num_deque){
        copy_tree = rule_recu::inserttree(num, std::move(copy_tree));
    }
    tree<uint64_t> addr_tree = copy_tree;
    tree<uint64_t> hand_tree = copy_tree;
    tree<uint64_t> recu_tree = copy_tree;

    auto copy_start = std::chrono::high_resolution_clock::now();
        copy_tree = rule_raw::deltreeroot(copy_tree);
    auto copy_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
    // 将 duration 转换为秒  
    double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

    auto addr_start = std::chrono::high_resolution_clock::now();
        addr_tree = rule_addr::deltreeroot(addr_tree);
    auto addr_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
    // 将 duration 转换为秒  
    double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

    auto recu_start = std::chrono::high_resolution_clock::now();
        recu_tree = rule_recu::deltreeroot(recu_tree);
    auto recu_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
    // 将 duration 转换为秒  
    double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

    auto hand_start = std::chrono::high_resolution_clock::now();
        hand_tree = rule_hand::deltreeroot(hand_tree);
    auto hand_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
    // 将 duration 转换为秒  
    double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

    if(theConfig.get_testModel() && theConfig.get_data()){
        print_tree(copy_tree);  cout<<endl;
        print_tree(addr_tree);  cout<<endl;
        print_tree(recu_tree);  cout<<endl;
        print_tree(hand_tree);  cout<<endl;
    }
}

void
RuleTree::test_tree_tolist(int deque_size)
{
    std::deque<uint64_t> num_deque = generateRandomNumbers(deque_size);
    int mid_num = deque_size /2;
    // checkRandomDeque(num_deque);

    tree<uint64_t> copy_tree = tree<uint64_t>::Tip();
    for(uint64_t num : num_deque){
        copy_tree = rule_recu::inserttree(num, std::move(copy_tree));
    }
    // tree<uint64_t> addr_tree = copy_tree;
    // tree<uint64_t> recu_tree = copy_tree;
    // tree<uint64_t> hand_tree = copy_tree;
    // print_tree(copy_tree);

    auto copy_start = std::chrono::high_resolution_clock::now();
        std::deque<uint64_t> copy_list = rule_raw::transtolist(copy_tree);
    auto copy_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
    // 将 duration 转换为秒  
    double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;


    auto addr_start = std::chrono::high_resolution_clock::now();
        std::deque<uint64_t> addr_list = rule_addr::transtolist(copy_tree);
    auto addr_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
    // 将 duration 转换为秒  
    double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** addr time: " << addr_seconds << " s "<<endl;


    auto recu_start = std::chrono::high_resolution_clock::now();
        std::deque<uint64_t> recu_list = rule_recu::transtolist(copy_tree);
    auto recu_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
    // 将 duration 转换为秒  
    double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

    auto hand_start = std::chrono::high_resolution_clock::now();
        std::deque<uint64_t> hand_list = rule_hand::transtolist(copy_tree);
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
RuleTree::test_tree_sort(int deque_size)
{
    std::deque<uint64_t> num_deque = generateRandomNumbers(deque_size);
    int mid_num = deque_size /2;
    // checkRandomDeque(num_deque);

    tree<uint64_t> copy_tree = tree<uint64_t>::Tip();
    for(uint64_t num : num_deque){
        copy_tree = rule_recu::inserttree(num, std::move(copy_tree));
    }
    // print_tree(copy_tree);

    auto copy_start = std::chrono::high_resolution_clock::now();
        std::deque<uint64_t> copy_list = rule_raw::sorttree(copy_tree);
    auto copy_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
    // 将 duration 转换为秒  
    double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;


    auto addr_start = std::chrono::high_resolution_clock::now();
        std::deque<uint64_t> addr_list = rule_addr::sorttree(copy_tree);
    auto addr_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
    // 将 duration 转换为秒  
    double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** addr time: " << addr_seconds << " s "<<endl;


    auto recu_start = std::chrono::high_resolution_clock::now();
        std::deque<uint64_t> recu_list = rule_recu::sorttree(copy_tree);
    auto recu_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
    // 将 duration 转换为秒  
    double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** recu time: " << recu_seconds << " s "<<endl;

    auto hand_start = std::chrono::high_resolution_clock::now();
        std::deque<uint64_t> hand_list = rule_hand::sorttree(copy_tree);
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
