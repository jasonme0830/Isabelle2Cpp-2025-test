#include "call.hpp"

std::deque<std::uint64_t> 
TestTree::generateRandomNumbers(int count) {
    int deque_max = 0;
    if(theConfig.get_dequeMax()){
        deque_max = theConfig.get_dequeMax();
    }else{
        deque_max = count;
    }
    std::deque<std::uint64_t> randomNumbers;
    // randomNumbers.reserve(count); // 预分配空间以避免多次分配和重新分配

    // 定义随机数生成器
    std::random_device rd;
    std::mt19937 gen(rd());
    
    // 定义随机数分布范围，这里使用均匀分布
    std::uniform_int_distribution<> dis(1, deque_max); // 生成1到n之间的随机数

    // 生成随机数并添加到向量中
    for (int i = 0; i < count; ++i) {
        randomNumbers.push_back(dis(gen));
    }

    return randomNumbers;
}
void
TestTree::checkRandomDeque(const std::deque<std::uint64_t> &num_deque)
{
    cout<<"Size: "<<num_deque.size()<<endl;
    for(size_t i=0; i<num_deque.size();++i){
        if(i%100 == 0){cout <<endl;}
        cout<<num_deque[i]<<" ";
    }
    cout<<endl;
}

tree<uint64_t>
TestTree::receive_tree(tree<uint64_t> tree)
{
    return tree;
}
template<typename T1>
void
TestTree::print_list(const deque<T1> &num_deque)
{
    for(auto num : num_deque){
        cout<<num<<" ";
    }
    cout<<endl;
}
void
TestTree::print_tree(const tree<uint64_t> &tree)
{
    if(tree.is_Tip()) return;
    
    print_tree(tree.as_Node().p1());
    cout<<tree.as_Node().p2()<<" ";
    print_tree(tree.as_Node().p3());
}



void
TestTree::test_searchTree1(int deque_size)
{
    std::deque<uint64_t> num_deque = generateRandomNumbers(deque_size);
    int mid_num = deque_size /2;
    // checkRandomDeque(num_deque);

    tree<uint64_t> init_tree = tree<uint64_t>::Tip();
    for(uint64_t num : num_deque){
        init_tree = tree_after::inserttree(num, std::move(init_tree));
    }
    // print_tree(init_tree);

    auto copy_start = std::chrono::high_resolution_clock::now();
        bool res_raw = tree_raw::searchtree1(num_deque[mid_num], init_tree);
    auto copy_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
    // 将 duration 转换为秒  
    double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** Raw time: " << copy_seconds << " s "<<endl;

    auto addr_start = std::chrono::high_resolution_clock::now();
        bool res_addr = tree_after::searchtree1(num_deque[mid_num], init_tree);
    auto addr_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
    double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** After time: " << addr_seconds << " s "<<endl;


    if(theConfig.get_data() == 0){
        cout<< res_raw << res_addr <<endl;
        print_tree(init_tree);
    }
}

void
TestTree::test_searchTree2(int deque_size)
{
    std::deque<uint64_t> num_deque = generateRandomNumbers(deque_size);
    int mid_num = deque_size /2;
    // checkRandomDeque(num_deque);

    tree<uint64_t> init_tree = tree<uint64_t>::Tip();
    for(uint64_t num : num_deque){
        init_tree = tree_after::inserttree(num, std::move(init_tree));
    }
    // print_tree(init_tree);

    auto copy_start = std::chrono::high_resolution_clock::now();
        bool res_raw = tree_raw::searchtree2(num_deque[mid_num], init_tree);
    auto copy_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
    // 将 duration 转换为秒  
    double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** Raw time: " << copy_seconds << " s "<<endl;


    auto addr_start = std::chrono::high_resolution_clock::now();
        bool res_addr = tree_after::searchtree2(num_deque[mid_num], init_tree);
    auto addr_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
    // 将 duration 转换为秒  
    double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** After time: " << addr_seconds << " s "<<endl;


    if(theConfig.get_data() == 0){
        cout<< res_raw << res_addr <<endl;
        print_tree(init_tree);
    }
}

void
TestTree::test_searchTree3(int deque_size)
{
    std::deque<uint64_t> num_deque = generateRandomNumbers(deque_size);
    int mid_num = deque_size /2;
    // checkRandomDeque(num_deque);

    tree<uint64_t> init_tree = tree<uint64_t>::Tip();
    for(uint64_t num : num_deque){
        init_tree = tree_after::inserttree(num, std::move(init_tree));
    }
    // print_tree(init_tree);

    auto copy_start = std::chrono::high_resolution_clock::now();
        bool res_raw = tree_raw::searchtree3(num_deque[mid_num], init_tree);
    auto copy_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
    // 将 duration 转换为秒  
    double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** Raw time: " << copy_seconds << " s "<<endl;

    auto addr_start = std::chrono::high_resolution_clock::now();
        bool res_addr = tree_after::searchtree3(num_deque[mid_num], init_tree);
    auto addr_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
    double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** After time: " << addr_seconds << " s "<<endl;


    if(theConfig.get_data() == 0){
        cout<< res_raw << res_addr <<endl;
    print_tree(init_tree);
    }
}

void
TestTree::test_insertTree(int deque_size)
{
    std::deque<uint64_t> num_deque = generateRandomNumbers(deque_size);
    // checkRandomDeque(num_deque);

    tree<uint64_t> init_tree = tree<uint64_t>::Tip();
    for(uint64_t num : num_deque){
        init_tree = tree_after::inserttree(num, std::move(init_tree));
    }
    // print_tree(init_tree);
    
    auto copy_start = std::chrono::high_resolution_clock::now();
        auto raw_tree = tree_raw::inserttree(num_deque[deque_size-1], init_tree);
    auto copy_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
    // 将 duration 转换为秒  
    double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** Raw time: " << copy_seconds << " s "<<endl;

    auto addr_start = std::chrono::high_resolution_clock::now();
        auto after_tree =  tree_after::inserttree(num_deque[deque_size-1], init_tree) ;
    auto addr_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
    double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();    
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** After time: " << addr_seconds << " s "<<endl;


    if(theConfig.get_data() == 0){
        print_tree(init_tree);  cout<<endl;
        print_tree(raw_tree);  cout<<endl;
        print_tree(after_tree);  cout<<endl;
    }
}

void
TestTree::test_transtolist(int deque_size)
{
    std::deque<uint64_t> num_deque = generateRandomNumbers(deque_size);
    int mid_num = deque_size /2;
    // checkRandomDeque(num_deque);

    tree<uint64_t> init_tree = tree<uint64_t>::Tip();
    for(uint64_t num : num_deque){
        init_tree = tree_after::inserttree(num, std::move(init_tree));
    }
    // print_tree(init_tree);

    auto copy_start = std::chrono::high_resolution_clock::now();
        std::deque<uint64_t> raw_list = tree_raw::transtolist(init_tree);
    auto copy_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
    // 将 duration 转换为秒  
    double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** Raw time: " << copy_seconds << " s "<<endl;


    auto addr_start = std::chrono::high_resolution_clock::now();
        std::deque<uint64_t> after_list = tree_after::transtolist(init_tree);
    auto addr_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
    // 将 duration 转换为秒  
    double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** After time: " << addr_seconds << " s "<<endl;


    if(theConfig.get_data() == 0){
        print_list(raw_list);
        print_list(after_list);
    }
}

void
TestTree::test_rightest(int deque_size)
{
    std::deque<uint64_t> num_deque = generateRandomNumbers(deque_size);
    // checkRandomDeque(num_deque);

    tree<uint64_t> init_tree = tree<uint64_t>::Tip();
    for(uint64_t num : num_deque){
        init_tree = tree_after::inserttree(num, std::move(init_tree));
    }

    auto copy_start = std::chrono::high_resolution_clock::now();
        uint64_t copy_num = tree_raw::rightest(init_tree);
    auto copy_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
    // 将 duration 转换为秒  
    double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** Raw time: " << copy_seconds << " s "<<endl;

    auto addr_start = std::chrono::high_resolution_clock::now();
        uint64_t addr_num = tree_after::rightest(init_tree);
    auto addr_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
    double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** After time: " << addr_seconds << " s "<<endl;


    cout<<copy_num<<" "<<addr_num<<" "<<endl;
}

void
TestTree::test_rightestleft(int deque_size)
{
    std::deque<uint64_t> num_deque = generateRandomNumbers(deque_size);
    int mid_num = deque_size /2;
    // checkRandomDeque(num_deque);

    tree<uint64_t> init_tree = tree<uint64_t>::Tip();
    for(uint64_t num : num_deque){
        init_tree = tree_after::inserttree(num, std::move(init_tree));
    }
    print_tree(init_tree);

    auto copy_start = std::chrono::high_resolution_clock::now();
        auto raw_tree = tree_raw::rightestleft(init_tree);
    auto copy_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
    // 将 duration 转换为秒  
    double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** Raw time: " << copy_seconds << " s "<<endl;

    auto addr_start = std::chrono::high_resolution_clock::now();
        auto after_tree = tree_after::rightestleft(init_tree);
    auto addr_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
    double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** After time: " << addr_seconds << " s "<<endl;


  if(theConfig.get_data() == 0){
    print_tree(init_tree);   cout<<endl;
    print_tree(raw_tree);   cout<<endl;
    print_tree(after_tree);   cout<<endl;
  }
}

void
TestTree::test_delroot(int deque_size)
{
    std::deque<uint64_t> num_deque = generateRandomNumbers(deque_size);
    int mid_num = deque_size /2;
    // checkRandomDeque(num_deque);

    tree<uint64_t> init_tree = tree<uint64_t>::Tip();
    for(uint64_t num : num_deque){
        init_tree = tree_after::inserttree(num, std::move(init_tree));
    }
    // print_tree(init_tree);

    auto copy_start = std::chrono::high_resolution_clock::now();
        auto raw_tree = tree_raw::deltreeroot(init_tree);
    auto copy_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
    // 将 duration 转换为秒  
    double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** Raw time: " << copy_seconds << " s "<<endl;

    auto addr_start = std::chrono::high_resolution_clock::now();
        auto after_tree = tree_after::deltreeroot(init_tree);
    auto addr_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> addr_elapsed = addr_end - addr_start;    
    double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** After time: " << addr_seconds << " s "<<endl;


    if(theConfig.get_data() == 0){
        print_tree(init_tree);  cout<<endl;
        print_tree(raw_tree);  cout<<endl;
        print_tree(after_tree);  cout<<endl;
    }
}

void
TestTree::test_delete(int deque_size)
{
    std::deque<uint64_t> num_deque = generateRandomNumbers(deque_size);
    int mid_num = deque_size /2;
    // checkRandomDeque(num_deque);

    tree<uint64_t> init_tree = tree<uint64_t>::Tip();
    for(uint64_t num : num_deque){
        init_tree = tree_after::inserttree(num, std::move(init_tree));
    }
    // print_tree(init_tree);

    auto copy_start = std::chrono::high_resolution_clock::now();
        auto raw_tree = tree_raw::deltree(num_deque[mid_num], init_tree);
    auto copy_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
    // 将 duration 转换为秒  
    double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** Raw time: " << copy_seconds << " s "<<endl;

    auto addr_start = std::chrono::high_resolution_clock::now();
        auto after_tree = tree_after::deltree(num_deque[mid_num], init_tree);
    auto addr_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
    // 将 duration 转换为秒  
    double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** After time: " << addr_seconds << " s "<<endl;    


    if(theConfig.get_data() == 0){
        print_tree(init_tree);  cout<<endl;
        print_tree(raw_tree);  cout<<endl;
        print_tree(after_tree);  cout<<endl;
    }
}

void
TestTree::test_changeTree(int deque_size)
{
    std::deque<uint64_t> num_deque = generateRandomNumbers(deque_size);
    int mid_num = deque_size /2;
    // checkRandomDeque(num_deque);

    tree<uint64_t> init_tree = tree<uint64_t>::Tip();
    for(uint64_t num : num_deque){
        init_tree = tree_after::inserttree(num, std::move(init_tree));
    }
    // print_tree(init_tree);

    auto copy_start = std::chrono::high_resolution_clock::now();
        auto raw_tree = tree_raw::changetree(num_deque[mid_num], uint64_t(0), init_tree);
    auto copy_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
    // 将 duration 转换为秒  
    double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** Raw time: " << copy_seconds << " s "<<endl;

    auto addr_start = std::chrono::high_resolution_clock::now();
        auto after_tree = tree_after::changetree(num_deque[mid_num], uint64_t(0), init_tree);
    auto addr_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
    double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** After time: " << addr_seconds << " s "<<endl;


    if(theConfig.get_data() == 0){
        print_tree(init_tree);   cout<<endl;
        print_tree(raw_tree);   cout<<endl;
        print_tree(after_tree);   cout<<endl;
    }
}

void
TestTree::test_sortTree(int deque_size)
{
    std::deque<uint64_t> num_deque = generateRandomNumbers(deque_size);
    int mid_num = deque_size /2;
    // checkRandomDeque(num_deque);

    tree<uint64_t> init_tree = tree<uint64_t>::Tip();
    for(uint64_t num : num_deque){
        init_tree = tree_after::inserttree(num, std::move(init_tree));
    }
    // print_tree(init_tree);

    auto copy_start = std::chrono::high_resolution_clock::now();
        std::deque<uint64_t> raw_list = tree_raw::sorttree(init_tree);
    auto copy_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
    // 将 duration 转换为秒  
    double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** Raw time: " << copy_seconds << " s "<<endl;


    auto addr_start = std::chrono::high_resolution_clock::now();
        std::deque<uint64_t> after_list = tree_after::sorttree(init_tree);
    auto addr_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> addr_elapsed = addr_end - addr_start;   
    double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** After time: " << addr_seconds << " s "<<endl;


    if(theConfig.get_data() == 0){
        print_tree(init_tree); cout << endl;
        print_list(raw_list);
        print_list(after_list);
    }
}

void
TestTree::test_addtreeroot(int deque_size)
{
    std::deque<uint64_t> num_deque = generateRandomNumbers(deque_size);
    // checkRandomDeque(num_deque);

    tree<uint64_t> init_tree = tree<uint64_t>::Tip();
    for(size_t i=0; i<num_deque.size()-1; ++i){
        init_tree = tree_after::inserttree(num_deque[i], std::move(init_tree));
    }
    // print_tree(init_tree);
    
    auto copy_start = std::chrono::high_resolution_clock::now();
        auto raw_tree = tree_raw::addtreeroot(num_deque[deque_size-1], init_tree);
    auto copy_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
    // 将 duration 转换为秒  
    double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** Raw time: " << copy_seconds << " s "<<endl;

    auto addr_start = std::chrono::high_resolution_clock::now();
        auto after_tree =  tree_after::addtreeroot(num_deque[deque_size-1], init_tree) ;
    auto addr_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> addr_elapsed = addr_end - addr_start;  
    double addr_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(addr_elapsed).count();    
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** After time: " << addr_seconds << " s "<<endl;


    if(theConfig.get_data() == 0){
        print_tree(init_tree);  cout<<endl;
        print_tree(raw_tree);  cout<<endl;
        print_tree(after_tree);  cout<<endl;
    }
}

void
TestTree::test_tree_func(int deque_size){
    cout<<"searchTree1 "<<endl;
    test_searchTree1(deque_size);  cout<<endl;
    cout<<"searchTree2 "<<endl;
    test_searchTree2(deque_size);  cout<<endl;
    cout<<"searchTree3 "<<endl;
    test_searchTree3(deque_size);  cout<<endl;

    cout<<"insert "<<endl;
    test_insertTree(deque_size);  cout<<endl;

    // cout<<"rightest "<<endl;
    // test_rightest(deque_size);  cout<<endl;
    // cout<<"rightestleft "<<endl;
    // test_rightestleft(deque_size);  cout<<endl;

    cout<<"delroot "<<endl;
    test_delroot(deque_size);  cout<<endl;

    cout<<"delete "<<endl;
    test_delete(deque_size);  cout<<endl;

    cout<<"change "<<endl;
    test_changeTree(deque_size);  cout<<endl;

    cout<<"tolist "<<endl;
    test_transtolist(deque_size);  cout<<endl;

    cout<<"sorttree "<<endl;
    test_sortTree(deque_size);  cout<<endl;
}

void
TestTree::test_copy_move(int deque_size)
{
    //测试move功能没有问题
    std::deque<uint64_t> num_deque = generateRandomNumbers(deque_size);
    // checkRandomDeque(num_deque);

    tree<uint64_t> init_tree = tree<uint64_t>::Tip();
    for(uint64_t num : num_deque){
        init_tree = tree_after::inserttree(num, init_tree);
    }
    // print_tree(init_tree);  cout<<endl;

    tree<uint64_t> copy_tree;
    auto copy_start = std::chrono::high_resolution_clock::now();
        copy_tree = init_tree;
        // tree<uint64_t> copy_left = init_tree.as_Node().p1();
        // tree<uint64_t> copy_two = receive_tree(init_tree);
    auto copy_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
    // 将 duration 转换为秒  
    double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** Raw time: " << copy_seconds << " s "<<endl;

    tree<uint64_t> hand_tree;
    auto hand_start = std::chrono::high_resolution_clock::now();
        hand_tree = std::move(init_tree);
        // tree<uint64_t> hand_left = std::move(*hand_tree.as_Node().p1_);
        // tree<uint64_t> hand_two = receive_tree(std::move(hand_tree));
    auto hand_end = std::chrono::high_resolution_clock::now();  
    std::chrono::duration<double> hand_elapsed = hand_end - hand_start;  
    // 将 duration 转换为秒  
    double hand_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(hand_elapsed).count();  
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数 
    std::cout << "*** move time: " << hand_seconds << " s "<<endl;

    if(theConfig.get_data() == 0){
        print_tree(init_tree);   cout<<endl;
        print_tree(copy_tree);   cout<<endl;
        print_tree(hand_tree);   cout<<endl;
    }
}


