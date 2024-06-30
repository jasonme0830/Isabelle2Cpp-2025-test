#include <iostream>
#include <deque>
#include <string>


#include "move/defi/defi_type.hpp"
#include "move/rule/rule_type.hpp"
// #include "move/test_other.hpp"

#include "utils/config.hpp"

using namespace std;

// void test_for_other()
// {
//     std::deque<int> list_size = {2, 8, 32, 128, 512, 2048, 8192};
//     list_size.push_back(16384);
//     TestOther test_other;
//     // for(int size : list_size){
//     //     cout << endl << size << "   " << endl;
//     //     test_other.test_bs(size);           //1次递归，移动
//     // }
//     for (int num = 1; num < 31; )
//     {
//         cout << endl << num << "   " << endl;
//         test_other.test_fib(num);
//         num += 3; // 2次递归，记忆
//     }
// }


void test_defi(){
    // std::deque<int> double_size = {2, 4, 8};
    std::deque<int> double_size = {2, 4, 8, 16, 32, 64, 128};
    // double_size.push_back(256);
    // double_size.push_back(512);
    std::deque<int> fourth_size = {2, 8, 32, 128, 512};
    // fourth_size.push_back(2048);
    // fourth_size.push_back(8192);
    // fourth_size.push_back(16384);

    std::deque<int> data_deque;

    switch (theConfig.get_data())
    {
    case true:
        data_deque = double_size;
        break;
    default:
        data_deque = fourth_size;
        break;
    }

    DefiList test_list;
    DefiTree test_tree;

    for(int size : double_size){
        cout << endl << size << "   " << endl;

        // list functions
        if(theConfig.get_func() < 50){
            switch (theConfig.get_func())
            {
            case 1:
                test_list.test_AddListHead(size);  //0次递归，引用
                break;
            case 2:
                test_list.test_AddListTail(size);  //1次递归，移动
                break;
            case 3:
                test_list.test_AddListI(size);     //1次递归，移动
                break;
            case 4:
                test_list.test_DelListHead(size);  //0次递归，引用
                break;
            case 5:
                test_list.test_DelListTail(size);  //1次递归，移动
                break;
            case 6:
                test_list.test_DelListI(size);     //1次递归，移动
                break;
            case 7:
                test_list.test_change(size);       //1次递归，移动
                break;
            case 8:
                test_list.test_search(size);       //1次递归，移动:优化后使用move作为参数具有巨大性能提升
                break;
            case 9:
                test_list.test_app(size);          //1次递归，移动
                break;
            case 10:
                test_list.test_reverse(size);      //1次递归，移动，调用其他移动函数
                break;
            case 11:
                test_list.test_array(20);
                exit(0);
                break;
            case 12:
                test_list.test_deque_move(size);  //参数中使用std::move有效
                break;
            default:
                test_list.test_array(20);
                exit(0);
                break;
            }
        }
        // tree functions
        else{
            switch (theConfig.get_func())
            {
            case 51:
                test_tree.test_tree_search(size);
                break;
            case 52:
                test_tree.test_tree_insert(size);
                break;
            case 53:
                test_tree.test_tree_rightest(size);
                break;
            case 54:
                test_tree.test_tree_rightestleft(size);
                break;
            case 55:
                test_tree.test_tree_delroot(size);
                break;
            case 56:
                test_tree.test_tree_delete(size);
                break;
            case 57:
                test_tree.test_tree_change(size);
                break;
            case 58:
                test_tree.test_tree_search2(size);
                break;
            case 59:
                test_tree.test_tree_search3(size);
                break;
            case 60:
                test_tree.test_tree_func();
                exit(0);
                break;
            case 61:
                test_tree.test_type();
                exit(0);
                break;
            default:
                break;
            }
        }

    }

}

void test_rule(){
    std::deque<int> double_size = {2, 4, 8, 16, 32};
    // std::deque<int> double_size = {2, 4, 8, 16, 32, 64, 128};
    // double_size.push_back(256);
    // double_size.push_back(512);
    std::deque<int> fourth_size = {2, 8, 32, 128, 512};
    // fourth_size.push_back(2048);
    // fourth_size.push_back(8192);
    // fourth_size.push_back(16384);

    std::deque<int> data_deque;

    switch (theConfig.get_data())
    {
    case true:
        data_deque = double_size;
        break;
    default:
        data_deque = fourth_size;
        break;
    }

    RuleList test_list;
    RuleTree test_tree;
    for(int size : double_size){
        cout << endl << size << "   " << endl;

        if(theConfig.get_func() < 50){
            switch (theConfig.get_func())
            {
            case 1:
                test_list.test_AddListHead(size);  //0次递归，引用
                break;
            case 2:
                test_list.test_AddListTail(size);  //1次递归，移动
                break;
            case 3:
                test_list.test_AddListI(size);     //1次递归，移动
                break;
            case 4:
                test_list.test_DelListHead(size);  //0次递归，引用
                break;
            case 5:
                test_list.test_DelListTail(size);  //1次递归，移动
                break;
            case 6:
                test_list.test_DelListI(size);     //1次递归，移动
                break;
            case 7:
                test_list.test_change(size);       //1次递归，移动
                break;
            case 8:
                test_list.test_search(size);       //1次递归，移动:优化后使用move作为参数具有巨大性能提升
                break;
            case 9:
                test_list.test_app(size);          //1次递归，移动
                break;
            case 10:
                test_list.test_reverse(size);      //1次递归，移动，调用其他移动函数
                break;
            case 11:
                test_list.test_array(20);
                exit(0);
                break;
            case 12:
                test_list.test_deque_move(size);  //参数中使用std::move有效
                break;
            case 22:
                test_list.test_mergeSort(size);
                break;
            case 24:
                test_list.test_bs(size);
                break;
            case 25:
                test_list.test_fib();
                exit(0);
                break;            
            default:
                test_list.test_array(20);
                exit(0);
                break;
            }
        }
        // for tree
        else{
            switch (theConfig.get_func())
            {
            case 51:
                test_tree.test_tree_search1(size);
                break;
            case 52:
                test_tree.test_tree_insert(size);
                break;
            case 53:
                test_tree.test_tree_rightest(size);
                break;
            case 54:
                test_tree.test_tree_rightestleft(size);
                break;
            case 55:
                test_tree.test_tree_delroot(size);
                break;
            case 56:
                test_tree.test_tree_delete(size);
                break;
            case 57:
                test_tree.test_tree_change(size);
                break;
            case 58:
                test_tree.test_tree_search2(size);
                break;
            case 59:
                test_tree.test_tree_search3(size);
                break;
            case 60:
                test_tree.test_tree_func();
                exit(0);
                break;   
            case 62:
                test_tree.test_tree_sort(size);   
            case 63:
                test_tree.test_tree_tolist(size);
                break; 
            case 64:
                test_tree.test_tree_move(size);
                break;  
            default:
                test_tree.test_copy();
                exit(0);
                break;
            }
        }



    }
}



int main(int argc, char* argv[]){

    theConfig.parse_config(argc, argv);

    switch (theConfig.get_base())
    {
    case true:
        test_defi();
        break;
    
    default:
        test_rule();
        break;
    }
    
    return 0;
}