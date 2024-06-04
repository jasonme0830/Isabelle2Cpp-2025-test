#include"main.hpp"


using namespace std;





int main(){

    TestTree test_tree;
    // int deque_size =    2;
    int deque_size =    8;
    // int deque_size =   32;
    // int deque_size =  128;
    // int deque_size =  512;
    // int deque_size = 2048;

    // int deque_size = 8192;

    cout << deque_size << endl;

    // test_tree.test_tree_move(deque_size);
    // test_tree.test_tree_func();

    // test_tree.test_tree_insert(deque_size);  //一次递归，移动
    // test_tree.test_tree_delete(deque_size);  //一次递归，移动
    // test_tree.test_tree_change(deque_size);  //一次递归，移动
    // test_tree.test_tree_search(deque_size);  //二次递归，记忆

    // test_tree.test_tree_delroot(deque_size); //0次递归，引用，但调用其他一次递归函数(移动)
    // test_tree.test_tree_tolist(deque_size);  //2次递归，记忆
    // test_tree.test_tree_sort(deque_size);    //0次递归，引用，但调用其他函数(包括记忆)


    TestList test_list;
    // test_list.test_array();
    // test_list.test_deque_move();  //参数中使用std::move有效

    // test_list.test_AddListHead(deque_size);  //0次递归，引用
    // test_list.test_AddListTail(deque_size);  //1次递归，移动
    // test_list.test_AddListI(deque_size);     //1次递归，移动
    // test_list.test_DelListHead(deque_size);  //0次递归，引用
    // test_list.test_DelListTail(deque_size);  //1次递归，移动
    // test_list.test_DelListI(deque_size);     //1次递归，移动
    // test_list.test_change(deque_size);       //1次递归，移动
    // test_list.test_search(deque_size);       //1次递归，移动:优化后使用move作为参数具有巨大性能提升

    test_list.test_app(deque_size);          //1次递归，移动
    // test_list.test_reverse(deque_size);      //1次递归，移动，调用其他移动函数
    // test_list.test_mergeSort(deque_size);    //2次递归，记忆:数据量过大报错

    return 0;
}