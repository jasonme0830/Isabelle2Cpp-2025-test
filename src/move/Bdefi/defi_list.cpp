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


//non-recursive
void
DefiList::test_AddListHead(const std::deque<int> &deque_size)
{
    std::deque<std::uint64_t> num_deque =  generateRandomNumbers(deque_size.back()+1);
    // checkRandomDeque(num_deque);

    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数

    size_t deque_pos = 0;
    slist<uint64_t> init_list = slist<uint64_t>::sNil();
    for(int i=0; i<deque_size.back(); i++){

        init_list = defi_recu::AddListTail(num_deque[i], move(init_list));

        if(i == (deque_size[deque_pos]-1)){
            deque_pos++;

            uint64_t temp = (num_deque[i+1]);
            uint64_t goal = temp / 2;

            auto copy_start = std::chrono::high_resolution_clock::now();
                auto res_copy = defi_raw::AddListHead(temp, init_list);
            auto copy_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
            double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
            
            auto recu_start = std::chrono::high_resolution_clock::now();
                auto res_recu =  defi_recu::AddListHead(temp, init_list) ;
            auto recu_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
            double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count(); 
            
            auto hand_start = std::chrono::high_resolution_clock::now();
                auto res_hand =  defi_hand::AddListHead(temp, init_list) ;
            auto hand_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
            double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
            
            cout<<endl<<deque_size[deque_pos-1]<<endl;
            std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;
            std::cout << "*** recu time: " << recu_seconds << " s "<<endl;
            std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

            if(theConfig.get_data() == 0){
                print_list(init_list);   cout<<endl;
                print_list(res_copy);   cout<<endl;
                print_list(res_recu);   cout<<endl;
                print_list(res_hand);   cout<<endl;
            }
        }
    }
}
void
DefiList::test_DelListHead(const std::deque<int> &deque_size)
{
    std::deque<std::uint64_t> num_deque =  generateRandomNumbers(deque_size.back()+1);
    // checkRandomDeque(num_deque);

    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数

    size_t deque_pos = 0;
    slist<uint64_t> init_list = slist<uint64_t>::sNil();
    for(int i=0; i<deque_size.back(); i++){
        uint64_t temp = (num_deque[i]);
        init_list = defi_recu::AddListTail(num_deque[i], move(init_list));

        if(i == (deque_size[deque_pos]-1)){
            deque_pos++;
            
            auto copy_start = std::chrono::high_resolution_clock::now();
                auto res_copy = defi_raw::DelListHead(init_list);
            auto copy_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
            double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  

            auto hand_start = std::chrono::high_resolution_clock::now();
                auto res_hand =  defi_hand::DelListHead(init_list) ;
            auto hand_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
            double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  

            auto recu_start = std::chrono::high_resolution_clock::now();
                auto res_recu =  defi_recu::DelListHead(init_list) ;
            auto recu_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
            double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count(); 
                        
            cout<<endl<<deque_size[deque_pos-1]<<endl;
            std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;
            std::cout << "*** recu time: " << recu_seconds << " s "<<endl;
            std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

            if(theConfig.get_data() == 0){
                print_list(init_list);   cout<<endl;
                print_list(res_copy);   cout<<endl;
                print_list(res_recu);   cout<<endl;
                print_list(res_hand);   cout<<endl;
            }
        }
    }

}


//rcursive
void
DefiList::test_AddListTail(const std::deque<int> &deque_size)
{
    std::deque<std::uint64_t> num_deque =  generateRandomNumbers(deque_size.back()+1);
    // checkRandomDeque(num_deque);

    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数

    size_t deque_pos = 0;
    slist<uint64_t> init_list = slist<uint64_t>::sNil();
    for(int i=0; i<deque_size.back(); i++){
        
        init_list = defi_recu::AddListTail(num_deque[i], move(init_list));

        if(i == (deque_size[deque_pos]-1)){
            deque_pos++;
            uint64_t temp = (num_deque[i+1]);
            
            auto copy_start = std::chrono::high_resolution_clock::now();
                auto res_copy = defi_raw::AddListTail(temp, init_list);
            auto copy_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
            double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
            
            auto recu_start = std::chrono::high_resolution_clock::now();
                auto res_recu =  defi_recu::AddListTail(temp, init_list) ;
            auto recu_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
            double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count(); 
            
            auto hand_start = std::chrono::high_resolution_clock::now();
                auto res_hand =  defi_hand::AddListTail(temp, init_list) ;
            auto hand_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
            double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
            
            cout<<endl<<deque_size[deque_pos-1]<<endl;
            std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;
            std::cout << "*** recu time: " << recu_seconds << " s "<<endl;
            std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

            if(theConfig.get_data() == 0){
                print_list(init_list);   cout<<endl;
                print_list(res_copy);   cout<<endl;
                print_list(res_recu);   cout<<endl;
                print_list(res_hand);   cout<<endl;
            }
        }
    }
}
void
DefiList::test_AddListI(const std::deque<int> &deque_size)
{
    std::deque<std::uint64_t> num_deque =  generateRandomNumbers(deque_size.back()+1);
    // checkRandomDeque(num_deque);

    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数

    size_t deque_pos = 0;
    slist<uint64_t> init_list = slist<uint64_t>::sNil();
    for(int i=0; i<deque_size.back(); i++){
        
        init_list = defi_recu::AddListTail(num_deque[i], move(init_list));

        if(i == (deque_size[deque_pos]-1)){
            deque_pos++;
            uint64_t temp = (num_deque[i+1]);
            uint64_t pos = i / 2;

            auto copy_start = std::chrono::high_resolution_clock::now();
                auto res_copy = defi_raw::AddListI(pos, temp, init_list);
            auto copy_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
            double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
            
            auto recu_start = std::chrono::high_resolution_clock::now();
                auto res_recu =  defi_recu::AddListI(pos, temp, init_list) ;
            auto recu_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
            double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count(); 
            
            auto hand_start = std::chrono::high_resolution_clock::now();
                auto res_hand =  defi_hand::AddListI(pos, temp, init_list) ;
            auto hand_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
            double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
            
            cout<<endl<<deque_size[deque_pos-1]<<endl;
            std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;
            std::cout << "*** recu time: " << recu_seconds << " s "<<endl;
            std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

            if(theConfig.get_data() == 0){
                print_list(init_list);   cout<<endl;
                print_list(res_copy);   cout<<endl;
                print_list(res_recu);   cout<<endl;
                print_list(res_hand);   cout<<endl;
            }
        }
    }
}
void
DefiList::test_DelListTail(const std::deque<int> &deque_size)
{
    std::deque<std::uint64_t> num_deque =  generateRandomNumbers(deque_size.back()+1);
    // checkRandomDeque(num_deque);

    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数

    size_t deque_pos = 0;
    slist<uint64_t> init_list = slist<uint64_t>::sNil();
    for(int i=0; i<deque_size.back(); i++){
        
        init_list = defi_recu::AddListTail(num_deque[i], move(init_list));

        if(i == (deque_size[deque_pos]-1)){
            deque_pos++;
            
            auto copy_start = std::chrono::high_resolution_clock::now();
                auto res_copy = defi_raw::DelListTail(init_list);
            auto copy_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
            double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
            
            auto recu_start = std::chrono::high_resolution_clock::now();
                auto res_recu =  defi_recu::DelListTail(init_list) ;
            auto recu_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
            double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count(); 
            
            auto hand_start = std::chrono::high_resolution_clock::now();
                auto res_hand =  defi_hand::DelListTail(init_list) ;
            auto hand_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
            double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
            
            cout<<endl<<deque_size[deque_pos-1]<<endl;
            std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;
            std::cout << "*** recu time: " << recu_seconds << " s "<<endl;
            std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

            if(theConfig.get_data() == 0){
                print_list(init_list);   cout<<endl;
                print_list(res_copy);   cout<<endl;
                print_list(res_recu);   cout<<endl;
                print_list(res_hand);   cout<<endl;
            }
        }
    }

}
void
DefiList::test_DelListI(const std::deque<int> &deque_size)
{
    std::deque<std::uint64_t> num_deque =  generateRandomNumbers(deque_size.back()+1);
    // checkRandomDeque(num_deque);

    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数

    size_t deque_pos = 0;
    slist<uint64_t> init_list = slist<uint64_t>::sNil();
    for(int i=0; i<deque_size.back(); i++){
        
        init_list = defi_recu::AddListTail(num_deque[i], move(init_list));

        if(i == (deque_size[deque_pos]-1)){
            deque_pos++;
            uint64_t temp = (num_deque[i+1]);
            uint64_t pos = i / 2;

            auto copy_start = std::chrono::high_resolution_clock::now();
                auto res_copy = defi_raw::DelListI(pos, init_list);
            auto copy_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
            double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
            
            auto recu_start = std::chrono::high_resolution_clock::now();
                auto res_recu =  defi_recu::DelListI(pos, init_list) ;
            auto recu_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
            double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count(); 
            
            auto hand_start = std::chrono::high_resolution_clock::now();
                auto res_hand =  defi_hand::DelListI(pos, init_list) ;
            auto hand_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
            double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
            
            cout<<endl<<deque_size[deque_pos-1]<<endl;
            std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;
            std::cout << "*** recu time: " << recu_seconds << " s "<<endl;
            std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

            if(theConfig.get_data() == 0){
                print_list(init_list);   cout<<endl;
                print_list(res_copy);   cout<<endl;
                print_list(res_recu);   cout<<endl;
                print_list(res_hand);   cout<<endl;
            }
        }
    }
}
void
DefiList::test_ModifyValue(const std::deque<int> &deque_size)
{
    std::deque<std::uint64_t> num_deque =  generateRandomNumbers(deque_size.back()+1);
    // checkRandomDeque(num_deque);

    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数

    size_t deque_pos = 0;
    slist<uint64_t> init_list = slist<uint64_t>::sNil();
    for(int i=0; i<deque_size.back(); i++){
        
        init_list = defi_recu::AddListTail(num_deque[i], move(init_list));

        if(i == (deque_size[deque_pos]-1)){
            deque_pos++;
            uint64_t temp = (num_deque[i+1]);
            uint64_t value = num_deque[i-1];

            auto copy_start = std::chrono::high_resolution_clock::now();
                auto res_copy = defi_raw::ModifyValue(value, temp, init_list);
            auto copy_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
            double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
            
            auto recu_start = std::chrono::high_resolution_clock::now();
                auto res_recu =  defi_recu::ModifyValue(value, temp, init_list) ;
            auto recu_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
            double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count(); 
            
            auto hand_start = std::chrono::high_resolution_clock::now();
                auto res_hand =  defi_hand::ModifyValue(value, temp, init_list) ;
            auto hand_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
            double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
            
            cout<<endl<<deque_size[deque_pos-1]<<endl;
            std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;
            std::cout << "*** recu time: " << recu_seconds << " s "<<endl;
            std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

            if(theConfig.get_data() == 0){
                print_list(init_list);   cout<<endl;
                print_list(res_copy);   cout<<endl;
                print_list(res_recu);   cout<<endl;
                print_list(res_hand);   cout<<endl;
            }
        }
    }
}
void
DefiList::test_ModifyIndex(const std::deque<int> &deque_size)
{
    std::deque<std::uint64_t> num_deque =  generateRandomNumbers(deque_size.back()+1);
    // checkRandomDeque(num_deque);

    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数

    size_t deque_pos = 0;
    slist<uint64_t> init_list = slist<uint64_t>::sNil();
    for(int i=0; i<deque_size.back(); i++){
        
        init_list = defi_recu::AddListTail(num_deque[i], move(init_list));

        if(i == (deque_size[deque_pos]-1)){
            deque_pos++;
            uint64_t temp = (num_deque[i+1]);
            uint64_t pos = i / 2;

            auto copy_start = std::chrono::high_resolution_clock::now();
                auto res_copy = defi_raw::ModifyIndex(pos, temp, init_list);
            auto copy_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
            double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
            
            auto recu_start = std::chrono::high_resolution_clock::now();
                auto res_recu =  defi_recu::ModifyIndex(pos, temp, init_list) ;
            auto recu_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
            double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count(); 
            
            auto hand_start = std::chrono::high_resolution_clock::now();
                auto res_hand =  defi_hand::ModifyIndex(pos, temp, init_list) ;
            auto hand_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
            double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
            
            cout<<endl<<deque_size[deque_pos-1]<<endl;
            std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;
            std::cout << "*** recu time: " << recu_seconds << " s "<<endl;
            std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

            if(theConfig.get_data() == 0){
                print_list(init_list);   cout<<endl;
                print_list(res_copy);   cout<<endl;
                print_list(res_recu);   cout<<endl;
                print_list(res_hand);   cout<<endl;
            }
        }
    }
}
void
DefiList::test_SearchList(const std::deque<int> &deque_size)
{
    std::deque<std::uint64_t> num_deque =  generateRandomNumbers(deque_size.back()+1);
    // checkRandomDeque(num_deque);

    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数

    size_t deque_pos = 0;
    slist<uint64_t> init_list = slist<uint64_t>::sNil();
    for(int i=0; i<deque_size.back(); i++){
        
        init_list = defi_recu::AddListTail(num_deque[i], move(init_list));

        if(i == (deque_size[deque_pos]-1)){
            deque_pos++;
            uint64_t temp = (num_deque[i+1]);
            uint64_t value = num_deque[i-1];

            auto copy_start = std::chrono::high_resolution_clock::now();
                auto res_copy = defi_raw::SearchList(value, init_list);
            auto copy_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
            double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
            
            auto recu_start = std::chrono::high_resolution_clock::now();
                auto res_recu =  defi_recu::SearchList(value, init_list) ;
            auto recu_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
            double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count(); 
            
            auto hand_start = std::chrono::high_resolution_clock::now();
                auto res_hand =  defi_hand::SearchList(value, init_list) ;
            auto hand_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
            double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
            
            cout<<endl<<deque_size[deque_pos-1]<<endl;
            std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;
            std::cout << "*** recu time: " << recu_seconds << " s "<<endl;
            std::cout << "*** hand time: " << hand_seconds << " s "<<endl;
            cout << res_copy << " " << res_recu << " " << res_hand << endl;

            if(theConfig.get_data() == 0){
                print_list(init_list);   cout<<endl;
            }
        }
    }

}
void
DefiList::test_App(const std::deque<int> &deque_size)
{
    std::deque<std::uint64_t> num_deque =  generateRandomNumbers(deque_size.back()*2);
    // checkRandomDeque(num_deque);

    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数

    size_t deque_pos = 0;
    slist<uint64_t> one_list = slist<uint64_t>::sNil();
    slist<uint64_t> two_list = slist<uint64_t>::sNil();
    for(int i=0; i<deque_size.back(); i++){
        
        one_list = defi_recu::AddListTail(num_deque[i], move(one_list));
        two_list = defi_recu::AddListTail(num_deque[-i], move(two_list));

        if(i == (deque_size[deque_pos]-1)){
            deque_pos++;
            
            auto copy_start = std::chrono::high_resolution_clock::now();
                auto res_copy = defi_raw::app(one_list, two_list);
            auto copy_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
            double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
            
            auto recu_start = std::chrono::high_resolution_clock::now();
                auto res_recu =  defi_recu::app(one_list, two_list) ;
            auto recu_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
            double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count(); 
            
            auto hand_start = std::chrono::high_resolution_clock::now();
                auto res_hand =  defi_hand::app(one_list, two_list) ;
            auto hand_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
            double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
            
            cout<<endl<<deque_size[deque_pos-1]<<endl;
            std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;
            std::cout << "*** recu time: " << recu_seconds << " s "<<endl;
            std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

            if(theConfig.get_data() == 0){
                print_list(one_list);   cout<<endl;
                print_list(two_list);   cout<<endl;
                print_list(res_copy);   cout<<endl;
                print_list(res_recu);   cout<<endl;
                print_list(res_hand);   cout<<endl;
            }
        }
    }
}
void
DefiList::test_Reverse(const std::deque<int> &deque_size)
{
    std::deque<std::uint64_t> num_deque =  generateRandomNumbers(deque_size.back()+1);
    // checkRandomDeque(num_deque);

    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数

    size_t deque_pos = 0;
    slist<uint64_t> init_list = slist<uint64_t>::sNil();
    for(int i=0; i<deque_size.back(); i++){
        
        init_list = defi_recu::AddListTail(num_deque[i], move(init_list));

        if(i == (deque_size[deque_pos]-1)){
            deque_pos++;
            
            auto copy_start = std::chrono::high_resolution_clock::now();
                auto res_copy = defi_raw::Reverse(init_list);
            auto copy_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
            double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
            
            auto recu_start = std::chrono::high_resolution_clock::now();
                auto res_recu =  defi_recu::Reverse(init_list) ;
            auto recu_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
            double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count(); 
            
            auto hand_start = std::chrono::high_resolution_clock::now();
                auto res_hand =  defi_hand::Reverse(init_list) ;
            auto hand_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
            double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
            
            cout<<endl<<deque_size[deque_pos-1]<<endl;
            std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;
            std::cout << "*** recu time: " << recu_seconds << " s "<<endl;
            std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

            if(theConfig.get_data() == 0){
                print_list(init_list);   cout<<endl;
                print_list(res_copy);   cout<<endl;
                print_list(res_recu);   cout<<endl;
                print_list(res_hand);   cout<<endl;
            }
        }
    }

}


//others
void
DefiList::test_list_func(const std::deque<int> &deque_size){

  // cout<<"AddListHead "<<endl;
  // test_AddListHead(deque_size); cout<<endl;

  cout<<"AddListTail "<<endl;
  test_AddListTail(deque_size); cout<<endl;

  cout<<"AddListI "<<endl;
  test_AddListI(deque_size); cout<<endl;

  // cout<<"DelListHead "<<endl;
  // test_DelListHead(deque_size); cout<<endl;

  cout<<"DelListTail "<<endl;
  test_DelListTail(deque_size); cout<<endl;

  cout<<"DelListI "<<endl;
  test_DelListI(deque_size); cout<<endl;

  cout<<"SearchList "<<endl;
  test_SearchList(deque_size); cout<<endl;

  cout<<"ModifyValue "<<endl;
  test_ModifyValue(deque_size); cout<<endl;

  cout<<"ModifyIndex "<<endl;
  test_ModifyIndex(deque_size); cout<<endl;

  cout<<"AppList "<<endl;
  test_App(deque_size); cout<<endl;

  cout<<"ReverseList "<<endl;
  test_Reverse(deque_size); cout<<endl;

}
void
DefiList::test_deque_move(const std::deque<int> &deque_size)
{
    std::deque<std::uint64_t> num_deque =  generateRandomNumbers(deque_size.back()+1);
    // checkRandomDeque(num_deque);

    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数

    size_t deque_pos = 0;
    slist<uint64_t> init_list = slist<uint64_t>::sNil();
    for(int i=0; i<deque_size.back(); i++){
        
        init_list = defi_recu::AddListTail(num_deque[i], move(init_list));

        if(i == (deque_size[deque_pos]-1)){
            deque_pos++;
            
            auto copy_start = std::chrono::high_resolution_clock::now();
                auto res_copy = init_list;
            auto copy_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
            double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
            
            auto recu_start = std::chrono::high_resolution_clock::now();
                auto res_recu =  init_list ;
            auto recu_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
            double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count(); 
            
            auto hand_start = std::chrono::high_resolution_clock::now();
                auto res_hand =  init_list ;
            auto hand_end = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
            double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
            
            cout<<endl<<deque_size[deque_pos-1]<<endl;
            std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;
            std::cout << "*** recu time: " << recu_seconds << " s "<<endl;
            std::cout << "*** hand time: " << hand_seconds << " s "<<endl;

            if(theConfig.get_data() == 0){
                print_list(init_list);   cout<<endl;
                print_list(res_copy);   cout<<endl;
                print_list(res_recu);   cout<<endl;
                print_list(res_hand);   cout<<endl;
            }
        }
    }
}


