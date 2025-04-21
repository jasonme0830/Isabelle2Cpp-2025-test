#include "datatype.hpp"

namespace tree_raw{

    template<typename T1>
    std::deque<T1> Merge(std::deque<T1> arg1, std::deque<T1> arg2) {
        // Merge [] xs=xs
        if (arg1.empty()) {
            auto xs = std::move(arg2);
            return xs;
        }
    
        // Merge xs [] = xs
        if (arg2.empty()) {
            auto xs = std::move(arg1);
            return xs;
        }
    
        // Merge (x#xs)(y#ys) = (if x\<le>y then (x#(Merge xs (y#ys)) )else y # (Merge (x#xs)ys))
        auto x = arg1.front();
        arg1.erase(arg1.begin(), arg1.begin() + 1);
        auto xs = std::move(arg1);
        auto y = arg2.front();
        arg2.erase(arg2.begin(), arg2.begin() + 1);
        auto ys = std::move(arg2);
        std::deque<T1> temp0;
        if (x <= y) {
            auto temp1 = std::move(ys);
            temp1.push_front(std::move(y));
            auto temp2 = Merge(std::move(xs), std::move(temp1));
            temp2.push_front(std::move(x));
            temp0 = std::move(temp2);
        } else {
            auto temp3 = std::move(xs);
            temp3.push_front(std::move(x));
            auto temp4 = Merge(std::move(temp3), std::move(ys));
            temp4.push_front(std::move(y));
            temp0 = std::move(temp4);
        }
        return temp0;
    }
    
    template<typename T1>
    std::deque<T1> MergeSort(std::deque<T1> arg1) {
        // MergeSort [] = []
        if (arg1.empty()) {
            return std::deque<T1>();
        }
    
        // MergeSort (Cons a []) = [a]
        if (arg1.size() == 1) {
            auto a = arg1.front();
            return std::deque<T1>{std::move(a)};
        }
    
        // MergeSort xs = Merge (MergeSort(take ((size xs) div 2) xs))  (MergeSort(drop ((size xs) div 2) xs))
        auto xs = std::move(arg1);
        auto temp1 = xs;
        auto temp0 = MergeSort(std::deque<T1>(xs.begin(), xs.begin() + size(std::move(temp1)) / 2));
        auto temp3 = xs;
        auto temp4 = size(std::move(temp3)) / 2;
        auto temp5 = std::move(xs);
        temp5.erase(temp5.begin(), std::next(temp5.begin(), temp4));
        auto temp2 = MergeSort(std::move(temp5));
        return Merge(std::move(temp0), std::move(temp2));
    }
    
}


namespace tree_after{

template<typename T1>
std::deque<T1> Merge(std::deque<T1> arg1, std::deque<T1> arg2) {
    // Merge [] xs=xs
    if (arg1.empty()) {
        auto xs = std::move(arg2);
        return xs;
    }

    // Merge xs [] = xs
    if (arg2.empty()) {
        auto xs = std::move(arg1);
        return xs;
    }

    // Merge (x#xs)(y#ys) = (if x\<le>y then (x#(Merge xs (y#ys)) )else y # (Merge (x#xs)ys))
    auto x = arg1.front();
    arg1.erase(arg1.begin(), arg1.begin() + 1);
    auto xs = std::move(arg1);
    auto y = arg2.front();
    arg2.erase(arg2.begin(), arg2.begin() + 1);
    auto ys = std::move(arg2);
    std::deque<T1> temp0;
    if (x <= y) {
        auto temp1 = std::move(ys);
        temp1.push_front(std::move(y));
        auto temp2 = Merge(std::move(xs), std::move(temp1));
        temp2.push_front(std::move(x));
        temp0 = std::move(temp2);
    } else {
        auto temp3 = std::move(xs);
        temp3.push_front(std::move(x));
        auto temp4 = Merge(std::move(temp3), std::move(ys));
        temp4.push_front(std::move(y));
        temp0 = std::move(temp4);
    }
    return temp0;
}

template<typename T1>
std::deque<T1> MergeSort(std::deque<T1> arg1) {
    // MergeSort [] = []
    if (arg1.empty()) {
        return std::deque<T1>();
    }

    // MergeSort (Cons a []) = [a]
    if (arg1.size() == 1) {
        auto a = arg1.front();
        return std::deque<T1>{std::move(a)};
    }

    // MergeSort xs = Merge (MergeSort(take ((size xs) div 2) xs))  (MergeSort(drop ((size xs) div 2) xs))
    auto xs = std::move(arg1);
    auto temp1 = xs;
    auto temp0 = MergeSort(std::deque<T1>(xs.begin(), xs.begin() + size(std::move(temp1)) / 2));
    auto temp3 = xs;
    auto temp4 = size(std::move(temp3)) / 2;
    auto temp5 = std::move(xs);
    temp5.erase(temp5.begin(), std::next(temp5.begin(), temp4));
    auto temp2 = MergeSort(std::move(temp5));
    return Merge(std::move(temp0), std::move(temp2));
}


}

