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
std::deque<int> one_data;
std::deque<int> two_data;
std::deque<int> three_data;
std::deque<int> four_data;
std::deque<int> five_data;
std::deque<int> six_data;
std::deque<int> seven_data;
std::deque<int> eight_data;
std::deque<int> nine_data;
std::deque<int> ten_data;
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
    print_data = {16, 32};
    one_data = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20};
    two_data = {10, 20, 30, 40, 50, 60, 70, 80, 90, 100};
    three_data = {20, 40, 60, 80, 100, 120, 140, 160, 180, 200, 220};
    four_data = {50, 100, 150, 200, 250, 300, 350, 400, 450, 500, 550, 600};
    five_data = {100, 200, 300, 400, 500, 600, 700, 800, 900, 1000};
    six_data = {200, 400, 600, 800, 1000, 1200, 1400, 1600, 1800, 2000};
    seven_data = {1000, 2000, 3000, 4000, 5000, 6000, 7000, 8000, 9000, 10000};
    eight_data = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20,21,22,23,24,25};
    nine_data = {5,10,15,20,25,30,35,40,45,50,55,60,65,70,75};
    ten_data = {2, 4, 8, 16, 32, 64, 128, 256, 512, 1024};

    theConfig.parse_config(argc, argv);
    //小数点位数
    theConfig.set_float(10);
    //设置随机数的上限，0为不设上限
    theConfig.set_dequeMax(2048);

    //全函数运行测试正确性
    theConfig.set_allFuncSize(25);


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
        data_deque = one_data;
        break;
    case 2:
        data_deque = two_data;
        break;
    case 3:
        data_deque = three_data;
        break;
    case 4:
        data_deque = four_data;
        break;
    case 5:
        data_deque = five_data;
        break;
    case 6:
        data_deque = six_data;
        break;
    case 7:
        data_deque = seven_data;
        break;
    case 8:
        data_deque = eight_data;
        break;
    case 9:
        data_deque = nine_data;
        break;
    case 10:
        data_deque = ten_data;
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
        case 29:
            test_list.test_list_func(theConfig.get_allFuncSize());
            exit(0);
            break;
        case 18:
            test_list.test_deque_move(size);  //参数中使用std::move有效
            break;
        default:
            cout<<"snat list no func"<<endl;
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
    std::deque<int> size = get_data_deque();

    DefiList test_list;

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
            test_list.test_ModifyValue(size);       //1次递归，移动:优化后使用move作为参数具有巨大性能提升
            break;
        case 9:
            test_list.test_ModifyIndex(size);          //1次递归，移动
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
            test_list.test_list_func(std::deque<int>(theConfig.get_allFuncSize()));
            exit(0);
        case 71:
            test_list.test_TwoFib(size);
            break;
        case 72:
            test_list.test_ThreeFib(size);
            break;
        case 73:
            test_list.test_FourFib(size);
            break;
        case 74:
            test_list.test_Jacobsthal(size);
            break;
        case 75:
            test_list.test_Narayana(size);
            break;
        case 76:
            test_list.test_Leonardo(size);
            break;
        case 77:
            test_list.test_Padua(size);
            break;
        case 78:
            test_list.test_Pell(size);
            break;
        case 79:
            test_list.test_Lucas(size);
            break;
        case 80:
            test_list.test_nineFib(theConfig.get_allFuncSize());
            break;
        default:
            test_list.test_list_func(std::deque<int>(theConfig.get_allFuncSize()));
            exit(0);
            break;
        }
}
void test_defi_tree(){
    std::deque<int> size = get_data_deque();

    DefiTree test_tree;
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
        case 52:
            test_tree.test_addroot(size);
            break; 
        case 59:
            cout<<" defi tree no func"<<endl;
            exit(0);
            break;
        case 60:
            test_tree.test_tree_move(size);
            break;  
        default:
            test_tree.test_tree_func(std::deque<int>(theConfig.get_allFuncSize()));
            exit(0);
            break;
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
            test_list.test_ModifyValue(size);       //1次递归，移动:优化后使用move作为参数具有巨大性能提升
            break;
        case 9:
            test_list.test_ModifyIndex(size);          //1次递归，移动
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
            //test_list.test_InsertSortPart(size);      //1次递归，移动，调用其他移动函数
            cout << "No need to test InsertSortPart" << endl;
            exit(0);
            break;
        case 16:
            test_list.test_InsertSort(size); 
            break;
        case 17:
            // test_list.test_Slength(theConfig.get_allFuncSize()); 
            test_list.test_Slength(size);
            // exit(0);  
            break;
        case 18:
            test_list.test_Stake(size);  
            // test_list.test_Stake(theConfig.get_allFuncSize()); 
            // exit(0);
            break;
        case 19:
            test_list.test_Sdrop(size);  
            // test_list.test_Sdrop(theConfig.get_allFuncSize());  
            // exit(0);  
            break;
        case 20:
            test_list.test_Supto(size);
            // test_list.test_Supto(theConfig.get_allFuncSize());
            // exit(0);
            break;
        case 21:
            test_list.test_Snth(size);
            // test_list.test_Snth(theConfig.get_allFuncSize());
            // exit(0);
            break;
        case 22:
            test_list.test_MergeSort(size); 
            // cout<<"no test func mergeSort"<<endl;  
            // exit(0);
            break;
        case 23:
            test_list.test_Bs(size);  
            break;
        case 24:
            test_list.test_Fib(theConfig.get_allFuncSize());
            exit(0);
            break;
        case 27:
            test_list.test_fiveRuleFunc(size);
            // test_list.test_fiveRuleFunc(theConfig.get_allFuncSize());
            // exit(0);
            break;
        case 28:
            test_list.test_deque_move(size);  
            break;
        case 29:
            test_list.test_list_func(theConfig.get_allFuncSize());
            exit(0);
        case 30:
            cout<<"rule list no compare"<<endl;
            exit(0);  
            break;
        default:
            cout<<"no test func "<<endl;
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


