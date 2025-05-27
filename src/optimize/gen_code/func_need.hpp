#include "datatype.hpp"

namespace tree_raw{

template<typename T1>
std::list<T1> Merge(const std::list<T1> &arg1, const std::list<T1> &arg2) {
    // Merge [] xs=xs
    if (arg1.empty()) {
        auto xs = arg2;
        return xs;
    }

    // Merge xs [] = xs
    if (arg2.empty()) {
        auto xs = arg1;
        return xs;
    }

    // Merge (x#xs)(y#ys) = (if x\<le>y then (x#(Merge xs (y#ys)) )else y # (Merge (x#xs)ys))
    auto x = arg1.front();
    auto xs = std::list<T1>(std::next(arg1.begin()), arg1.end());
    auto y = arg2.front();
    auto ys = std::list<T1>(std::next(arg2.begin()), arg2.end());
    std::list<T1> temp2;
    if (x <= y) {
        auto temp4 = ys;
        temp4.push_front(y);
        auto temp3 = temp4;
        auto temp5 = Merge(xs, temp3);
        temp5.push_front(x);
        temp2 = temp5;
    } else {
        auto temp7 = xs;
        temp7.push_front(x);
        auto temp6 = temp7;
        auto temp8 = Merge(temp6, ys);
        temp8.push_front(y);
        temp2 = temp8;
    }
    return temp2;
}

template<typename T1>
std::list<T1> MergeSort(const std::list<T1> &arg1) {
    // MergeSort [] = []
    if (arg1.empty()) {
        return std::list<T1>();
    }

    // MergeSort (Cons a []) = [a]
    if (!arg1.empty()) {
        if (std::list<T1>(std::next(arg1.begin()), arg1.end()).empty()) {
            auto a = arg1.front();
            return std::list<T1>{a};
        }
    }

    // MergeSort xs = Merge (MergeSort(take ((size xs) div 2) xs))  (MergeSort(drop ((size xs) div 2) xs))
    auto xs = arg1;
    auto temp0 = MergeSort(std::list<T1>(xs.begin(), std::next(xs.begin(), size(xs) / 2)));
    auto temp3 = MergeSort(std::list<T1>(std::next(xs.begin(), size(xs) / 2), xs.end()));
    return Merge(temp0, temp3);
}
  
}


namespace tree_after{

template<typename T1>
std::list<T1> Merge(std::list<T1> arg1, std::list<T1> arg2) {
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
    arg1.erase(arg1.begin(), std::next(arg1.begin(), 1));
    auto xs = std::move(arg1);
    auto y = arg2.front();
    arg2.erase(arg2.begin(), std::next(arg2.begin(), 1));
    auto ys = std::move(arg2);
    std::list<T1> temp2;
    if (x <= y) {
        auto temp4 = std::move(ys);
        temp4.push_front(y);
        auto temp3 = std::move(temp4);
        auto temp5 = Merge(std::move(xs), std::move(temp3));
        temp5.push_front(x);
        temp2 = std::move(temp5);
    } else {
        auto temp7 = std::move(xs);
        temp7.push_front(x);
        auto temp6 = std::move(temp7);
        auto temp8 = Merge(std::move(temp6), std::move(ys));
        temp8.push_front(y);
        temp2 = std::move(temp8);
    }
    return temp2;
}

template<typename T1>
std::list<T1> MergeSort(std::list<T1> arg1) {
    // MergeSort [] = []
    if (arg1.empty()) {
        return std::list<T1>();
    }

    // MergeSort (Cons a []) = [a]
    if (arg1.size() == 1) {
        auto a = arg1.front();
        return std::list<T1>{a};
    }

    // MergeSort xs = Merge (MergeSort(take ((size xs) div 2) xs))  (MergeSort(drop ((size xs) div 2) xs))
    auto xs = std::move(arg1);
    auto temp0 = MergeSort(std::list<T1>(xs.begin(), std::next(xs.begin(), size(xs) / 2)));
    auto temp6 = size(xs) / 2;
    auto temp7 = std::move(xs);
    temp7.erase(temp7.begin(), std::next(temp7.begin(), temp6));
    auto temp3 = MergeSort(std::move(temp7));
    return Merge(temp0, temp3);
}


}

