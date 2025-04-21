#include <iostream>
#include <deque>
#include <string>

#include "optimize/call.hpp"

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


void test_list();
void test_num();
void test_tree();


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


    switch (theConfig.get_type())
    {
    case 0:
        test_list();
        break;
    case 1:
        test_num();
        break;
    case 2:
        test_tree();
        break;
    default:
        cout << "error type!" << endl;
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


void test_list(){
    std::deque<int> data_deque = get_data_deque();

    TestList test_list;

    for(int size : data_deque){
        cout << endl << size << "   " << endl;

        switch (theConfig.get_func())
        {
        case 1:
            test_list.test_AddListHead(size);  
            break;
        case 2:
            test_list.test_AddListTail(size); 
            break;
        case 3:
            test_list.test_AddListI(size);   
            break;
        case 4:
            test_list.test_DelListHead(size);  
            break;
        case 5:
            test_list.test_DelListTail(size);  
            break;
        case 6:
            test_list.test_DelListI(size);     
            break;
        case 7:
            test_list.test_SearchList(size);      
            break;
        case 8:
            test_list.test_ModifyValue(size);      
            break;
        case 9:
            test_list.test_ModifyIndex(size);      
            break;
        case 10:
            cout<<"Filter"<<endl;
            exit(0);      
            break;
        case 11:
            test_list.test_App(size);     
            break;
        case 12:
            test_list.test_Reverse(size);    
            break;
        case 13:
            test_list.test_Reverse2(size);     
            break;
        case 14:
            test_list.test_Insert(size);  
            break;
        case 15:
            cout<<"no need to test InsertSortPart"<<endl;
            exit(0);    
            break;
        case 16:
            test_list.test_InsertSort(size);   
            break;
        case 17:
            test_list.test_MergeSort(size);
            break;
        case 18:
            test_list.test_Bs(size);
            break;
        case 21:
            cout<<"Slength"<<endl;
            exit(0);    
            break;
        case 22:
            cout<<"Stake"<<endl;
            exit(0);    
            break;
        case 23:
            cout<<"Sdrop"<<endl;
            exit(0);    
            break;
        case 24:
            cout<<"Supto"<<endl;
            exit(0);    
            break;
        case 25:
            cout<<"Snth"<<endl;
            exit(0);    
            break;
        case 31:
            cout<<"fiveRuleFunc"<<endl;
            exit(0);
            break;
        case 32:
            cout<<"TestListMove"<<endl;
            exit(0);
            break;
        case 33:
            test_list.test_list_func(theConfig.get_allFuncSize());
            exit(0);
            break;
        case 34:
            cout<<"TestListCompare"<<endl;
            exit(0);
            break;
        default:
            cout<<"error list function!"<<endl;
            exit(0);
            break;
        }    
    }
}
void test_num(){
    std::deque<int> data_deque = get_data_deque();

    TestNum test_num;


    switch (theConfig.get_func())
    {
    case 1:
        test_num.test_TwoFib(data_deque);
        break;
    case 2:
        test_num.test_ThreeFib(data_deque);
        break;
    case 3:
        test_num.test_FourFib(data_deque);
        break;
    case 4:
        test_num.test_Jacobsthal(data_deque);
        break;
    case 5:
        test_num.test_Narayana(data_deque);
        break;
    case 6:
        test_num.test_Leonardo(data_deque);
        break;
    case 7:
        test_num.test_Padua(data_deque);
        break;
    case 8:
        test_num.test_Pell(data_deque);
        break;
    case 9:
        test_num.test_Lucas(data_deque);
        break;
    case 10:
        test_num.test_nineFib(theConfig.get_allFuncSize());
        break;
    default:
        cout << "error num function!" << endl;
        break;
    }
}
void test_tree(){
    std::deque<int> data_deque = get_data_deque();

    TestTree test_tree;

    for(int size : data_deque){
        cout << endl << size << "   " << endl;

        switch (theConfig.get_func())
        {
        case 1:
            test_tree.test_searchTree1(size);
            break;
        case 2:
            test_tree.test_searchTree2(size);
            break;
        case 3:
            test_tree.test_searchTree3(size);
            break;
        case 4:
            test_tree.test_insertTree(size);
            break;
        case 5:
            test_tree.test_transtolist(size);
            break;
        case 6:
            test_tree.test_rightest(size);
            break;
        case 7:
            test_tree.test_rightestleft(size);
            break;
        case 8:
            test_tree.test_delroot(size);
            break;
        case 9:
            test_tree.test_delete(size);
            break;  
        case 10:
            test_tree.test_changeTree(size);   
            break;
        case 11:
            test_tree.test_sortTree(size);
            break; 
        case 12:
            test_tree.test_addtreeroot(size);
            break;
        case 58:
            test_tree.test_tree_func(theConfig.get_allFuncSize());
            exit(0);
            break;
        case 59:
            cout<<"no testTreeCompare"<<endl;;
            exit(0);
            break;
        case 60:
            test_tree.test_copy_move(size);
            break;  
        default:
            cout<<"error tree function!"<<endl;
            break;
        }    
    }
}





