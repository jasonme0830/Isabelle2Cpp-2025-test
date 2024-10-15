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


//non-recursive
void
DefiTree::test_delroot(const std::deque<int> &deque_size)
{
    std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size.back()+1);
    // checkRandomDeque(num_deque);

    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数

    size_t deque_pos = 0;
    tree<uint64_t> init_tree = tree<uint64_t>::Tip();
    for(int i=0; i<deque_size.back(); i++){
        init_tree = defi_recu::inserttree(num_deque[i], init_tree);

        if(i == (deque_size[deque_pos]-1)){
            deque_pos++;
            auto copy_start = std::chrono::high_resolution_clock::now();
                auto res_copy = defi_raw::deltreeroot(init_tree);
            auto copy_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
            double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
            
            auto recu_start = std::chrono::high_resolution_clock::now();
                auto res_recu =  defi_recu::deltreeroot(init_tree) ;
            auto recu_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
            double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count(); 
            
            auto hand_start = std::chrono::high_resolution_clock::now();
                auto res_hand =  defi_hand::deltreeroot(init_tree) ;
            auto hand_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
            double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
            
            cout<<endl<<deque_size[deque_pos-1]<<endl;
            std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;
            std::cout << "*** recu time: " << recu_seconds << " s "<<endl;
            std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

            if(theConfig.get_data() == 0){
                print_tree(init_tree);   cout<<endl;
                print_tree(res_copy);   cout<<endl;
                print_tree(res_recu);   cout<<endl;
                print_tree(res_hand);   cout<<endl;
            }
        }
    }
}
void
DefiTree::test_addroot(const std::deque<int> &deque_size)
{
    std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size.back()+1);
    // checkRandomDeque(num_deque);

    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数

    size_t deque_pos = 0;
    tree<uint64_t> init_tree = tree<uint64_t>::Tip();
    for(int i=0; i<deque_size.back(); i++){
        init_tree = defi_recu::inserttree(num_deque[i], init_tree);

        if(i == (deque_size[deque_pos]-1)){
            deque_pos++;
            if(theConfig.get_data() == 0){
                print_tree(init_tree);   cout<<endl;
            }
            uint64_t temp = (num_deque[i+1]);

            auto copy_start = std::chrono::high_resolution_clock::now();
                auto res_copy = defi_raw::addtreeroot(temp, init_tree);
            auto copy_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
            double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
            
            auto recu_start = std::chrono::high_resolution_clock::now();
                auto res_recu =  defi_recu::addtreeroot(temp, init_tree) ;
            auto recu_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
            double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count(); 
            
            auto hand_start = std::chrono::high_resolution_clock::now();
                auto res_hand =  defi_hand::addtreeroot(temp, init_tree) ;
            auto hand_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
            double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
            
            cout<<endl<<deque_size[deque_pos-1]<<endl;
            std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;
            std::cout << "*** recu time: " << recu_seconds << " s "<<endl;
            std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

            if(theConfig.get_data() == 0){
                print_tree(res_copy);   cout<<endl;
                print_tree(res_recu);   cout<<endl;
                print_tree(res_hand);   cout<<endl;
            }
        }
    }
}


//recursive
void
DefiTree::test_searchTree1(const std::deque<int> &deque_size)
{
    std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size.back()+1);
    // checkRandomDeque(num_deque);

    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数

    size_t deque_pos = 0;
    tree<uint64_t> init_tree = tree<uint64_t>::Tip();
    for(int i=0; i<deque_size.back(); i++){
        init_tree = defi_recu::inserttree(num_deque[i], move(init_tree));

        if(i == (deque_size[deque_pos]-1)){
            deque_pos++;
            if(theConfig.get_data() == 0){
                print_tree(init_tree);   cout<<endl;
            }
            uint64_t temp = (num_deque[i]);

            auto copy_start = std::chrono::high_resolution_clock::now();
                bool res_copy = defi_raw::searchtree2(temp, init_tree);
            auto copy_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
            double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
            
            auto recu_start = std::chrono::high_resolution_clock::now();
            bool res_recu =  defi_recu::searchtree2(temp, init_tree) ;
            auto recu_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
            double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count(); 
            
            auto hand_start = std::chrono::high_resolution_clock::now();
                bool res_hand =  defi_hand::searchtree2(temp, init_tree) ;
            auto hand_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
            double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
            
            cout<<endl<<deque_size[deque_pos-1]<<endl;
            std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;
            std::cout << "*** recu time: " << recu_seconds << " s "<<endl;
            std::cout << "*** hand time: " << hand_seconds << " s "<<endl;
            cout<< res_copy << res_recu << res_hand <<endl;

            if(theConfig.get_data() == 0){
                print_tree(init_tree);   cout<<endl;
            }
        }
    }
}
void
DefiTree::test_searchTree2(const std::deque<int> &deque_size)
{
    std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size.back()+1);
    // checkRandomDeque(num_deque);

    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数

    size_t deque_pos = 0;
    tree<uint64_t> init_tree = tree<uint64_t>::Tip();
    for(int i=0; i<deque_size.back(); i++){
        init_tree = defi_recu::inserttree(num_deque[i], move(init_tree));

        if(i == (deque_size[deque_pos]-1)){
            deque_pos++;
            if(theConfig.get_data() == 0){
                print_tree(init_tree);   cout<<endl;
            }
            uint64_t temp = (num_deque[i]);

            auto copy_start = std::chrono::high_resolution_clock::now();
                bool res_copy = defi_raw::searchtree2(temp, init_tree);
            auto copy_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
            double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
            
            auto recu_start = std::chrono::high_resolution_clock::now();
            bool res_recu =  defi_recu::searchtree2(temp, init_tree) ;
            auto recu_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
            double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count(); 
            
            auto hand_start = std::chrono::high_resolution_clock::now();
                bool res_hand =  defi_hand::searchtree2(temp, init_tree) ;
            auto hand_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
            double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
            
            cout<<endl<<deque_size[deque_pos-1]<<endl;
            std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;
            std::cout << "*** recu time: " << recu_seconds << " s "<<endl;
            std::cout << "*** hand time: " << hand_seconds << " s "<<endl;
            cout<< res_copy << res_recu << res_hand <<endl;

            if(theConfig.get_data() == 0){
                print_tree(init_tree);   cout<<endl;
            }
        }
    }
}
void 
DefiTree::test_searchTree3(const std::deque<int> &deque_size)
{
    std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size.back()+1);
    // checkRandomDeque(num_deque);

    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数

    size_t deque_pos = 0;
    tree<uint64_t> init_tree = tree<uint64_t>::Tip();
    for(int i=0; i<deque_size.back(); i++){
        init_tree = defi_recu::inserttree(num_deque[i], move(init_tree));

        if(i == (deque_size[deque_pos]-1)){
            deque_pos++;
            if(theConfig.get_data() == 0){
                print_tree(init_tree);   cout<<endl;
            }
            uint64_t temp = (num_deque[i]);

            auto copy_start = std::chrono::high_resolution_clock::now();
                bool res_copy = defi_raw::searchtree2(temp, init_tree);
            auto copy_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
            double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
            
            auto recu_start = std::chrono::high_resolution_clock::now();
            bool res_recu =  defi_recu::searchtree2(temp, init_tree) ;
            auto recu_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
            double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count(); 
            
            auto hand_start = std::chrono::high_resolution_clock::now();
                bool res_hand =  defi_hand::searchtree2(temp, init_tree) ;
            auto hand_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
            double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
            
            cout<<endl<<deque_size[deque_pos-1]<<endl;
            std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;
            std::cout << "*** recu time: " << recu_seconds << " s "<<endl;
            std::cout << "*** hand time: " << hand_seconds << " s "<<endl;
            cout<< res_copy << res_recu << res_hand <<endl;

            if(theConfig.get_data() == 0){
                print_tree(init_tree);   cout<<endl;
            }
        }
    }
}
void
DefiTree::test_insertTree(const std::deque<int> &deque_size)
{
    std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size.back()+1);
    // checkRandomDeque(num_deque);

    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数

    size_t deque_pos = 0;
    tree<uint64_t> init_tree = tree<uint64_t>::Tip();
    for(int i=0; i<deque_size.back(); i++){
        init_tree = defi_recu::inserttree(num_deque[i], move(init_tree));

        if(i == (deque_size[deque_pos]-1)){
            deque_pos++;
            if(theConfig.get_data() == 0){
                print_tree(init_tree);   cout<<endl;
            }
            uint64_t temp = (num_deque[i+1]);

            auto copy_start = std::chrono::high_resolution_clock::now();
                auto res_copy = defi_raw::inserttree(temp, init_tree);
            auto copy_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
            double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
            
            auto recu_start = std::chrono::high_resolution_clock::now();
                auto res_recu =  defi_recu::inserttree(num_deque[i], init_tree) ;
            auto recu_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
            double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count(); 
            
            auto hand_start = std::chrono::high_resolution_clock::now();
                auto res_hand =  defi_hand::inserttree(temp, init_tree) ;
            auto hand_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
            double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
            
            cout<<endl<<deque_size[deque_pos-1]<<endl;
            std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;
            std::cout << "*** recu time: " << recu_seconds << " s "<<endl;
            std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

            if(theConfig.get_data() == 0){
                print_tree(res_copy);   cout<<endl;
                print_tree(res_recu);   cout<<endl;
                print_tree(res_hand);   cout<<endl;
            }
        }
    }
}
void
DefiTree::test_delete(const std::deque<int> &deque_size)
{
    std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size.back()+1);
    // checkRandomDeque(num_deque);

    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数

    size_t deque_pos = 0;
    tree<uint64_t> init_tree = tree<uint64_t>::Tip();
    for(int i=0; i<deque_size.back(); i++){
         
        init_tree = defi_recu::inserttree(num_deque[i], move(init_tree));

        if(i == (deque_size[deque_pos]-1)){
            deque_pos++;
            if(theConfig.get_data() == 0){
                print_tree(init_tree);   cout<<endl;
            }
            uint64_t temp = (num_deque[i]);

            auto copy_start = std::chrono::high_resolution_clock::now();
                auto res_copy = defi_raw::deltree(temp, init_tree);
            auto copy_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
            double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
            
            auto recu_start = std::chrono::high_resolution_clock::now();
                auto res_recu =  defi_recu::deltree(temp, init_tree) ;
            auto recu_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
            double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count(); 
            
            auto hand_start = std::chrono::high_resolution_clock::now();
                auto res_hand =  defi_hand::deltree(temp, init_tree) ;
            auto hand_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
            double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
            
            cout<<endl<<deque_size[deque_pos-1]<<endl;
            std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;
            std::cout << "*** recu time: " << recu_seconds << " s "<<endl;
            std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

            if(theConfig.get_data() == 0){
                print_tree(init_tree);   cout<<endl;
                print_tree(res_copy);   cout<<endl;
                print_tree(res_recu);   cout<<endl;
                print_tree(res_hand);   cout<<endl;
            }
        }
    }
}
void
DefiTree::test_changeTree(const std::deque<int> &deque_size)
{
    std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size.back()+1);
    // checkRandomDeque(num_deque);

    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数

    size_t deque_pos = 0;
    tree<uint64_t> init_tree = tree<uint64_t>::Tip();
    for(int i=0; i<deque_size.back(); i++){
         
        init_tree = defi_recu::inserttree(num_deque[i], move(init_tree));

        if(i == (deque_size[deque_pos]-1)){
            deque_pos++;
            if(theConfig.get_data() == 0){
                print_tree(init_tree);   cout<<endl;
            }
            uint64_t temp = (num_deque[i]);
            uint64_t goal = temp / 2;

            auto copy_start = std::chrono::high_resolution_clock::now();
                auto res_copy = defi_raw::changetree(temp, goal, init_tree);
            auto copy_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
            double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
            
            auto recu_start = std::chrono::high_resolution_clock::now();
                auto res_recu =  defi_recu::changetree(temp, goal, init_tree) ;
            auto recu_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
            double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count(); 
            
            auto hand_start = std::chrono::high_resolution_clock::now();
                auto res_hand =  defi_hand::changetree(temp, goal, init_tree) ;
            auto hand_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
            double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
            
            cout<<endl<<deque_size[deque_pos-1]<<endl;
            std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;
            std::cout << "*** recu time: " << recu_seconds << " s "<<endl;
            std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

            if(theConfig.get_data() == 0){
                print_tree(init_tree);   cout<<endl;
                print_tree(res_copy);   cout<<endl;
                print_tree(res_recu);   cout<<endl;
                print_tree(res_hand);   cout<<endl;
            }
        }
    }
}



//others
void
DefiTree::test_rightest(const std::deque<int> &deque_size)
{
    std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size.back()+1);
    // checkRandomDeque(num_deque);

    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数

    size_t deque_pos = 0;
    tree<uint64_t> init_tree = tree<uint64_t>::Tip();
    for(int i=0; i<deque_size.back(); i++){
         
        init_tree = defi_recu::inserttree(num_deque[i], init_tree);

        if(i == (deque_size[deque_pos]-1)){
            deque_pos++;
            if(theConfig.get_data() == 0){
                print_tree(init_tree);   cout<<endl;
            }

            auto copy_start = std::chrono::high_resolution_clock::now();
                auto res_copy = defi_raw::rightest(init_tree);
            auto copy_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
            double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
            
            auto recu_start = std::chrono::high_resolution_clock::now();
                auto res_recu =  defi_recu::rightest(init_tree) ;
            auto recu_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
            double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count(); 
            
            auto hand_start = std::chrono::high_resolution_clock::now();
                auto res_hand =  defi_hand::rightest(init_tree) ;
            auto hand_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
            double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
            
            cout<<endl<<deque_size[deque_pos-1]<<endl;
            std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;
            std::cout << "*** recu time: " << recu_seconds << " s "<<endl;
            std::cout << "*** hand time: " << hand_seconds << " s "<<endl;
            cout<< res_copy << "  ";
            cout<< res_recu << "  ";
            cout<< res_hand << endl;

            if(theConfig.get_data() == 0){
                print_tree(init_tree);   cout<<endl;
            }
        }
    }
}
void 
DefiTree::test_rightestleft(const std::deque<int> &deque_size)
{
    std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size.back()+1);
    // checkRandomDeque(num_deque);

    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数

    size_t deque_pos = 0;
    tree<uint64_t> init_tree = tree<uint64_t>::Tip();
    for(int i=0; i<deque_size.back(); i++){
         
        init_tree = defi_recu::inserttree(num_deque[i], init_tree);

        if(i == (deque_size[deque_pos]-1)){
            deque_pos++;
            if(theConfig.get_data() == 0){
                print_tree(init_tree);   cout<<endl;
            }

            auto copy_start = std::chrono::high_resolution_clock::now();
                auto res_copy = defi_raw::rightestleft(init_tree);
            auto copy_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
            double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
            
            auto recu_start = std::chrono::high_resolution_clock::now();
                auto res_recu =  defi_recu::rightestleft(init_tree) ;
            auto recu_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
            double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count(); 
            
            auto hand_start = std::chrono::high_resolution_clock::now();
                auto res_hand =  defi_hand::rightestleft(init_tree) ;
            auto hand_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
            double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
            
            cout<<endl<<deque_size[deque_pos-1]<<endl;
            std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;
            std::cout << "*** recu time: " << recu_seconds << " s "<<endl;
            std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

            if(theConfig.get_data() == 0){
                print_tree(init_tree);   cout<<endl;
                print_tree(res_copy);   cout<<endl;
                print_tree(res_recu);   cout<<endl;
                print_tree(res_hand);   cout<<endl;                
            }
        }
    }
}
void
DefiTree::test_tree_func(const std::deque<int> &deque_size)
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
DefiTree::test_tree_move(const std::deque<int> &deque_size)
{
    std::deque<std::uint64_t> num_deque = generateRandomNumbers(deque_size.back()+1);
    // checkRandomDeque(num_deque);

    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数

    size_t deque_pos = 0;
    tree<uint64_t> init_tree = tree<uint64_t>::Tip();
    for(int i=0; i<deque_size.back(); i++){
         
        init_tree = defi_recu::inserttree(num_deque[i], init_tree);

        if(i == (deque_size[deque_pos]-1)){
            deque_pos++;
            if(theConfig.get_data() == 0){
                print_tree(init_tree);   cout<<endl;
            }

            auto hand_start = std::chrono::high_resolution_clock::now();
                tree<uint64_t> func_tree =  defi_raw::copy_tree(init_tree) ;
            auto hand_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
            double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  

            auto copy_start = std::chrono::high_resolution_clock::now();
                tree<uint64_t> copy_tree = init_tree;
            auto copy_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
            double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
            
            auto recu_start = std::chrono::high_resolution_clock::now();
                tree<uint64_t> move_tree =  std::move(init_tree) ;
            auto recu_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
            double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count(); 
                        
            cout<<endl<<deque_size[deque_pos-1]<<endl;
            std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;
            std::cout << "*** move time: " << recu_seconds << " s "<<endl;
            std::cout << "*** func time: " << hand_seconds << " s "<<endl;

            if(theConfig.get_data() == 0){
                print_tree(func_tree);   cout<<endl;
                print_tree(copy_tree);   cout<<endl;
                print_tree(move_tree);   cout<<endl;
            }
        }
    }
}
