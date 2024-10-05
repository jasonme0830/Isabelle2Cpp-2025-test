#include <iostream>
#include <deque>
#include <string>

#include "move/Asnat/snat_type.hpp"
#include "move/Bdefi/defi_type.hpp"
#include "move/Crule/rule_type.hpp"
// #include "move/test_other.hpp"

#include "utils/config.hpp"

using namespace std;

std::deque<int> print_data;
std::deque<int> small_data;
std::deque<int> big_data;
std::deque<int> get_data_deque();

void test_snat();
void test_defi();
void test_rule();
void test_snat_list();
void test_snat_tree();
void test_defi_list();
void test_defi_tree();
void test_rule_list();
void test_rule_tree();

int main(int argc, char* argv[]){
    print_data = {2, 4, 8, 16, 32};
    small_data = {128, 256, 512};
    big_data = {2,4,8,16,32,64,128,256,512,1024,2048,4096};

    theConfig.parse_config(argc, argv);
    //小数点位数
    theConfig.set_float(10);
    //设置随机数的上限，0为不设上限
    theConfig.set_dequeMax(2048);

    //全函数运行测试正确性
    theConfig.set_allFuncSize(32);


    switch (theConfig.get_base())
    {
    case 1:
        test_snat();
        break;
    case 2:
        test_defi();
        break;
    default:
        test_rule();
        break;
    }
    
    return 0;
}

std::deque<int> get_data_deque()
{

    std::deque<int> data_deque;
    switch (theConfig.get_data())
    {
    case 1:
        data_deque = small_data;
        break;
    case 2:
        data_deque = big_data;
        break;
    default:
        data_deque = print_data;
        break;
    }
    return data_deque;
}

void test_snat(){
    switch (theConfig.get_type())
    {
    case 0:
        test_snat_list();
        break;
    default:
        test_snat_tree();
        break;
    }
}
void test_snat_list(){
    std::deque<int> data_deque = get_data_deque();

    SnatList test_list;

    for(int size : data_deque){
        cout << endl << size << "   " << endl;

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
            test_list.test_SearchList(size);       //1次递归，移动
            break;
        case 8:
            test_list.test_Modify1(size);       //1次递归，移动:优化后使用move作为参数具有巨大性能提升
            break;
        case 9:
            test_list.test_Modify2(size);          //1次递归，移动
            break;
        case 10:
            cout<<"snat list no func"<<endl;
            exit(0);      //1次递归，移动，调用其他移动函数
            break;
        case 11:
            test_list.test_App(size);      //1次递归，移动，调用其他移动函数
            break;
        case 12:
            test_list.test_Reverse(size);      //1次递归，移动，调用其他移动函数
            break;
        case 13:
            cout<<"snat list no func"<<endl;
            exit(0);      //1次递归，移动，调用其他移动函数
            break;
        case 14:
            cout<<"snat list no func"<<endl;
            exit(0);      //1次递归，移动，调用其他移动函数
            break;
        case 15:
            cout<<"snat list no func"<<endl;
            exit(0);      //1次递归，移动，调用其他移动函数
            break;
        case 30:
            test_list.test_list_compare();
            exit(0);
            break;
        case 18:
            test_list.test_deque_move(size);  //参数中使用std::move有效
            break;
        default:
            test_list.test_list_func(theConfig.get_allFuncSize());
            exit(0);
            break;
        }    
    }
}
void test_snat_tree(){
    std::deque<int> data_deque = get_data_deque();

    SnatTree test_tree;

    for(int size : data_deque){
        cout << endl << size << "   " << endl;

        switch (theConfig.get_func())
        {
        case 41:
            test_tree.test_searchTree1(size);
            break;
        case 42:
            test_tree.test_searchTree2(size);
            break;
        case 43:
            test_tree.test_searchTree3(size);
            break;
        case 44:
            test_tree.test_insertTree(size);
            break;
        case 45:
            cout<<"snat tree no func"<<endl;
            exit(0);
            break;
        case 46:
            test_tree.test_rightest(size);
            break;
        case 47:
            test_tree.test_rightestleft(size);
            break;
        case 48:
            test_tree.test_delroot(size);
            break;
        case 49:
            test_tree.test_delete(size);
            break;  
        case 50:
            test_tree.test_changeTree(size);   
            break;
        case 51:
            cout<<"snat tree no func"<<endl;
            exit(0);
            break; 
        case 59:
            test_tree.test_tree_compare();
            exit(0);
            break;
        case 60:
            test_tree.test_tree_move(size);
            break;  
        default:
            test_tree.test_tree_func(theConfig.get_allFuncSize());
            exit(0);
            break;
        }    
    }
}


void test_defi(){
    switch (theConfig.get_type())
    {
    case 0:
        test_defi_list();
        break;
    default:
        test_defi_tree();
        break;
    }

}
void test_defi_list(){
    std::deque<int> data_deque = get_data_deque();

    DefiList test_list;

    for(int size : data_deque){
        cout << endl << size << "   " << endl;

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
            test_list.test_SearchList(size);       //1次递归，移动
            break;
        case 8:
            test_list.test_Modify1(size);       //1次递归，移动:优化后使用move作为参数具有巨大性能提升
            break;
        case 9:
            test_list.test_Modify2(size);          //1次递归，移动
            break;
        case 10:
            cout<<"defi list no Ffilter"<<endl;
            exit(0);      //1次递归，移动，调用其他移动函数
            break;
        case 11:
            test_list.test_App(size);      //1次递归，移动，调用其他移动函数
            break;
        case 12:
            test_list.test_Reverse(size);      //1次递归，移动，调用其他移动函数
            break;
        case 13:
            cout<<"defi list no Reverse2"<<endl;
            exit(0);      //1次递归，移动，调用其他移动函数
            break;
        case 14:
            cout<<"defi list no insert"<<endl;
            exit(0);      //1次递归，移动，调用其他移动函数
            break;
        case 15:
            cout<<"defi list no insertSortPart"<<endl;
            exit(0);      //1次递归，移动，调用其他移动函数
            break;
        case 16:
            cout<<"defi list no insertSort"<<endl;
            exit(0);      //1次递归，移动，调用其他移动函数
            break;
        case 17:
            cout<<"defi list no Ssize"<<endl;
            exit(0);      
            break;            
        case 18:
            cout<<"defi list no Slength"<<endl;
            exit(0);  
            break;
        case 19:
            cout<<"defi list no Stake"<<endl;
            exit(0); 
            break;
        case 20:
            cout<<"defi list no Sdrop"<<endl;
            exit(0); 
            break;
        case 21:
            cout<<"no test func merge"<<endl;  
            exit(0);
            break;
        case 22:
            cout<<"defi list no mergeSort"<<endl;
            exit(0);  
            break;
        case 23:
            cout<<"defi list no bs"<<endl;
            exit(0);  
            break;
        case 24:
            cout<<"defi list no fib"<<endl;
            exit(0);  
            break;
        case 30:
            cout<<"defi list no compare"<<endl;
            exit(0);  
            break;
        case 28:
            test_list.test_deque_move(size);  
            break;
        case 29:
            test_list.test_list_func(theConfig.get_allFuncSize());
            exit(0);
        default:
            test_list.test_list_func(theConfig.get_allFuncSize());
            exit(0);
            break;
        }
    }
}
void test_defi_tree(){
    std::deque<int> data_deque = get_data_deque();

    DefiTree test_tree;

    for(int size : data_deque){
        cout << endl << size << "   " << endl;

        switch (theConfig.get_func())
        {
        case 41:
            test_tree.test_searchTree1(size);
            break;
        case 42:
            test_tree.test_searchTree2(size);
            break;
        case 43:
            test_tree.test_searchTree3(size);
            break;
        case 44:
            test_tree.test_insertTree(size);
            break;
        case 45:
            cout<<" defi tree no func"<<endl;
            exit(0);
            break;
        case 46:
            test_tree.test_rightest(size);
            break;
        case 47:
            test_tree.test_rightestleft(size);
            break;
        case 48:
            test_tree.test_delroot(size);
            break;
        case 49:
            test_tree.test_delete(size);
            break;  
        case 50:
            test_tree.test_changeTree(size);   
            break;
        case 51:
            cout<<" defi tree no func"<<endl;
            exit(0);
            break; 
        case 59:
            cout<<" defi tree no func"<<endl;
            exit(0);
            break;
        case 60:
            test_tree.test_tree_move(size);
            break;  
        default:
            test_tree.test_tree_func(theConfig.get_allFuncSize());
            exit(0);
            break;
        }    
    }
}


void test_rule(){
    switch (theConfig.get_type())
    {
    case 0:
        test_rule_list();
        break;
    default:
        test_rule_tree();
        break;
    }

}
void test_rule_list(){
    std::deque<int> data_deque = get_data_deque();

    RuleList test_list;

    for(int size : data_deque){
        cout << endl << size << "   " << endl;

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
            test_list.test_SearchList(size);       //1次递归，移动
            break;
        case 8:
            test_list.test_Modify1(size);       //1次递归，移动:优化后使用move作为参数具有巨大性能提升
            break;
        case 9:
            test_list.test_Modify2(size);          //1次递归，移动
            break;
        case 10:
            cout<<"no test func ffilter"<<endl;
            exit(0);     //1次递归，移动，调用其他移动函数
            break;
        case 11:
            test_list.test_App(size);      //1次递归，移动，调用其他移动函数
            break;
        case 12:
            test_list.test_Reverse(size);      //1次递归，移动，调用其他移动函数
            break;
        case 13:
            test_list.test_Reverse2(size);      //1次递归，移动，调用其他移动函数
            break;
        case 14:
            test_list.test_Insert(size);      //1次递归，移动，调用其他移动函数
            break;
        case 15:
            test_list.test_InsertSortPart(size);      //1次递归，移动，调用其他移动函数
            break;
        case 16:
            test_list.test_InsertSort(size); 
            break;
        case 17:
            test_list.test_Ssize(size);  
            break;
        case 18:
            test_list.test_Slength(size);  
            break;
        case 19:
            test_list.test_Stake(size);  
            break;
        case 20:
            test_list.test_Sdrop(size); 
            break;
        case 21:
            cout<<"no test func merge"<<endl;  
            exit(0);
            break;
        case 22:
            test_list.test_MergeSort(size);  
            break;
        case 23:
            test_list.test_Bs(size);  
            break;
        case 24:
            test_list.test_Fib(theConfig.get_allFuncSize());
            exit(0);
            break;
        case 30:
            cout<<"rule list no compare"<<endl;
            exit(0);  
            break;
        case 28:
            test_list.test_deque_move(size);  
            break;
        case 29:
            test_list.test_list_func(theConfig.get_allFuncSize());
            exit(0);
        default:
            test_list.test_list_func(theConfig.get_allFuncSize());
            exit(0);
            break;
        }
    }
}
void test_rule_tree(){
    std::deque<int> data_deque = get_data_deque();

    RuleTree test_tree;

    for(int size : data_deque){
        cout << endl << size << "   " << endl;

        switch (theConfig.get_func())
        {
        case 41:
            test_tree.test_searchTree1(size);
            break;
        case 42:
            test_tree.test_searchTree2(size);
            break;
        case 43:
            test_tree.test_searchTree3(size);
            break;
        case 44:
            test_tree.test_insertTree(size);
            break;
        case 45:
            test_tree.test_transtolist(size);
            break;
        case 46:
            test_tree.test_rightest(size);
            break;
        case 47:
            test_tree.test_rightestleft(size);
            break;
        case 48:
            test_tree.test_delroot(size);
            break;
        case 49:
            test_tree.test_delete(size);
            break;  
        case 50:
            test_tree.test_changeTree(size);   
            break;
        case 51:
            test_tree.test_sortTree(size);
            break; 
        case 59:
            cout<<" rule tree no func"<<endl;
            exit(0);
            break;
        case 60:
            test_tree.test_tree_move(size);
            break;  
        default:
            test_tree.test_tree_func(theConfig.get_allFuncSize());
            exit(0);
            break;
        }
    }
}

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


