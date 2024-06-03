#pragma once

#include <chrono> //用于获取程序段运行的时间
#include <iomanip> // 用于 setprecision 和 fixed，获取精确的时间而不是科学计数法
#include <iostream>
#include <string>
#include <random>
#include <type_traits> //获取引用指向的地址

#include "copy/copy.hpp"
#include "tree/treeBefore.hpp"

using namespace std;

class TestTree{

    bool copy;
    bool linklist;
    int float_size = 18;

    template<typename T1>
    void print_list(const std::deque<T1> &);
    tree<int> create_tree_one();
    tree<int> create_tree_raw();

    string depth_recu_tree(const tree<int> &);
    void print_tree(const tree<int> &);
    tree<int> receive_tree(tree<int>);

    string depth_recu_listtree(const tree<deque<int>> &);
    void print_listtree(const tree<deque<int>>&);

    std::deque<int> generateRandomNumbers(int);
    void checkRandomDeque(const deque<int>&);

public:
    TestTree(){
        copy = false;
        linklist = false;
    }

    void test_copy();

    void test_tree_copy();
    void test_tree_move();
    void test_tree_func();
    void test_tree_insert();
    void test_tree_delete();
    void test_tree_change();
    void test_tree_search();
    void test_tree_delroot();
    void test_tree_tolist();
    void test_tree_sort();
};

template<typename T1>
void TestTree::print_list(const std::deque<T1> &argu){
    for(int i=0;i<argu.size();i++){
        cout<<argu[i]<<" ";
    }
    cout<<endl;
}

void
TestTree::test_copy(){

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


tree<int>
TestTree::create_tree_one(){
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
TestTree::create_tree_raw(){
/*
 Node Tip 5 Tip
*/
    return tree<int>::Node(tree<int>::Tip(), 5, tree<int>::Tip());
}
string
TestTree::depth_recu_tree(const tree<int> &binary_tree){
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
TestTree::print_tree(const tree<int> &binary_tree){
    string tree_str = depth_recu_tree(binary_tree);
    cout << tree_str << endl;
}

tree<int>
TestTree::receive_tree(tree<int> tree)
{
    return tree;
}

string 
TestTree::depth_recu_listtree(const tree<deque<int>> &init_tree)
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
TestTree::print_listtree(const tree<deque<int>>& init_tree)
{
    cout << depth_recu_listtree(init_tree) << endl;
}
void
TestTree::test_tree_copy(){
    //证明copy功能没有问题
    tree<int> init_tree = create_tree_raw();

    init_tree = move_after::inserttree(6, init_tree);
    init_tree = move_after::inserttree(2, init_tree);
    tree<int> copy_tree = init_tree;
    print_tree(init_tree);
    print_tree(copy_tree);

    copy_tree = move_after::inserttree(8, copy_tree);
    copy_tree = move_after::inserttree(1, copy_tree);

    tree<int> move_tree = std::move(init_tree);
    copy_tree = move_after::changetree(6,7,copy_tree);
    move_tree = move_after::changetree(2,3,move_tree);
    // print_tree(init_tree);
    print_tree(copy_tree);
    print_tree(move_tree);
}
void
TestTree::test_tree_move()
{
    //测试move功能没有问题
    std::deque<int> num_deque = generateRandomNumbers(2500);
    // checkRandomDeque(num_deque);

    tree<int> copy_tree = tree<int>::Tip();
    tree<int> move_tree = tree<int>::Tip();
    for(int num : num_deque){
        copy_tree = move_after::inserttree(num, std::move(copy_tree));
        move_tree = move_after::inserttree(num, std::move(move_tree)) ;
    }
    // print_tree(copy_tree);
    // print_tree(move_tree);

    auto copy_start = std::chrono::high_resolution_clock::now();
    // tree<int> copy_tree_two = copy_tree;
    tree<int> copy_tree_two = receive_tree(copy_tree);
    auto copy_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
    // 将 duration 转换为秒  
    double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;


    auto move_start = std::chrono::high_resolution_clock::now();
    // tree<int> move_tree_two = std::move(move_tree);
    tree<int> move_tree_two = receive_tree(std::move(move_tree));
    auto move_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> move_elapsed = move_end - move_start;  
    // 将 duration 转换为秒  
    double move_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(move_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** Use move time: " << move_seconds << " s "<<endl;

    // print_tree(copy_tree_two);
    // print_tree(move_tree_two);
}

std::deque<int> 
TestTree::generateRandomNumbers(int count) {
    std::deque<int> randomNumbers;
    // randomNumbers.reserve(count); // 预分配空间以避免多次分配和重新分配

    // 定义随机数生成器
    std::random_device rd;
    std::mt19937 gen(rd());
    
    // 定义随机数分布范围，这里使用均匀分布
    std::uniform_int_distribution<> dis(1, count); // 生成1到n之间的随机数

    // 生成随机数并添加到向量中
    for (int i = 0; i < count; ++i) {
        randomNumbers.push_back(dis(gen));
    }

    return randomNumbers;
}
void
TestTree::checkRandomDeque(const std::deque<int> &num_deque)
{
    cout<<"Size: "<<num_deque.size()<<endl;
    for(int i=0; i<num_deque.size();++i){
        if(i%100 == 0){cout <<endl;}
        cout<<num_deque[i]<<" ";
    }
    cout<<endl;
}

void
TestTree::test_tree_func()
{
    tree<int> one_tree = create_tree_one();
    cout<<move_after::searchtree1(1, one_tree)<<endl;
    print_tree(move_after::inserttree(5, one_tree)); //更改了new_Node静态函数出现错误，还需要添加class的默认构造函数
    print_list(move_after::transtolist(one_tree));
    cout<<move_after::rightest(one_tree)<<endl;   //if表达式中条件判断出现失误
    print_tree(move_after::deltreeroot(one_tree));  //移动赋值运算符if语句改成std::holds_alternative<_Node>(other.value_)
    print_list(move_after::sorttree(one_tree));
    cout<<endl;

    tree<int> ord_tree = move_after::inserttree(5,move_after::inserttree(9,
                         move_after::inserttree(2,move_after::inserttree
                                    (3,move_after::inserttree(6,create_tree_raw())))));
    print_tree(move_after::inserttree(7,ord_tree));   
    print_tree(move_after::changetree(6, 7, ord_tree));
    print_tree(move_after::deltree(5, ord_tree));  //和deltreeroot问题一样
    print_tree(move_after::rightestleft(move_after::inserttree(8, ord_tree)));
}
void
TestTree::test_tree_insert()
{
    std::deque<int> num_deque = generateRandomNumbers(6250);
    // checkRandomDeque(num_deque);

    tree<int> copy_tree = tree<int>::Tip();
    auto copy_start = std::chrono::high_resolution_clock::now();
    for(int num : num_deque){
        copy_tree = move_before::inserttree(num, copy_tree);
    }
    // print_tree(copy_tree);
    auto copy_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
    // 将 duration 转换为秒  
    double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;



    tree<int> move_tree = tree<int>::Tip();
    auto move_start = std::chrono::high_resolution_clock::now();
    for(int num : num_deque){
        move_tree =  move_after::inserttree(num, move_tree) ;
    }
    // print_tree(move_tree);
    auto move_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> move_elapsed = move_end - move_start;  
    // 将 duration 转换为秒  
    double move_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(move_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** Use move time: " << move_seconds << " s "<<endl;



    tree<int> all_tree = tree<int>::Tip();
    auto all_start = std::chrono::high_resolution_clock::now();
    for(int num : num_deque){
        all_tree =  move_after::inserttree(num, std::move(all_tree)) ;
    }
    // print_tree(move_tree);
    auto all_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> all_elapsed = all_end - all_start;  
    // 将 duration 转换为秒  
    double all_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(all_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** all move time: " << all_seconds << " s "<<endl;

}
void
TestTree::test_tree_delete()
{
    int deque_size = 1250;
    std::deque<int> num_deque = generateRandomNumbers(deque_size);
    int mid_num = deque_size /2;
    // checkRandomDeque(num_deque);

    tree<int> copy_tree = tree<int>::Tip();
    tree<int> move_tree = tree<int>::Tip();
    tree<int> all_tree = tree<int>::Tip();
    for(int num : num_deque){
        copy_tree = move_after::inserttree(num, std::move(copy_tree));
        move_tree = move_after::inserttree(num, std::move(move_tree));
        all_tree =  move_after::inserttree(num, std::move(all_tree)) ;
    }
    // print_tree(all_tree);

    auto copy_start = std::chrono::high_resolution_clock::now();
    copy_tree = move_before::deltree(num_deque[mid_num], copy_tree);
    auto copy_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
    // 将 duration 转换为秒  
    double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;
    // print_tree(copy_tree);

    auto move_start = std::chrono::high_resolution_clock::now();
    move_tree = move_after::deltree(num_deque[mid_num], move_tree);
    auto move_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> move_elapsed = move_end - move_start;  
    // 将 duration 转换为秒  
    double move_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(move_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** Use move time: " << move_seconds << " s "<<endl;    
    // print_tree(move_tree);

    
    auto all_start = std::chrono::high_resolution_clock::now();
    all_tree = move_after::deltree(num_deque[mid_num], std::move(all_tree));
    auto all_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> all_elapsed = all_end - all_start;  
    // 将 duration 转换为秒  
    double all_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(all_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** all move time: " << all_seconds << " s "<<endl;
    // print_tree(all_tree);

}
void
TestTree::test_tree_change()
{
    int deque_size = 1250;
    std::deque<int> num_deque = generateRandomNumbers(deque_size);
    int mid_num = deque_size /2;
    // checkRandomDeque(num_deque);

    tree<int> copy_tree = tree<int>::Tip();
    tree<int> move_tree = tree<int>::Tip();
    tree<int> all_tree = tree<int>::Tip();
    for(int num : num_deque){
        copy_tree = move_after::inserttree(num, std::move(copy_tree));
        move_tree = move_after::inserttree(num, std::move(move_tree));
        all_tree = move_after::inserttree(num, std::move(all_tree));
    }
    // print_tree(all_tree);

    auto copy_start = std::chrono::high_resolution_clock::now();
    copy_tree = move_before::changetree(num_deque[mid_num], 0, copy_tree);
    auto copy_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
    // 将 duration 转换为秒  
    double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;
    // print_tree(copy_tree);

    auto move_start = std::chrono::high_resolution_clock::now();
    move_tree = move_after::changetree(num_deque[mid_num], 0, move_tree);
    auto move_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> move_elapsed = move_end - move_start;  
    // 将 duration 转换为秒  
    double move_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(move_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** Use move time: " << move_seconds << " s "<<endl;
    // print_tree(move_tree);

    auto all_start = std::chrono::high_resolution_clock::now();
    all_tree = move_after::changetree(num_deque[mid_num], 0, std::move(all_tree));
    auto all_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> all_elapsed = all_end - all_start;  
    // 将 duration 转换为秒  
    double all_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(all_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** all move time: " << all_seconds << " s "<<endl;
    // print_tree(all_tree);

}
void
TestTree::test_tree_search()
{
    int deque_size = 1250;
    std::deque<int> num_deque = generateRandomNumbers(deque_size);
    int mid_num = deque_size /2;
    // checkRandomDeque(num_deque);

    tree<int> copy_tree = tree<int>::Tip();
    tree<int> move_tree = tree<int>::Tip();
    for(int num : num_deque){
        copy_tree = move_after::inserttree(num, std::move(copy_tree));
        move_tree = move_after::inserttree(num, std::move(move_tree));
    }
    // print_tree(init_tree);

    auto copy_start = std::chrono::high_resolution_clock::now();
    move_before::searchtree1(num_deque[mid_num], copy_tree);
    auto copy_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
    // 将 duration 转换为秒  
    double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;


    auto move_start = std::chrono::high_resolution_clock::now();
    move_after::searchtree1(num_deque[mid_num], move_tree);
    auto move_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> move_elapsed = move_end - move_start;  
    // 将 duration 转换为秒  
    double move_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(move_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** Use move time: " << move_seconds << " s "<<endl;
}
void
TestTree::test_tree_delroot()
{
    int deque_size = 1250;
    std::deque<int> num_deque = generateRandomNumbers(deque_size);
    int mid_num = deque_size /2;
    // checkRandomDeque(num_deque);

    tree<int> copy_tree = tree<int>::Tip();
    tree<int> raw_tree = tree<int>::Tip();
    tree<int> move_tree = tree<int>::Tip();
    for(int num : num_deque){
        copy_tree = move_before::inserttree(num, std::move(copy_tree));
        raw_tree = move_before::inserttree(num, std::move(raw_tree));
        move_tree = move_before::inserttree(num, std::move(move_tree));
    }
    // print_tree(move_tree);

    auto copy_start = std::chrono::high_resolution_clock::now();
    copy_tree = move_before::deltreeroot(copy_tree);
    auto copy_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
    // 将 duration 转换为秒  
    double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;
    // print_tree(copy_tree);

    auto raw_start = std::chrono::high_resolution_clock::now();
    raw_tree = move_before::deltreerootRaw(raw_tree);
    auto raw_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> raw_elapsed = raw_end - raw_start;  
    // 将 duration 转换为秒  
    double raw_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(raw_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** use & raw time: " << raw_seconds << " s "<<endl;
    // print_tree(raw_tree);

    auto move_start = std::chrono::high_resolution_clock::now();
    move_tree = move_after::deltreeroot(move_tree);
    auto move_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> move_elapsed = move_end - move_start;  
    // 将 duration 转换为秒  
    double move_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(move_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** Use move time: " << move_seconds << " s "<<endl;
    // print_tree(move_tree);

}
void
TestTree::test_tree_tolist()
{
    std::deque<int> num_deque = generateRandomNumbers(1250);
    // checkRandomDeque(num_deque);

    tree<int> copy_tree = tree<int>::Tip();
    tree<int> move_tree = tree<int>::Tip();
    for(int num : num_deque){
        copy_tree = move_after::inserttree(num, copy_tree);
        move_tree = move_after::inserttree(num, move_tree);
    }
    // print_tree(init_tree);

    auto copy_start = std::chrono::high_resolution_clock::now();
    std::deque<int> copy_list = move_before::transtolist(copy_tree);
    auto copy_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
    // 将 duration 转换为秒  
    double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;
    // cout<<"copy list size: "<<copy_list.size()<<endl;

    auto move_start = std::chrono::high_resolution_clock::now();
    std::deque<int> move_list = move_after::transtolist(move_tree);
    auto move_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> move_elapsed = move_end - move_start;  
    // 将 duration 转换为秒  
    double move_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(move_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** Use move time: " << move_seconds << " s "<<endl;
    // cout<<"move list size: "<<move_list.size()<<endl;

}
void
TestTree::test_tree_sort()
{
    std::deque<int> num_deque = generateRandomNumbers(1250);
    // checkRandomDeque(num_deque);

    tree<int> copy_tree = tree<int>::Tip();
    tree<int> raw_tree = tree<int>::Tip();
    tree<int> move_tree = tree<int>::Tip();
    for(int num : num_deque){
        copy_tree = move_after::inserttree(num, copy_tree);
        raw_tree = move_after::inserttree(num, raw_tree);
        move_tree = move_after::inserttree(num, move_tree);
    }
    // print_tree(init_tree);

    auto copy_start = std::chrono::high_resolution_clock::now();
    std::deque<int> copy_list = move_before::sorttree(copy_tree);
    auto copy_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
    // 将 duration 转换为秒  
    double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;
    // cout<<"copy list size: "<<copy_list.size()<<endl;
    // for(int i=0;i<copy_list.size();++i){
    //     cout<<copy_list[i]<<" ";
    // }


    auto raw_start = std::chrono::high_resolution_clock::now();
    std::deque<int> raw_list = move_before::sorttreeRaw(raw_tree);
    auto raw_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> raw_elapsed = raw_end - raw_start;  
    // 将 duration 转换为秒  
    double raw_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(raw_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** Copy time: " << raw_seconds << " s "<<endl;
    // cout<<"copy list size: "<<raw_list.size()<<endl;
    // for(int i=0;i<raw_list.size();++i){
    //     cout<<raw_list[i]<<" ";
    // }


    auto move_start = std::chrono::high_resolution_clock::now();
    std::deque<int> move_list = move_after::sorttree(move_tree);
    auto move_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> move_elapsed = move_end - move_start;  
    // 将 duration 转换为秒  
    double move_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(move_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** Use move time: " << move_seconds << " s "<<endl;
    // cout<<"move list size: "<<move_list.size()<<endl;
    // for(int i=0;i<move_list.size();++i){
    //     cout<<move_list[i]<<" ";
    // }

}


