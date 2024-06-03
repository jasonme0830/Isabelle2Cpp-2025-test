#include"main.hpp"


using namespace std;





int main(){

    TestTree test_tree;

    // test_tree.test_copy();
    // test_tree.test_linklist();

    // test_tree.test_array();


    // test_tree.test_tree_move();
    // test_tree.test_tree_func();
    
    // test_tree.test_tree_insert();  //一次递归，移动
    // test_tree.test_tree_delete();  //一次递归，移动
    // test_tree.test_tree_change();  //一次递归，移动
    // test_tree.test_tree_search();  //二次递归，记忆

    // test_tree.test_tree_delroot(); //0次递归，引用，但调用其他一次递归函数(移动)
    // test_tree.test_tree_tolist();  //2次递归，记忆
    // test_tree.test_tree_sort();    //0次递归，引用，但调用其他函数(包括记忆)


    TestList test_list;
    // test_list.test_array();
    // test_list.test_deque_move();  //参数中使用std::move有效

    // test_list.test_AddListHead();  //0次递归，引用
    // test_list.test_AddListTail();  //1次递归，移动
    // test_list.test_AddListI();     //1次递归，移动
    // test_list.test_DelListHead();  //0次递归，引用
    // test_list.test_DelListTail();  //1次递归，移动
    // test_list.test_DelListI();     //1次递归，移动
    // test_list.test_change();       //1次递归，移动
    // test_list.test_search();       //1次递归，移动
    // test_list.test_reverse();      //1次递归，移动
    test_list.test_mergeSort();    //2次递归，记忆

    return 0;
}