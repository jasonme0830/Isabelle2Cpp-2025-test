#pragma once

#include <chrono> //用于获取程序段运行的时间
#include <iomanip> // 用于 setprecision 和 fixed，获取精确的时间而不是科学计数法
#include <iostream>
#include <string>

#include "copy/copy.hpp"
#include "linklist/linklist.hpp"
#include "array/listsBefore.hpp"
#include "tree/treeBefore.hpp"

using namespace std;

class TestMove{

    bool copy;
    bool linklist;

    template<typename T1>
    void print_list(const std::deque<T1> &);
    tree<int> create_tree_one();
    tree<int> create_tree_raw();

    string depth_recu_tree(const tree<int> &);
    void print_tree(const tree<int> &);

    string depth_recu_listtree(const tree<deque<int>> &);
    void print_listtree(const tree<deque<int>>&);

public:
    TestMove(){
        copy = false;
        linklist = false;
    }

    void test_copy();
    void test_linklist();

    void test_array();
    void test_tree();
};

template<typename T1>
void TestMove::print_list(const std::deque<T1> &argu){
    for(int i=0;i<argu.size();i++){
        cout<<argu[i]<<" ";
    }
    cout<<endl;
}

void
TestMove::test_copy(){

    std::list<int> alist;
    for(int i=0;i<1000000;++i){
        alist.push_back(i);
    }
    std::list<int> blist;
    for(int i=0;i<1000000;++i){
        blist.push_back(1111111);
    }
    std::list<int> clist;
    for(int i=0;i<1000000; ++i){
        clist.push_back(2222222);
    }

    tree<list<int>> one_tree = tree<list<int>>::Node(
        tree<list<int>>::Node(tree<list<int>>::Tip(),blist,tree<list<int>>::Tip()),
        alist,
        tree<list<int>>::Node(tree<list<int>>::Tip(),clist,tree<list<int>>::Tip())
    );



    auto copy_start = std::chrono::high_resolution_clock::now();
    tree<list<int>> copy_tree = one_tree;
    auto copy_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
    // 将 duration 转换为秒  
    double elapsed_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(20); // 例如，设置为n位小数 
    std::cout << "*** Copy time: " << elapsed_seconds << " s "<<endl;


    auto move_start = std::chrono::high_resolution_clock::now();
    tree<list<int>> move_tree = std::move(one_tree);
    auto move_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> move_elapsed = move_end - move_start;  
    // 将 duration 转换为秒  
    double move_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(move_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(20); // 例如，设置为n位小数 
    std::cout << "*** Move time: " << move_seconds << " s "<<endl;

}

template<typename T>
void getListIntByIndex(DoublyLinkedList<T> list_three, int TEST_INDEX){

    cout<<list_three.getSize()<<endl;
    cout<<"test move data right: "<<list_three.getByIndex(TEST_INDEX)->data<<endl;
}
void
TestMove::test_linklist(){
    DoublyLinkedList<int> list_one;
    int LIST_SIZE = 10000;
    int TEST_INDEX = 666;

    for(int i=0;i<LIST_SIZE;i++){
        list_one.add(i);
    }

    cout<<list_one.getSize()<<endl;

    //not use std::move
    auto start = std::chrono::high_resolution_clock::now();
    getListIntByIndex(list_one, TEST_INDEX);
    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed = end - start;
    cout<<"### Not use move time: "<<elapsed.count()<<"s\n";


    //use std::move
    auto move_start = std::chrono::high_resolution_clock::now(); 
    DoublyLinkedList<int> list_two;
    list_two = std::move(list_one); 
    auto move_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> move_elapsed = move_end - move_start;  
    // 将 duration 转换为秒  
    double elapsed_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(move_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(20); // 例如，设置为6位小数 
    std::cout << "*** Use move time: " << move_elapsed.count() << "s  Size: "<<list_two.getSize()<<endl;
    cout<<"test move data right: "<<list_two.getByIndex(666)->data<<endl;
}

void
TestMove::test_array(){
    std::deque<int> one_deque = {2,9,11,23,44};
    std::deque<int> two_deque = {99,89,72,77,81};

    one_deque = AddListHead(3, one_deque);
    print_list(one_deque);
    one_deque = AddListTail(7, one_deque);
    print_list(one_deque);
    one_deque = AddListI(2, 1, one_deque);
    print_list(one_deque);
    one_deque = DelListHead(one_deque);
    print_list(one_deque);
    one_deque = DelListTail(one_deque);
    print_list(one_deque);
    one_deque = DelListI(3, one_deque);
    print_list(one_deque);
    cout<<endl;

    cout<<SearchList(45, one_deque)<<endl;
    one_deque = Modify1(11, 12, one_deque);
    print_list(one_deque);
    one_deque = Modify2(3, 50, one_deque);
    print_list(one_deque);
    one_deque = Reverse2(one_deque);
    print_list(one_deque);
    one_deque = Reverse(one_deque);
    print_list(one_deque);
    std::deque<int> temp_deque = app(one_deque, two_deque);
    print_list(temp_deque);
    cout<<endl;

    temp_deque = MergeSort(temp_deque);
    print_list(temp_deque);
    temp_deque = Insert(56, temp_deque);
    print_list(temp_deque);
    one_deque = MergeSort(one_deque);
    two_deque = MergeSort(two_deque);
    temp_deque = InsertSortPart(two_deque, one_deque);
    print_list(temp_deque);
}

tree<int>
TestMove::create_tree_one(){
/*
Node    (Node 
            (Node Tip 5 Tip) 
            3 
            (Node Tip 8 Tip) ) 
        1 
        (Node 
            (Node Tip 6 Tip) 
            2 
            (Node Tip 7 Tip) )" 

*/
    return tree<int>::Node(
        tree<int>::Node(
            tree<int>::Node(tree<int>::Tip(), 5, tree<int>::Tip()),
            3,
            tree<int>::Node(tree<int>::Tip(), 8, tree<int>::Tip())
        ),
        1,
        tree<int>::Node(
            tree<int>::Node(tree<int>::Tip(), 6, tree<int>::Tip()),
            2,
            tree<int>::Node(tree<int>::Tip(), 7, tree<int>::Tip())            
        )
    );
}
tree<int>
TestMove::create_tree_raw(){
/*
 Node Tip 5 Tip
*/
    return tree<int>::Node(tree<int>::Tip(), 5, tree<int>::Tip());
}
string
TestMove::depth_recu_tree(const tree<int> &binary_tree){
    string line = "";
    if(binary_tree.is_Tip()){
        line = "Tip";
    }
    if(binary_tree.is_Node()){
        line += "(";
        line += depth_recu_tree(binary_tree.as_Node().p1());
        line += " "+std::to_string(binary_tree.as_Node().p2())+" ";
        line += depth_recu_tree(binary_tree.as_Node().p3());
        line += ")";
    }
    return line;
}
void
TestMove::print_tree(const tree<int> &binary_tree){
    string tree_str = depth_recu_tree(binary_tree);
    cout << tree_str << endl;
}

string 
TestMove::depth_recu_listtree(const tree<deque<int>> &init_tree)
{
    string line = "";
    if(init_tree.is_Tip()){
        line = "Tip";
    }
    if(init_tree.is_Node()){
        line += "(";
        line += depth_recu_listtree(init_tree.as_Node().p1());
        line += " "+std::to_string(init_tree.as_Node().p2().size())+" ";
        line += depth_recu_listtree(init_tree.as_Node().p3());
        line += ")";
    }
    return line;    
}
void 
TestMove::print_listtree(const tree<deque<int>>& init_tree)
{
    cout << depth_recu_listtree(init_tree) << endl;
}
void
TestMove::test_tree(){

    // tree<int> one_tree = create_tree_one();
    // print_tree(one_tree);
    tree<deque<int>> init_tree = tree<deque<int>>::Tip();

    std::deque<int> alist;
    for(int i=0;i<1000000;++i){
        alist.push_back(i);
    }
    std::deque<int> blist;
    for(int i=0;i<100000;++i){
        blist.push_back(1111);
    }
    std::deque<int> clist;
    for(int i=0;i<10000000; ++i){
        clist.push_back(22222);
    }
    std::deque<int> dlist;
    for(int i=0;i<20000000; ++i){
        dlist.push_back(223322);
    }
    std::deque<int> elist;
    for(int i=0;i<2000000; ++i){
        elist.push_back(44444);
    }
    std::deque<int> flist;
    for(int i=0;i<9000000; ++i){
        flist.push_back(99999);
    }


    auto copy_start = std::chrono::high_resolution_clock::now();

    tree<deque<int>> one_tree = inserttree2(flist,inserttree2(elist,
    inserttree2(dlist,inserttree2(clist,
    inserttree2(blist,inserttree2(alist, init_tree))))));

    auto copy_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
    // 将 duration 转换为秒  
    double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(20); // 例如，设置为n位小数 
    std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;

    print_listtree(one_tree);



    auto move_start = std::chrono::high_resolution_clock::now();

    tree<deque<int>> two_tree = inserttree(flist,inserttree(elist,
    inserttree(dlist,inserttree(clist,
    inserttree(blist, inserttree(alist, init_tree))))));

    auto move_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> move_elapsed = move_end - move_start;  
    // 将 duration 转换为秒  
    double move_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(move_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(20); // 例如，设置为n位小数 
    std::cout << "*** Use move time: " << move_seconds << " s "<<endl;

    print_listtree(two_tree);


    // cout<<searchtree1(1, one_tree)<<endl;
    // print_tree(inserttree(5, one_tree)); //更改了new_Node静态函数出现错误，还需要添加class的默认构造函数
    // print_list(transtolist(one_tree));
    // cout<<rightest(one_tree)<<endl;   //if表达式中条件判断出现失误
    // print_tree(deltreeroot(one_tree));  //移动赋值运算符if语句改成std::holds_alternative<_Node>(other.value_)
    // print_list(sorttree(one_tree));
    // cout<<endl;

    // tree<int> ord_tree = inserttree(5,inserttree(9,inserttree(2,inserttree(3,inserttree(6,create_tree_raw())))));
    // print_tree(inserttree(7,ord_tree));   
    // print_tree(changetree(6, 7, ord_tree));
    // print_tree(deltree(5, ord_tree));  //和deltreeroot问题一样
    // print_tree(rightestleft(inserttree(8, ord_tree)));
}









