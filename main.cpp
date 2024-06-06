#include"main.hpp"


using namespace std;





int main(){

    TestTree test_tree;
    // int tree_size =    2;
    // int tree_size =    8;
    // int tree_size =   32;
    // int tree_size =  128;
    // int tree_size =  512;
    // int tree_size = 2048;
    // int tree_size = 8192;
    // cout << tree_size << endl;

    // test_tree.test_tree_move(tree_size);
    test_tree.test_tree_func();

    // test_tree.test_tree_insert(tree_size);  //一次递归，移动
    // test_tree.test_tree_delete(tree_size);  //一次递归，移动
    // test_tree.test_tree_change(tree_size);  //一次递归，移动
    // test_tree.test_tree_search(tree_size);  //二次递归，记忆
    // test_tree.test_tree_delroot(tree_size); //0次递归，引用，但调用其他一次递归函数(移动)
    // test_tree.test_tree_tolist(tree_size);  //2次递归，记忆
    // test_tree.test_tree_sort(tree_size);    //0次递归，引用，但调用其他函数(包括记忆)


    TestList test_list;
    // int list_size =    2;
    // int list_size =    8;
    // int list_size =   32;
    // int list_size =  128;
    // int list_size =  512;
    // int list_size = 2048;
    // int list_size = 8192;
    // cout << list_size << endl;

    // test_list.test_array();
    // test_list.test_deque_move();  //参数中使用std::move有效

    // test_list.test_AddListHead(list_size);  //0次递归，引用
    // test_list.test_AddListTail(list_size);  //1次递归，移动
    // test_list.test_AddListI(list_size);     //1次递归，移动
    // test_list.test_DelListHead(list_size);  //0次递归，引用
    // test_list.test_DelListTail(list_size);  //1次递归，移动
    // test_list.test_DelListI(list_size);     //1次递归，移动
    // test_list.test_change(list_size);       //1次递归，移动
    // test_list.test_search(list_size);       //1次递归，移动:优化后使用move作为参数具有巨大性能提升
    // test_list.test_app(list_size);          //1次递归，移动
    // test_list.test_reverse(list_size);      //1次递归，移动，调用其他移动函数
    // test_list.test_mergeSort(list_size);    //2次递归，记忆:数据量过大报错

    TestOther test_other;
    // test_other.test_bs(list_size);           //1次递归，移动
    // test_other.test_fib(40);                  //2次递归，记忆

    return 0;
}