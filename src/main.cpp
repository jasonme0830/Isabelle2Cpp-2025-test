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

        switch (theConfig.get_func())
        {
        case 1:
            test_list.test_AddListHead(size);
            break;
        
        default:
            break;
        }

    }

}

void test_rule(){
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

        switch (theConfig.get_func())
        {
        case 1:
            test_list.test_AddListHead(size);
            break;
        
        default:
            break;
        }

    }
}

void test_defi_list(){

    std::deque<int> double_size = {2, 4, 8, 16, 32, 64, 128};
    // double_size.push_back(256);
    // double_size.push_back(512);
    std::deque<int> fourth_size = {2, 8, 32, 128, 512};
    // fourth_size.push_back(2048);
    // fourth_size.push_back(8192);
    // fourth_size.push_back(16384);

    DefiList test_list;
    // test_list.test_array(20);

    for(int size : double_size){
    // for(int size : fourth_size){
        cout << endl << size << "   " << endl;

        // test_list.test_deque_move(size);  //参数中使用std::move有效
        // test_list.test_AddListHead(size);  //0次递归，引用
        // test_list.test_AddListTail(size);  //1次递归，移动
        // test_list.test_AddListI(size);     //1次递归，移动
        // test_list.test_DelListHead(size);  //0次递归，引用
        // test_list.test_DelListTail(size);  //1次递归，移动
        test_list.test_DelListI(size);     //1次递归，移动

        // test_list.test_change(size);       //1次递归，移动
        // test_list.test_search(size);       //1次递归，移动:优化后使用move作为参数具有巨大性能提升
        // test_list.test_app(size);          //1次递归，移动
        // test_list.test_reverse(size);      //1次递归，移动，调用其他移动函数

    }
}

void test_defi_tree(){

    std::deque<int> double_size = {2, 4, 8, 16, 32, 64, 128};
    // double_size.push_back(256);
    // double_size.push_back(512);
    std::deque<int> fourth_size = {2, 8, 32, 128, 512};
    // fourth_size.push_back(2048);
    // fourth_size.push_back(8192);
    // fourth_size.push_back(16384);

    // DefiTree test_tree;

    for(int size : double_size){
        cout << endl << size << endl;

        // test_tree.test_tree_move(num);    //测试使用move是否有效    
    }
}

// void test_rule_list(){
//     std::deque<int> list_size = {2, 8, 32, 128, 512, 2048, 8192};
//     list_size.push_back(16384);

//     RuleList test_list;
//     // test_list.test_array();

//     for(int size : list_size){
//         cout << endl << size << "   " << endl;

//         // test_list.test_deque_move();  //参数中使用std::move有效
//         // test_list.test_AddListHead(size);  //0次递归，引用
//         // test_list.test_AddListTail(size);  //1次递归，移动
//         // test_list.test_AddListI(size);     //1次递归，移动
//         // test_list.test_DelListHead(size);  //0次递归，引用
//         // test_list.test_DelListTail(size);  //1次递归，移动
//         // test_list.test_DelListI(size);     //1次递归，移动

//         // test_list.test_change(size);       //1次递归，移动
//         // test_list.test_search(size);       //1次递归，移动:优化后使用move作为参数具有巨大性能提升
//         // test_list.test_app(size);          //1次递归，移动
//         // test_list.test_reverse(size);      //1次递归，移动，调用其他移动函数

//         // test_list.test_mergeSort(size);    //2次递归，记忆
//     }
// }
// void test_rule_tree(){
//     std::deque<int> tree_size = {2, 8, 32, 128, 512, 2048};
//     // tree_size.push_back(8192);

//     RuleTree test_tree;
//     // test_tree.test_tree_copy();
//     // test_tree.test_tree_func();

//     for(int num : tree_size){
//         cout << endl << num << endl;

//         // test_tree.test_tree_move(num);    //测试使用move是否有效
//         // test_tree.test_tree_insert(num);  //一次递归，移动
//         test_tree.test_tree_delete(num);  //一次递归，移动
//         // test_tree.test_tree_change(num);  //一次递归，移动
//         // test_tree.test_tree_search(num);  //二次递归，记忆
//         // test_tree.test_tree_delroot(num); //0次递归，引用，但调用其他一次递归函数(移动)
//         // test_tree.test_tree_tolist(num);  //2次递归，记忆
//         // test_tree.test_tree_sort(num);    //0次递归，引用，但调用其他函数(包括记忆)
//     }
// }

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