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
    std::deque<int> double_size;
    if(theConfig.get_testModel()){
        double_size = {2, 4, 8, 16, 32};
    }else{
        double_size = {2, 4, 8, 16, 32, 64, 128, 256};
    }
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

    for(int size : data_deque){
        cout << endl << size << "   " << endl;

        // list functions
        if(theConfig.get_func() < 40){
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
            case 18:
                test_list.test_deque_move(size);  //参数中使用std::move有效
                break;
            default:
                test_list.test_all_func(theConfig.get_ruleFuncSize());
                exit(0);
                break;
            }
        }
        
        // tree functions
        if(40 < theConfig.get_func() && theConfig.get_func() < 60){
            switch (theConfig.get_func())
            {
            case 41:
                test_tree.test_tree_search(size);
                break;
            case 42:
                test_tree.test_tree_insert(size);
                break;
            case 43:
                test_tree.test_tree_rightest(size);
                break;
            case 44:
                test_tree.test_tree_rightestleft(size);
                break;
            case 45:
                test_tree.test_tree_delroot(size);
                break;
            case 46:
                test_tree.test_tree_delete(size);
                break;
            case 47:
                test_tree.test_tree_change(size);
                break;
            case 48:
                test_tree.test_tree_search2(size);
                break;
            case 49:
                test_tree.test_tree_search3(size);
                break;
            case 58:
                test_tree.test_all_func(theConfig.get_defiFuncSize());
                exit(0);
                break;
            default:
                test_tree.test_type();
                exit(0);
                break;
            }
        }

    }

}

void test_rule(){
    std::deque<int> double_size;
    if(theConfig.get_testModel()){
        double_size = {2, 4, 8, 16, 32};
    }else{
        double_size = {2, 4, 8, 16, 32, 64, 128, 256};
    }
    // double_size.push_back(512);
    std::deque<int> fourth_size = {2, 8, 32, 128, 512};
    fourth_size.push_back(2048);
    // fourth_size.push_back(8192);
    // fourth_size.push_back(16384);


    std::deque<int> data_deque;

    if(theConfig.get_data())
    {
        data_deque = double_size;
    }else{
        cout<<" big data"<<endl;
        data_deque = fourth_size;
    }

    RuleList test_list;
    RuleTree test_tree;
    for(int size : data_deque){
        cout << endl << size << "   " << endl;

        if(20<theConfig.get_func() && theConfig.get_func() < 40){
            switch (theConfig.get_func())
            {
            case 21:
                test_list.test_AddListHead(size);  //0次递归，引用
                break;
            case 22:
                test_list.test_AddListTail(size);  //1次递归，移动
                break;
            case 23:
                test_list.test_AddListI(size);     //1次递归，移动
                break;
            case 24:
                test_list.test_DelListHead(size);  //0次递归，引用
                break;
            case 25:
                test_list.test_DelListTail(size);  //1次递归，移动
                break;
            case 26:
                test_list.test_DelListI(size);     //1次递归，移动
                break;
            case 27:
                test_list.test_change(size);       //1次递归，移动
                break;
            case 28:
                test_list.test_search(size);       //1次递归，移动:优化后使用move作为参数具有巨大性能提升
                break;
            case 29:
                test_list.test_app(size);          //1次递归，移动
                break;
            case 30:
                test_list.test_reverse(size);      //1次递归，移动，调用其他移动函数
                break;
            case 31:
                test_list.test_mergeSort(size);
                break;
            case 32:
                test_list.test_bs(size);
                break;
            case 33:
                test_list.test_fib();
                exit(0);
                break;    
            case 38:
                test_list.test_all_func(theConfig.get_ruleFuncSize());
                exit(0);
                break;        
            default:
                test_list.test_deque_move(size);
                exit(0);
                break;
            }
        }

        // for tree
        if(60<theConfig.get_func() &&theConfig.get_func()<80){
            switch (theConfig.get_func())
            {
            case 61:
                test_tree.test_tree_search1(size);
                break;
            case 62:
                test_tree.test_tree_insert(size);
                break;
            case 63:
                test_tree.test_tree_rightest(size);
                break;
            case 64:
                test_tree.test_tree_rightestleft(size);
                break;
            case 65:
                test_tree.test_tree_delroot(size);
                break;
            case 66:
                test_tree.test_tree_delete(size);
                break;
            case 67:
                test_tree.test_tree_change(size);
                break;
            case 68:
                test_tree.test_tree_search2(size);
                break;
            case 69:
                test_tree.test_tree_search3(size);
                break;  
            case 70:
                test_tree.test_tree_sort(size);   
                break;
            case 71:
                test_tree.test_tree_tolist(size);
                break; 
            case 77:
                test_tree.test_all_func(theConfig.get_ruleFuncSize());
                exit(0);
                break;
            case 79:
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
    theConfig.set_float(10);
    //设置随机数的上限，0为不设上限
    theConfig.set_dequeMax(0);
    //测试模式，有输出，数据样例小
    theConfig.set_testModel(true);
    //全函数测试
    theConfig.set_defiFuncSize(64);
    theConfig.set_ruleFuncSize(64);

    if(theConfig.get_base())
    {
        test_defi();
    }else{
        test_rule();
    }
    
    return 0;
}