#include <chrono> //用于获取程序段运行的时间
#include <iomanip> // 用于 setprecision 和 fixed，获取精确的时间而不是科学计数法
#include <iostream>
#include <string>
#include <random>
#include <type_traits> //获取引用指向的地址
#include <list>

#include "snat_type.hpp"


std::deque<std::uint64_t> 
SnatTree::generateRandomNumbers(int count) {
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
SnatTree::checkRandomDeque(const std::deque<std::uint64_t> &num_deque)
{
    cout<<"Size: "<<num_deque.size()<<endl;
    for(size_t i=0; i<num_deque.size();++i){
        if(i%100 == 0){cout <<endl;}
        cout<<num_deque[i]<<" ";
    }
    cout<<endl;
}

tree<snat>
SnatTree::receive_tree(tree<snat> tree)
{
    return tree;
}
void
SnatTree::print_tree(const tree<snat> &tree)
{
    if(tree.is_Tip()) return ;
    cout<<snat_recu::natofsnat(tree.as_Node().p2())<<" ";

    print_tree(tree.as_Node().p1());
    print_tree(tree.as_Node().p3());
}


void
SnatTree::test_searchTree1(int deque_size)
{
    std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
    // checkRandomDeque(num_deque);
    snat back_num = snat_recu::snatofnat(num_deque.back());
    tree<snat> init_tree = tree<snat>::Tip();
    for(size_t i=0; i<num_deque.size(); i++){
        snat temp = snat_recu::snatofnat(num_deque[i]);
        init_tree = snat_recu::inserttree(temp, init_tree);
    }
    // print_tree(init_tree);  cout<<endl;

    tree<snat> copy_tree = init_tree;
    tree<snat> addr_tree = init_tree;
    tree<snat> recu_tree = init_tree;
    tree<snat> hand_tree = init_tree;

    auto copy_start = std::chrono::high_resolution_clock::now();
        bool res_copy = snat_raw::searchtree1(back_num, copy_tree);
    auto copy_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
    // 将 duration 转换为秒  
    double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

    auto addr_start = std::chrono::high_resolution_clock::now();
        bool res_addr =  snat_addr::searchtree1(back_num, addr_tree) ;
    auto addr_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
    // 将 duration 转换为秒  
    double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

    auto move_start = std::chrono::high_resolution_clock::now();
        bool res_recu =  snat_recu::searchtree1(back_num, recu_tree) ;
        // bool res_recu = false;
    auto move_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> move_elapsed = move_end - move_start;  
    // 将 duration 转换为秒  
    double move_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(move_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** recu time: " << move_seconds << " s "<<endl;

    auto hand_start = std::chrono::high_resolution_clock::now();
        bool res_hand =  snat_hand::searchtree1(back_num, hand_tree) ;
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
SnatTree::test_searchTree2(int deque_size)
{
    std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
    // checkRandomDeque(num_deque);
    snat back_num = snat_recu::snatofnat(num_deque.back());
    tree<snat> init_tree = tree<snat>::Tip();
    for(size_t i=0; i<num_deque.size(); i++){
        snat temp = snat_recu::snatofnat(num_deque[i]);
        init_tree = snat_recu::inserttree(temp, init_tree);
    }
    // print_tree(init_tree);  cout<<endl;

    tree<snat> copy_tree = init_tree;
    tree<snat> addr_tree = init_tree;
    tree<snat> recu_tree = init_tree;
    tree<snat> hand_tree = init_tree;

    auto copy_start = std::chrono::high_resolution_clock::now();
        bool res_copy = snat_raw::searchtree2(back_num, copy_tree);
    auto copy_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
    // 将 duration 转换为秒  
    double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

    auto addr_start = std::chrono::high_resolution_clock::now();
        bool res_addr = snat_addr::searchtree2(back_num, addr_tree) ;
    auto addr_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
    // 将 duration 转换为秒  
    double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

    auto move_start = std::chrono::high_resolution_clock::now();
        bool res_recu = snat_recu::searchtree2(back_num, recu_tree) ;
        // bool res_recu = false;
    auto move_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> move_elapsed = move_end - move_start;  
    // 将 duration 转换为秒  
    double move_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(move_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** recu time: " << move_seconds << " s "<<endl;

    auto hand_start = std::chrono::high_resolution_clock::now();
        bool res_hand = snat_hand::searchtree2(back_num, hand_tree) ;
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
SnatTree::test_searchTree3(int deque_size)
{
    std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
    // checkRandomDeque(num_deque);
    snat back_num = snat_recu::snatofnat(num_deque.back());
    tree<snat> init_tree = tree<snat>::Tip();
    for(size_t i=0; i<num_deque.size(); i++){
        snat temp = snat_recu::snatofnat(num_deque[i]);
        init_tree = snat_recu::inserttree(temp, init_tree);
    }
    // print_tree(init_tree);  cout<<endl;

    tree<snat> copy_tree = init_tree;
    tree<snat> addr_tree = init_tree;
    tree<snat> recu_tree = init_tree;
    tree<snat> hand_tree = init_tree;

    auto copy_start = std::chrono::high_resolution_clock::now();
        bool res_copy = snat_raw::searchtree3(back_num, copy_tree);
    auto copy_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
    // 将 duration 转换为秒  
    double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

    auto addr_start = std::chrono::high_resolution_clock::now();
        bool res_addr = snat_addr::searchtree3(back_num, addr_tree) ;
    auto addr_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
    // 将 duration 转换为秒  
    double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

    auto move_start = std::chrono::high_resolution_clock::now();
        bool res_recu = snat_recu::searchtree3(back_num, recu_tree) ;
        // bool res_recu = false;
    auto move_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> move_elapsed = move_end - move_start;  
    // 将 duration 转换为秒  
    double move_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(move_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** recu time: " << move_seconds << " s "<<endl;

    auto hand_start = std::chrono::high_resolution_clock::now();
        bool res_hand = snat_hand::searchtree3(back_num, hand_tree) ;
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
SnatTree::test_insertTree(int deque_size)
{
    std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
    // checkRandomDeque(num_deque);
    snat back_num = snat_recu::snatofnat(num_deque.back());
    num_deque.pop_back();
    tree<snat> init_tree = tree<snat>::Tip();
    for(size_t i=0; i<num_deque.size(); i++){
        snat temp = snat_recu::snatofnat(num_deque[i]);
        init_tree = snat_recu::inserttree(temp, init_tree);
    }
    // print_tree(init_tree);  cout<<endl;

    tree<snat> copy_tree = init_tree;
    tree<snat> addr_tree = init_tree;
    tree<snat> hand_tree = init_tree;
    tree<snat> move_tree = init_tree;
    
    auto copy_start = std::chrono::high_resolution_clock::now();
        copy_tree = snat_raw::inserttree(back_num, copy_tree);
    auto copy_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
    // 将 duration 转换为秒  
    double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

    auto addr_start = std::chrono::high_resolution_clock::now();
        addr_tree =  snat_addr::inserttree(back_num, addr_tree) ;
    auto addr_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
    // 将 duration 转换为秒  
    double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

    auto move_start = std::chrono::high_resolution_clock::now();
        move_tree =  snat_recu::inserttree(back_num, std::move(move_tree)) ;
    auto move_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> move_elapsed = move_end - move_start;  
    // 将 duration 转换为秒  
    double move_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(move_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** recu time: " << move_seconds << " s "<<endl;

    auto hand_start = std::chrono::high_resolution_clock::now();
        hand_tree =  snat_hand::inserttree(back_num, hand_tree) ;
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
SnatTree::test_rightest(int deque_size)
{
    std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
    // checkRandomDeque(num_deque);
    tree<snat> init_tree = tree<snat>::Tip();
    for(size_t i=0; i<num_deque.size(); i++){
        snat temp = snat_recu::snatofnat(num_deque[i]);
        init_tree = snat_recu::inserttree(temp, init_tree);
    }
    // print_tree(init_tree);  cout<<endl;

    auto copy_start = std::chrono::high_resolution_clock::now();
        snat res_copy = snat_raw::rightest(init_tree);
    auto copy_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
    // 将 duration 转换为秒  
    double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

    auto addr_start = std::chrono::high_resolution_clock::now();
        snat res_addr = snat_addr::rightest(init_tree) ;
    auto addr_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
    // 将 duration 转换为秒  
    double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

    auto move_start = std::chrono::high_resolution_clock::now();
        snat res_recu = snat_recu::rightest(init_tree) ;
    auto move_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> move_elapsed = move_end - move_start;  
    // 将 duration 转换为秒  
    double move_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(move_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** recu time: " << move_seconds << " s "<<endl;

    auto hand_start = std::chrono::high_resolution_clock::now();
        snat res_hand = snat_hand::rightest(init_tree) ;
    auto hand_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
    // 将 duration 转换为秒  
    double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

  if(theConfig.get_data() == 0){
    cout<< snat_recu::natofsnat(res_copy) << "  ";
    cout<< snat_recu::natofsnat(res_addr) << "  ";
    cout<< snat_recu::natofsnat(res_recu) << "  ";
    cout<< snat_recu::natofsnat(res_hand) << endl;

    // print_tree(copy_tree);   cout<<endl;
    // print_tree(addr_tree);   cout<<endl;
    // print_tree(move_tree);   cout<<endl;
    // print_tree(move_tree);   cout<<endl;
  }
}

void 
SnatTree::test_rightestleft(int deque_size)
{
    std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
    // checkRandomDeque(num_deque);
    tree<snat> init_tree = tree<snat>::Tip();
    for(size_t i=0; i<num_deque.size(); i++){
        snat temp = snat_recu::snatofnat(num_deque[i]);
        init_tree = snat_recu::inserttree(temp, init_tree);
    }
    // print_tree(init_tree);  cout<<endl;

    auto copy_start = std::chrono::high_resolution_clock::now();
        tree<snat> res_copy = snat_raw::rightestleft(init_tree);
    auto copy_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
    // 将 duration 转换为秒  
    double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

    auto addr_start = std::chrono::high_resolution_clock::now();
        tree<snat> res_addr = snat_addr::rightestleft(init_tree);
    auto addr_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
    // 将 duration 转换为秒  
    double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

    auto move_start = std::chrono::high_resolution_clock::now();
        tree<snat> res_recu = snat_recu::rightestleft(init_tree);
    auto move_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> move_elapsed = move_end - move_start;  
    // 将 duration 转换为秒  
    double move_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(move_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** recu time: " << move_seconds << " s "<<endl;

    auto hand_start = std::chrono::high_resolution_clock::now();
        tree<snat> res_hand = snat_hand::rightestleft(init_tree);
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
SnatTree::test_delroot(int deque_size)
{
    std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
    // checkRandomDeque(num_deque);
    tree<snat> init_tree = tree<snat>::Tip();
    for(size_t i=0; i<num_deque.size(); i++){
        snat temp = snat_recu::snatofnat(num_deque[i]);
        init_tree = snat_recu::inserttree(temp, init_tree);
    }
    // print_tree(init_tree);  cout<<endl;

    auto copy_start = std::chrono::high_resolution_clock::now();
        tree<snat> res_copy = snat_raw::deltreeroot(init_tree);
    auto copy_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
    // 将 duration 转换为秒  
    double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

    auto addr_start = std::chrono::high_resolution_clock::now();
        tree<snat> res_addr = snat_addr::deltreeroot(init_tree);
    auto addr_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
    // 将 duration 转换为秒  
    double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

    auto move_start = std::chrono::high_resolution_clock::now();
        tree<snat> res_recu = snat_recu::deltreeroot(init_tree);
    auto move_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> move_elapsed = move_end - move_start;  
    // 将 duration 转换为秒  
    double move_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(move_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** recu time: " << move_seconds << " s "<<endl;

    auto hand_start = std::chrono::high_resolution_clock::now();
        tree<snat> res_hand = snat_hand::deltreeroot(init_tree);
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
SnatTree::test_delete(int deque_size)
{
    std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
    // checkRandomDeque(num_deque);
    snat back_num = snat_recu::snatofnat(num_deque.back());
    tree<snat> init_tree = tree<snat>::Tip();
    for(size_t i=0; i<num_deque.size(); i++){
        snat temp = snat_recu::snatofnat(num_deque[i]);
        init_tree = snat_recu::inserttree(temp, init_tree);
    }
    // print_tree(init_tree);  cout<<endl;

    auto copy_start = std::chrono::high_resolution_clock::now();
        tree<snat> res_copy = snat_raw::deltree(back_num, init_tree);
    auto copy_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
    // 将 duration 转换为秒  
    double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

    auto addr_start = std::chrono::high_resolution_clock::now();
        tree<snat> res_addr = snat_addr::deltree(back_num, init_tree) ;
    auto addr_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
    // 将 duration 转换为秒  
    double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

    auto move_start = std::chrono::high_resolution_clock::now();
        tree<snat> res_recu = snat_recu::deltree(back_num, init_tree) ;
    auto move_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> move_elapsed = move_end - move_start;  
    // 将 duration 转换为秒  
    double move_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(move_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** recu time: " << move_seconds << " s "<<endl;

    auto hand_start = std::chrono::high_resolution_clock::now();
        tree<snat> res_hand = snat_hand::deltree(back_num, init_tree) ;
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
SnatTree::test_changeTree(int deque_size)
{
    std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size);
    // checkRandomDeque(num_deque);
    snat back_num = snat_recu::snatofnat(num_deque.back());
    snat target = snat_recu::snatofnat(num_deque.back()*10);
    tree<snat> init_tree = tree<snat>::Tip();
    for(size_t i=0; i<num_deque.size(); i++){
        snat temp = snat_recu::snatofnat(num_deque[i]);
        init_tree = snat_recu::inserttree(temp, init_tree);
    }
    // print_tree(init_tree);  cout<<endl;

    auto copy_start = std::chrono::high_resolution_clock::now();
        tree<snat> res_copy = snat_raw::changetree(back_num, target, init_tree);
    auto copy_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
    // 将 duration 转换为秒  
    double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

    auto addr_start = std::chrono::high_resolution_clock::now();
        tree<snat> res_addr = snat_addr::changetree(back_num, target, init_tree) ;
    auto addr_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
    // 将 duration 转换为秒  
    double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** addr time: " << addr_seconds << " s "<<endl;

    auto move_start = std::chrono::high_resolution_clock::now();
        tree<snat> res_recu = snat_recu::changetree(back_num, target, init_tree) ;
    auto move_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> move_elapsed = move_end - move_start;  
    // 将 duration 转换为秒  
    double move_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(move_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** recu time: " << move_seconds << " s "<<endl;

    auto hand_start = std::chrono::high_resolution_clock::now();
        tree<snat> res_hand = snat_hand::changetree(back_num, target, init_tree) ;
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
SnatTree::test_tree_func(int deque_size)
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
SnatTree::test_tree_type()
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

    // copy_start = std::chrono::high_resolution_clock::now();
    //     bool res_10 = (snat_recu::snatofnat(10) <= snat_recu::snatofnat(10));
    // copy_end = std::chrono::high_resolution_clock::now();  
    // copy_elapsed = copy_end - copy_start;  
    // copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();    
    // std::cout << "*** 10<10? " << res_10 << "  time: " << copy_seconds << " s "<<endl;

    copy_start = std::chrono::high_resolution_clock::now();
        bool res_20 = (snat_recu::snatofnat(20) < snat_recu::snatofnat(20));
    copy_end = std::chrono::high_resolution_clock::now();  
    copy_elapsed = copy_end - copy_start;  
    copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();    
    std::cout << "*** 20<20? " << res_20 << "  time: " << copy_seconds << " s "<<endl;

    // copy_start = std::chrono::high_resolution_clock::now();
    //     bool res_21 = (snat_recu::snatofnat(21) <= snat_recu::snatofnat(21));
    // copy_end = std::chrono::high_resolution_clock::now();  
    // copy_elapsed = copy_end - copy_start;  
    // copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();    
    // std::cout << "*** 21<21? " << res_21 << "  time: " << copy_seconds << " s "<<endl;

    // copy_start = std::chrono::high_resolution_clock::now();
    //     bool res_22 = (snat_recu::snatofnat(22) <= snat_recu::snatofnat(22));
    // copy_end = std::chrono::high_resolution_clock::now();  
    // copy_elapsed = copy_end - copy_start;  
    // copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();    
    // std::cout << "*** 22<22? " << res_22 << "  time: " << copy_seconds << " s "<<endl;

    copy_start = std::chrono::high_resolution_clock::now();
        bool res_23 = (snat_recu::snatofnat(40) < snat_recu::snatofnat(40));
    copy_end = std::chrono::high_resolution_clock::now();  
    copy_elapsed = copy_end - copy_start;  
    copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();    
    std::cout << "*** 40<40? " << res_23 << "  time: " << copy_seconds << " s "<<endl;

    copy_start = std::chrono::high_resolution_clock::now();
        bool res_24 = (snat_recu::snatofnat(60) < snat_recu::snatofnat(60));
    copy_end = std::chrono::high_resolution_clock::now();  
    copy_elapsed = copy_end - copy_start;  
    copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();    
    std::cout << "*** 60<60? " << res_24 << "  time: " << copy_seconds << " s "<<endl;

    copy_start = std::chrono::high_resolution_clock::now();
        bool res_25 = (snat_recu::snatofnat(80) < snat_recu::snatofnat(80));
    copy_end = std::chrono::high_resolution_clock::now();  
    copy_elapsed = copy_end - copy_start;  
    copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();    
    std::cout << "*** 80<80? " << res_25 << "  time: " << copy_seconds << " s "<<endl;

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
SnatTree::test_tree_move(int deque_size)
{
    std::deque<uint64_t> num_deque = generateRandomNumbers(deque_size);
    tree<snat> init_tree = tree<snat>::Tip();
    for(size_t i=0; i<num_deque.size(); i++){
        snat temp = snat_recu::snatofnat(num_deque[i]);
        init_tree = snat_recu::inserttree(temp, init_tree);
    }

    auto copy_start = std::chrono::high_resolution_clock::now();
        tree<snat> res_copy = init_tree;
    auto copy_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
    // 将 duration 转换为秒  
    double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

    auto addr_start = std::chrono::high_resolution_clock::now();
        tree<snat> res_addr =  std::move(init_tree) ;
    auto addr_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
    // 将 duration 转换为秒  
    double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** move time: " << addr_seconds << " s "<<endl;

    if(theConfig.get_data() == 0 == 0){
        print_tree(res_copy); cout<<endl;
        print_tree(res_addr); cout<<endl;
    }
}
