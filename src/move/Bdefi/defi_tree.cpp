#include <chrono> //用于获取程序段运行的时间
#include <iomanip> // 用于 setprecision 和 fixed，获取精确的时间而不是科学计数法
#include <iostream>
#include <string>
#include <random>
#include <type_traits> //获取引用指向的地址
#include <list>

#include "defi_type.hpp"

std::deque<std::uint64_t> 
DefiTree::generateRandomNumbers(int count) {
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
        randomNumbers.push_back(dis(gen));
    }

    return randomNumbers;
}
void
DefiTree::checkRandomDeque(const std::deque<std::uint64_t> &num_deque)
{
    cout<<"Size: "<<num_deque.size()<<endl;
    for(size_t i=0; i<num_deque.size();++i){
        if(i%100 == 0){cout <<endl;}
        cout<<num_deque[i]<<" ";
    }
    cout<<endl;
}

tree<uint64_t>
DefiTree::receive_tree(tree<uint64_t> tree)
{
    return tree;
}
void
DefiTree::print_tree(const tree<uint64_t> &tree)
{
    if(tree.is_Tip()) return ;
    cout<<tree.as_Node().p2()<<" ";

    print_tree(tree.as_Node().p1());
    print_tree(tree.as_Node().p3());
}


void
DefiTree::test_searchTree1(int deque_size)
{
    std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
    // checkRandomDeque(num_deque);
    uint64_t back_num = (num_deque.back());
    tree<uint64_t> init_tree = tree<uint64_t>::Tip();
    for(size_t i=0; i<num_deque.size(); i++){
        uint64_t temp = (num_deque[i]);
        init_tree = defi_recu::inserttree(temp, init_tree);
    }
    // print_tree(init_tree);  cout<<endl;

    tree<uint64_t> copy_tree = init_tree;
    tree<uint64_t> addr_tree = init_tree;
    tree<uint64_t> recu_tree = init_tree;
    tree<uint64_t> hand_tree = init_tree;

    auto copy_start = std::chrono::high_resolution_clock::now();
        bool res_copy = defi_raw::searchtree1(back_num, copy_tree);
    auto copy_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
    // 将 duration 转换为秒  
    double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

    auto addr_start = std::chrono::high_resolution_clock::now();
        bool res_addr =  defi_addr::searchtree1(back_num, addr_tree) ;
    auto addr_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
    // 将 duration 转换为秒  
    double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

    auto move_start = std::chrono::high_resolution_clock::now();
        bool res_recu =  defi_recu::searchtree1(back_num, recu_tree) ;
        // bool res_recu = false;
    auto move_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> move_elapsed = move_end - move_start;  
    // 将 duration 转换为秒  
    double move_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(move_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** recu time: " << move_seconds << " s "<<endl;

    auto hand_start = std::chrono::high_resolution_clock::now();
        bool res_hand =  defi_hand::searchtree1(back_num, hand_tree) ;
    auto hand_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
    // 将 duration 转换为秒  
    double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

    cout<< res_copy << res_addr << res_recu << res_hand <<endl;

  if(theConfig.get_data() == 0){
    print_tree(copy_tree);   cout<<endl;
    print_tree(addr_tree);   cout<<endl;
    print_tree(recu_tree);   cout<<endl;
    print_tree(hand_tree);   cout<<endl;
  }
}

void
DefiTree::test_searchTree2(int deque_size)
{
    std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
    // checkRandomDeque(num_deque);
    uint64_t back_num = (num_deque.back());
    tree<uint64_t> init_tree = tree<uint64_t>::Tip();
    for(size_t i=0; i<num_deque.size(); i++){
        uint64_t temp = (num_deque[i]);
        init_tree = defi_recu::inserttree(temp, init_tree);
    }
    // print_tree(init_tree);  cout<<endl;

    auto copy_start = std::chrono::high_resolution_clock::now();
        bool res_copy = defi_raw::searchtree2(back_num, init_tree);
    auto copy_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
    // 将 duration 转换为秒  
    double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

    auto addr_start = std::chrono::high_resolution_clock::now();
        bool res_addr =  defi_addr::searchtree2(back_num, init_tree) ;
    auto addr_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
    // 将 duration 转换为秒  
    double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

    auto move_start = std::chrono::high_resolution_clock::now();
        bool res_recu =  defi_recu::searchtree2(back_num, init_tree) ;
        // bool res_recu = false;
    auto move_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> move_elapsed = move_end - move_start;  
    // 将 duration 转换为秒  
    double move_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(move_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** recu time: " << move_seconds << " s "<<endl;

    auto hand_start = std::chrono::high_resolution_clock::now();
        bool res_hand =  defi_hand::searchtree2(back_num, init_tree) ;
    auto hand_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
    // 将 duration 转换为秒  
    double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_data() == 0){
    cout<< res_copy << res_addr << res_recu << res_hand <<endl;

    // print_tree(copy_tree);   cout<<endl;
    // print_tree(addr_tree);   cout<<endl;
    // print_tree(move_tree);   cout<<endl;
    // print_tree(move_tree);   cout<<endl;
  }
}

void 
DefiTree::test_searchTree3(int deque_size)
{
    std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
    // checkRandomDeque(num_deque);
    uint64_t back_num = (num_deque.back());
    tree<uint64_t> init_tree = tree<uint64_t>::Tip();
    for(size_t i=0; i<num_deque.size(); i++){
        uint64_t temp = (num_deque[i]);
        init_tree = defi_recu::inserttree(temp, init_tree);
    }
    // print_tree(init_tree);  cout<<endl;

    auto copy_start = std::chrono::high_resolution_clock::now();
        bool res_copy = defi_raw::searchtree3(back_num, init_tree);
    auto copy_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
    // 将 duration 转换为秒  
    double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

    auto addr_start = std::chrono::high_resolution_clock::now();
        bool res_addr =  defi_addr::searchtree3(back_num, init_tree) ;
    auto addr_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
    // 将 duration 转换为秒  
    double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

    auto move_start = std::chrono::high_resolution_clock::now();
        bool res_recu =  defi_recu::searchtree3(back_num, init_tree) ;
        // bool res_recu = false;
    auto move_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> move_elapsed = move_end - move_start;  
    // 将 duration 转换为秒  
    double move_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(move_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** recu time: " << move_seconds << " s "<<endl;

    auto hand_start = std::chrono::high_resolution_clock::now();
        bool res_hand =  defi_hand::searchtree3(back_num, init_tree) ;
    auto hand_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
    // 将 duration 转换为秒  
    double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_data() == 0){
    cout<< res_copy << res_addr << res_recu << res_hand <<endl;

    // print_tree(copy_tree);   cout<<endl;
    // print_tree(addr_tree);   cout<<endl;
    // print_tree(move_tree);   cout<<endl;
    // print_tree(move_tree);   cout<<endl;
  }
}

void
DefiTree::test_insertTree(int deque_size)
{
    std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
    // checkRandomDeque(num_deque);
    uint64_t back_num = (num_deque.back());
    num_deque.pop_back();
    tree<uint64_t> init_tree = tree<uint64_t>::Tip();
    for(size_t i=0; i<num_deque.size(); i++){
        uint64_t temp = (num_deque[i]);
        init_tree = defi_recu::inserttree(temp, init_tree);
    }
    // print_tree(init_tree);  cout<<endl;

    tree<uint64_t> copy_tree = init_tree;
    tree<uint64_t> addr_tree = init_tree;
    tree<uint64_t> hand_tree = init_tree;
    tree<uint64_t> move_tree = init_tree;
    
    auto copy_start = std::chrono::high_resolution_clock::now();
        copy_tree = defi_raw::inserttree(back_num, copy_tree);
    auto copy_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
    // 将 duration 转换为秒  
    double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

    auto addr_start = std::chrono::high_resolution_clock::now();
        addr_tree =  defi_addr::inserttree(back_num, addr_tree) ;
    auto addr_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
    // 将 duration 转换为秒  
    double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

    auto move_start = std::chrono::high_resolution_clock::now();
        move_tree =  defi_recu::inserttree(back_num, move_tree) ;
    auto move_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> move_elapsed = move_end - move_start;  
    // 将 duration 转换为秒  
    double move_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(move_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** recu time: " << move_seconds << " s "<<endl;

    auto hand_start = std::chrono::high_resolution_clock::now();
        hand_tree =  defi_hand::inserttree(back_num, hand_tree) ;
    auto hand_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
    // 将 duration 转换为秒  
    double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_data() == 0){
    print_tree(copy_tree);   cout<<endl;
    print_tree(addr_tree);   cout<<endl;
    print_tree(move_tree);   cout<<endl;
    print_tree(move_tree);   cout<<endl;
  }
}

void
DefiTree::test_rightest(int deque_size)
{
    std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
    // checkRandomDeque(num_deque);
    tree<uint64_t> init_tree = tree<uint64_t>::Tip();
    for(size_t i=0; i<num_deque.size(); i++){
        uint64_t temp = (num_deque[i]);
        init_tree = defi_recu::inserttree(temp, init_tree);
    }
    // print_tree(init_tree);  cout<<endl;

    auto copy_start = std::chrono::high_resolution_clock::now();
        uint64_t res_copy = defi_raw::rightest(init_tree);
    auto copy_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
    // 将 duration 转换为秒  
    double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

    auto addr_start = std::chrono::high_resolution_clock::now();
        uint64_t res_addr =  defi_addr::rightest(init_tree) ;
    auto addr_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
    // 将 duration 转换为秒  
    double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

    auto move_start = std::chrono::high_resolution_clock::now();
        uint64_t res_recu =  defi_recu::rightest(init_tree) ;
    auto move_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> move_elapsed = move_end - move_start;  
    // 将 duration 转换为秒  
    double move_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(move_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** recu time: " << move_seconds << " s "<<endl;

    auto hand_start = std::chrono::high_resolution_clock::now();
        uint64_t res_hand =  defi_hand::rightest(init_tree) ;
    auto hand_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
    // 将 duration 转换为秒  
    double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_data() == 0){
    cout<< res_copy << "  ";
    cout<< res_addr << "  ";
    cout<< res_recu << "  ";
    cout<< res_hand << endl;

    // print_tree(copy_tree);   cout<<endl;
    // print_tree(addr_tree);   cout<<endl;
    // print_tree(move_tree);   cout<<endl;
    // print_tree(move_tree);   cout<<endl;
  }
}

void 
DefiTree::test_rightestleft(int deque_size)
{
    std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
    // checkRandomDeque(num_deque);
    tree<uint64_t> init_tree = tree<uint64_t>::Tip();
    for(size_t i=0; i<num_deque.size(); i++){
        uint64_t temp = (num_deque[i]);
        init_tree = defi_recu::inserttree(temp, init_tree);
    }
    // print_tree(init_tree);  cout<<endl;

    auto copy_start = std::chrono::high_resolution_clock::now();
        tree<uint64_t> res_copy = defi_raw::rightestleft(init_tree);
    auto copy_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
    // 将 duration 转换为秒  
    double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

    auto addr_start = std::chrono::high_resolution_clock::now();
        tree<uint64_t> res_addr = defi_addr::rightestleft(init_tree);
    auto addr_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
    // 将 duration 转换为秒  
    double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

    auto move_start = std::chrono::high_resolution_clock::now();
        tree<uint64_t> res_recu = defi_recu::rightestleft(init_tree);
    auto move_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> move_elapsed = move_end - move_start;  
    // 将 duration 转换为秒  
    double move_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(move_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** recu time: " << move_seconds << " s "<<endl;

    auto hand_start = std::chrono::high_resolution_clock::now();
        tree<uint64_t> res_hand = defi_hand::rightestleft(init_tree);
    auto hand_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
    // 将 duration 转换为秒  
    double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_data() == 0){
    print_tree(res_copy);   cout<<endl;
    print_tree(res_addr);   cout<<endl;
    print_tree(res_recu);   cout<<endl;
    print_tree(res_hand);   cout<<endl;
  }
}

void
DefiTree::test_delroot(int deque_size)
{
    std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
    // checkRandomDeque(num_deque);
    tree<uint64_t> init_tree = tree<uint64_t>::Tip();
    for(size_t i=0; i<num_deque.size(); i++){
        uint64_t temp = (num_deque[i]);
        init_tree = defi_recu::inserttree(temp, init_tree);
    }
    // print_tree(init_tree);  cout<<endl;

    auto copy_start = std::chrono::high_resolution_clock::now();
        tree<uint64_t> res_copy = defi_raw::deltreeroot(init_tree);
    auto copy_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
    // 将 duration 转换为秒  
    double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

    auto addr_start = std::chrono::high_resolution_clock::now();
        tree<uint64_t> res_addr = defi_addr::deltreeroot(init_tree);
    auto addr_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
    // 将 duration 转换为秒  
    double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

    auto move_start = std::chrono::high_resolution_clock::now();
        tree<uint64_t> res_recu = defi_recu::deltreeroot(init_tree);
    auto move_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> move_elapsed = move_end - move_start;  
    // 将 duration 转换为秒  
    double move_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(move_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** recu time: " << move_seconds << " s "<<endl;

    auto hand_start = std::chrono::high_resolution_clock::now();
        tree<uint64_t> res_hand = defi_hand::deltreeroot(init_tree);
    auto hand_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
    // 将 duration 转换为秒  
    double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_data() == 0){
    print_tree(res_copy);   cout<<endl;
    print_tree(res_addr);   cout<<endl;
    print_tree(res_recu);   cout<<endl;
    print_tree(res_hand);   cout<<endl;
  }
}

void
DefiTree::test_delete(int deque_size)
{
    std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
    // checkRandomDeque(num_deque);
    uint64_t back_num = (num_deque.back());
    tree<uint64_t> init_tree = tree<uint64_t>::Tip();
    for(size_t i=0; i<num_deque.size(); i++){
        uint64_t temp = (num_deque[i]);
        init_tree = defi_recu::inserttree(temp, init_tree);
    }
    // print_tree(init_tree);  cout<<endl;

    auto copy_start = std::chrono::high_resolution_clock::now();
        tree<uint64_t> res_copy = defi_raw::deltree(back_num, init_tree);
    auto copy_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
    // 将 duration 转换为秒  
    double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

    auto addr_start = std::chrono::high_resolution_clock::now();
        tree<uint64_t> res_addr =  defi_addr::deltree(back_num, init_tree) ;
    auto addr_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
    // 将 duration 转换为秒  
    double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

    auto move_start = std::chrono::high_resolution_clock::now();
        tree<uint64_t> res_recu =  defi_recu::deltree(back_num, init_tree) ;
    auto move_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> move_elapsed = move_end - move_start;  
    // 将 duration 转换为秒  
    double move_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(move_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** recu time: " << move_seconds << " s "<<endl;

    auto hand_start = std::chrono::high_resolution_clock::now();
        tree<uint64_t> res_hand =  defi_hand::deltree(back_num, init_tree) ;
    auto hand_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
    // 将 duration 转换为秒  
    double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_data() == 0){
    print_tree(res_copy);   cout<<endl;
    print_tree(res_addr);   cout<<endl;
    print_tree(res_recu);   cout<<endl;
    print_tree(res_hand);   cout<<endl;
  }
}

void
DefiTree::test_changeTree(int deque_size)
{
    std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
    // checkRandomDeque(num_deque);
    uint64_t back_num = (num_deque.back());
    uint64_t target = (num_deque.back()*10);
    tree<uint64_t> init_tree = tree<uint64_t>::Tip();
    for(size_t i=0; i<num_deque.size(); i++){
        uint64_t temp = (num_deque[i]);
        init_tree = defi_recu::inserttree(temp, init_tree);
    }
    // print_tree(init_tree);  cout<<endl;

    auto copy_start = std::chrono::high_resolution_clock::now();
        tree<uint64_t> res_copy = defi_raw::changetree(back_num, target, init_tree);
    auto copy_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
    // 将 duration 转换为秒  
    double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

    auto addr_start = std::chrono::high_resolution_clock::now();
        tree<uint64_t> res_addr =  defi_addr::changetree(back_num, target, init_tree) ;
    auto addr_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
    // 将 duration 转换为秒  
    double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

    auto move_start = std::chrono::high_resolution_clock::now();
        tree<uint64_t> res_recu =  defi_recu::changetree(back_num, target, init_tree) ;
    auto move_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> move_elapsed = move_end - move_start;  
    // 将 duration 转换为秒  
    double move_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(move_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** recu time: " << move_seconds << " s "<<endl;

    auto hand_start = std::chrono::high_resolution_clock::now();
        tree<uint64_t> res_hand =  defi_hand::changetree(back_num, target, init_tree) ;
    auto hand_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
    // 将 duration 转换为秒  
    double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

    if(theConfig.get_data() == 0){
        print_tree(res_copy);   cout<<endl;
        print_tree(res_addr);   cout<<endl;
        print_tree(res_recu);   cout<<endl;
        print_tree(res_hand);   cout<<endl;
    }
}

void
DefiTree::test_tree_func(int deque_size)
{
  cout<<"SearchTree1 "<<endl;
  test_searchTree1(deque_size); cout<<endl;

  cout<<"SearchTree2 "<<endl;
  test_searchTree2(deque_size); cout<<endl;

  cout<<"SearchTree3 "<<endl;
  test_searchTree3(deque_size); cout<<endl;

  cout<<"InsertTree "<<endl;
  test_insertTree(deque_size); cout<<endl;

  cout<<"RightestTree "<<endl;
  test_rightest(deque_size); cout<<endl;

  cout<<"RightestLeft "<<endl;
  test_rightestleft(deque_size); cout<<endl;

  cout<<"DelTreeRoot "<<endl;
  test_delroot(deque_size); cout<<endl;

  cout<<"DelTree "<<endl;
  test_delete(deque_size); cout<<endl;

  cout<<"ChangeTree "<<endl;
  test_changeTree(deque_size); cout<<endl;

}

void
DefiTree::test_tree_move(int deque_size)
{
    std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
    // checkRandomDeque(num_deque);
    uint64_t back_num = (num_deque.back());
    num_deque.pop_back();
    tree<uint64_t> init_tree = tree<uint64_t>::Tip();
    for(size_t i=0; i<num_deque.size(); i++){
        uint64_t temp = (num_deque[i]);
        init_tree = defi_recu::inserttree(temp, init_tree);
    }

    auto func_start = std::chrono::high_resolution_clock::now();
        tree<uint64_t> func_tree =  defi_raw::copy_tree(init_tree) ;
    auto func_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> func_elapsed = func_end - func_start;  
    // 将 duration 转换为秒  
    double func_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(func_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** func time: " << func_seconds << " s "<<endl;

    auto copy_start = std::chrono::high_resolution_clock::now();
        tree<uint64_t> copy_tree = init_tree;
    auto copy_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
    // 将 duration 转换为秒  
    double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** copy time: " << copy_seconds << " s "<<endl;

    auto move_start = std::chrono::high_resolution_clock::now();
        tree<uint64_t> move_tree =  std::move(init_tree) ;
    auto move_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> move_elapsed = move_end - move_start;  
    // 将 duration 转换为秒  
    double move_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(move_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** move time: " << move_seconds << " s "<<endl;

    if(theConfig.get_data() == 0){
        print_tree(func_tree);        cout << endl;
        print_tree(copy_tree);        cout << endl;
        print_tree(move_tree);        cout<<endl;
    }   
}
