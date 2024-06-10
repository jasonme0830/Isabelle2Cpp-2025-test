#include"main.hpp"


using namespace std;


void test_for_array()
{
    std::deque<int> list_size = {2, 8, 32, 128, 512, 2048};
    // list_size.push_back(8192);
    TestList test_list;
    // test_list.test_array();

    for(int size : list_size){
        // cout << list_size << endl;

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
    }

    TestOther test_other;
    // test_other.test_bs(list_size);           //1次递归，移动
    test_other.test_fib(40);                  //2次递归，记忆
}

void test_for_tree()
{
    std::deque<int> tree_size = {2, 8, 32, 128, 512, 2048};
    // tree_size.push_back(8192);

    TestTree test_tree;
    // test_tree.test_tree_func();

    for(int num : tree_size){
        // cout << tree_size << endl;

        // test_tree.test_tree_move(tree_size);    //测试使用move是否有效
        // test_tree.test_tree_insert(tree_size);  //一次递归，移动
        // test_tree.test_tree_delete(tree_size);  //一次递归，移动
        // test_tree.test_tree_change(tree_size);  //一次递归，移动
        // test_tree.test_tree_search(tree_size);  //二次递归，记忆
        // test_tree.test_tree_delroot(tree_size); //0次递归，引用，但调用其他一次递归函数(移动)
        // test_tree.test_tree_tolist(tree_size);  //2次递归，记忆
        // test_tree.test_tree_sort(tree_size);    //0次递归，引用，但调用其他函数(包括记忆)
    }
}

int main(){

    test_for_array();

    // test_for_tree();

    return 0;
}