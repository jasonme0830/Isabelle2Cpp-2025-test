#include "call.hpp"
#include "gen_code/num_func.hpp"

void 
TestNum::test_TwoFib(const std::deque<int> &deque_size)
{
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数
    static std::map<std::tuple<std::uint64_t>, std::uint64_t> cache;

    for(int num : deque_size){
        std::uint64_t n = uint64_t(num);
        cout << endl;
        cout << "num: " << num << endl;

        auto copy_start = std::chrono::high_resolution_clock::now();
            auto res_copy = num_raw::two_fib(n);
        auto copy_end = std::chrono::high_resolution_clock::now();  
        std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
        double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
        
        auto recu_start = std::chrono::high_resolution_clock::now();
            auto res_recu =  num_after::two_fib(n) ;
        auto recu_end = std::chrono::high_resolution_clock::now();  
        std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
        double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count(); 
        
        std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;
        std::cout << "*** recu time: " << recu_seconds << " s "<<endl;
        cache.clear();

        if(theConfig.get_data() == 0){
            cout << "res: " << res_copy << " " << res_recu << endl;
        }
    }
}
void 
TestNum::test_ThreeFib(const std::deque<int> &deque_size)
{
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数
    static std::map<std::tuple<std::uint64_t>, std::uint64_t> cache;

    for(int num : deque_size){
        std::uint64_t n = uint64_t(num);
        cout << endl;
        cout << "num: " << num << endl;

        auto copy_start = std::chrono::high_resolution_clock::now();
            auto res_copy = num_raw::three_fib(n);
        auto copy_end = std::chrono::high_resolution_clock::now();  
        std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
        double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
        
        auto recu_start = std::chrono::high_resolution_clock::now();
            auto res_recu =  num_after::three_fib(n) ;
        auto recu_end = std::chrono::high_resolution_clock::now();  
        std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
        double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count(); 
        
        std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;
        std::cout << "*** recu time: " << recu_seconds << " s "<<endl;
        cache.clear();

        if(theConfig.get_data() == 0){
            // cout << "res: " << res_copy << " " << res_recu << endl;
        }
    }
}
void 
TestNum::test_FourFib(const std::deque<int> &deque_size)
{
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数
    static std::map<std::tuple<std::uint64_t>, std::uint64_t> cache;

    for(int num : deque_size){
        std::uint64_t n = uint64_t(num);
        cout << endl;
        cout << "num: " << num << endl;

        auto copy_start = std::chrono::high_resolution_clock::now();
            auto res_copy = num_raw::four_fib(n);
        auto copy_end = std::chrono::high_resolution_clock::now();  
        std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
        double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
        
        auto recu_start = std::chrono::high_resolution_clock::now();
            auto res_recu =  num_after::four_fib(n) ;
        auto recu_end = std::chrono::high_resolution_clock::now();  
        std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
        double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count(); 
        
        // std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;
        std::cout << "*** recu time: " << recu_seconds << " s "<<endl;
        cache.clear();

        if(theConfig.get_data() == 0){
            // cout << "res: " << res_copy << " " << res_recu << endl;
        }
    }
}
void 
TestNum::test_Jacobsthal(const std::deque<int> &deque_size)
{
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数
    static std::map<std::tuple<std::uint64_t>, std::uint64_t> cache;

    for(int num : deque_size){
        std::uint64_t n = uint64_t(num);
        cout << endl;
        cout << "num: " << num << endl;

        auto copy_start = std::chrono::high_resolution_clock::now();
            auto res_copy = num_raw::Jacobsthal(n);
        auto copy_end = std::chrono::high_resolution_clock::now();  
        std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
        double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
        
        auto recu_start = std::chrono::high_resolution_clock::now();
            auto res_recu =  num_after::Jacobsthal(n) ;
        auto recu_end = std::chrono::high_resolution_clock::now();  
        std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
        double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count(); 
        
        std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;
        std::cout << "*** recu time: " << recu_seconds << " s "<<endl;
        cache.clear();

        if(theConfig.get_data() == 0){
            cout << "res: " << res_copy << " " << res_recu << endl;
        }
    }
}
void 
TestNum::test_Narayana(const std::deque<int> &deque_size)
{
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数
    static std::map<std::tuple<std::uint64_t>, std::uint64_t> cache;

    for(int num : deque_size){
        std::uint64_t n = uint64_t(num);
        cout << endl;
        cout << "num: " << num << endl;

        auto copy_start = std::chrono::high_resolution_clock::now();
            auto res_copy = num_raw::Narayana(n);
        auto copy_end = std::chrono::high_resolution_clock::now();  
        std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
        double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
        
        auto recu_start = std::chrono::high_resolution_clock::now();
            auto res_recu =  num_after::Narayana(n) ;
        auto recu_end = std::chrono::high_resolution_clock::now();  
        std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
        double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count(); 
        
        std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;
        std::cout << "*** recu time: " << recu_seconds << " s "<<endl;
        cache.clear();

        if(theConfig.get_data() == 0){
            cout << "res: " << res_copy << " " << res_recu << endl;
        }
    }
}
void 
TestNum::test_Leonardo(const std::deque<int> &deque_size)
{
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数
    static std::map<std::tuple<std::uint64_t>, std::uint64_t> cache;

    for(int num : deque_size){
        std::uint64_t n = uint64_t(num);
        cout << endl;
        cout << "num: " << num << endl;

        auto copy_start = std::chrono::high_resolution_clock::now();
            auto res_copy = num_raw::Leonardo(n);
        auto copy_end = std::chrono::high_resolution_clock::now();  
        std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
        double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
        
        auto recu_start = std::chrono::high_resolution_clock::now();
            auto res_recu =  num_after::Leonardo(n) ;
        auto recu_end = std::chrono::high_resolution_clock::now();  
        std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
        double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count(); 
        
        std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;
        std::cout << "*** recu time: " << recu_seconds << " s "<<endl;
        cache.clear();

        if(theConfig.get_data() == 0){
            cout << "res: " << res_copy << " " << res_recu << endl;
        }
    }
}
void 
TestNum::test_Padua(const std::deque<int> &deque_size)
{
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数
    static std::map<std::tuple<std::uint64_t>, std::uint64_t> cache;

    for(int num : deque_size){
        std::uint64_t n = uint64_t(num);
        cout << endl;
        cout << "num: " << num << endl;

        auto copy_start = std::chrono::high_resolution_clock::now();
            auto res_copy = num_raw::Padua(n);
        auto copy_end = std::chrono::high_resolution_clock::now();  
        std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
        double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
        
        auto recu_start = std::chrono::high_resolution_clock::now();
            auto res_recu =  num_after::Padua(n) ;
        auto recu_end = std::chrono::high_resolution_clock::now();  
        std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
        double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count(); 
        
        std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;
        std::cout << "*** recu time: " << recu_seconds << " s "<<endl;
        cache.clear();

        if(theConfig.get_data() == 0){
            cout << "res: " << res_copy << " " << res_recu << endl;
        }
    }
}
void 
TestNum::test_Pell(const std::deque<int> &deque_size)
{
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数
    static std::map<std::tuple<std::uint64_t>, std::uint64_t> cache;

    for(int num : deque_size){
        std::uint64_t n = uint64_t(num);
        cout << endl;
        cout << "num: " << num << endl;

        auto copy_start = std::chrono::high_resolution_clock::now();
            auto res_copy = num_raw::Pell(n);
        auto copy_end = std::chrono::high_resolution_clock::now();  
        std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
        double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
        
        auto recu_start = std::chrono::high_resolution_clock::now();
            auto res_recu =  num_after::Pell(n) ;
        auto recu_end = std::chrono::high_resolution_clock::now();  
        std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
        double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count(); 
        
        std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;
        std::cout << "*** recu time: " << recu_seconds << " s "<<endl;
        cache.clear();

        if(theConfig.get_data() == 0){
            cout << "res: " << res_copy << " " << res_recu << endl;
        }
    }
}
void 
TestNum::test_Lucas(const std::deque<int> &deque_size)
{
    // 设置输出流以固定小数点形式显示，并设置精度为所需的小数位数  
    std::cout << std::fixed << std::setprecision(float_size); // 例如，设置为n位小数
    static std::map<std::tuple<std::uint64_t>, std::uint64_t> cache;

    for(int num : deque_size){
        std::uint64_t n = uint64_t(num);
        cout << endl;
        cout << "num: " << num << endl;

        auto copy_start = std::chrono::high_resolution_clock::now();
            auto res_copy = num_raw::Lucas(n);
        auto copy_end = std::chrono::high_resolution_clock::now();  
        std::chrono::duration<double> copy_elapsed = copy_end - copy_start;  
        double copy_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(copy_elapsed).count();  
        
        auto recu_start = std::chrono::high_resolution_clock::now();
            auto res_recu =  num_after::Lucas(n) ;
        auto recu_end = std::chrono::high_resolution_clock::now();  
        std::chrono::duration<double> recu_elapsed = recu_end - recu_start;  
        double recu_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(recu_elapsed).count(); 
        
        std::cout << "*** Copy time: " << copy_seconds << " s "<<endl;
        std::cout << "*** recu time: " << recu_seconds << " s "<<endl;
        cache.clear();

        if(theConfig.get_data() == 0){
            cout << "res: " << res_copy << " " << res_recu << endl;
        }
    }
}
void 
TestNum::test_nineFib(int size)
{
    std::deque<int> nums =std::deque<int>(size);
    cout << "two_fib:" << endl;
    test_TwoFib(nums);
    cout << "three_fib: " << endl;
    test_ThreeFib(nums);
    cout << "four_fib: " << endl;
    test_FourFib(nums);
    cout << "Jacobsthal: " << endl;
    cout << "Narayana: " << endl;
    cout << "Leonardo: " << endl;
    cout << "Padua: " << endl;
    cout << "Pell: " << endl;
    cout << "Lucas: " << endl;
    cout << endl << endl;;
}

