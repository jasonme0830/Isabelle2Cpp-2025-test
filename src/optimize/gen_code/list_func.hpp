#pragma once
#include "datatype.hpp"



namespace list_raw{

template<typename T1>
std::list<T1> AddListHead(T1 arg1, std::list<T1> arg2) {
    // AddListHead a xs =a # xs
    auto a = arg1;
    auto xs = arg2;
    auto temp0 = xs;
    temp0.push_front(a);
    return temp0;
}

template<typename T1>
std::list<T1> AddListTail(T1 arg1, std::list<T1> arg2) {
    // AddListTail a [] =Cons a []
    if (arg2.empty()) {
        auto a = arg1;
        auto temp0 = std::list<T1>();
        temp0.push_front(a);
        return temp0;
    }

    // AddListTail a (x#xs) = x # (AddListTail a xs )
    auto a = arg1;
    auto x = arg2.front();
    auto xs = std::list<T1>(std::next(arg2.begin()), arg2.end());
    auto temp0 = AddListTail(a, xs);
    temp0.push_front(x);
    return temp0;
}

template<typename T1>
std::list<T1> AddListI(std::uint64_t arg1, T1 arg2, std::list<T1> arg3) {
    // AddListI i a [] = Cons a []
    if (arg3.empty()) {
        auto a = arg2;
        auto temp0 = std::list<T1>();
        temp0.push_front(a);
        return temp0;
    }

    // AddListI 0 a (x#xs) = AddListHead a (x#xs)
    if (arg1 == 0) {
        if (!arg3.empty()) {
            auto a = arg2;
            auto x = arg3.front();
            auto xs = std::list<T1>(std::next(arg3.begin()), arg3.end());
            auto temp0 = xs;
            temp0.push_front(x);
            return AddListHead(a, temp0);
        }
    }

    // AddListI (Suc i) a (x#xs) = x # (AddListI i a xs)
    auto i = arg1 - 1;
    auto a = arg2;
    auto x = arg3.front();
    auto xs = std::list<T1>(std::next(arg3.begin()), arg3.end());
    auto temp0 = AddListI(i, a, xs);
    temp0.push_front(x);
    return temp0;
}

template<typename T1>
std::list<T1> DelListHead(std::list<T1> arg1) {
    // DelListHead (x#xs) = xs
    if (!arg1.empty()) {
        auto xs = std::list<T1>(std::next(arg1.begin()), arg1.end());
        return xs;
    }

    // DelListHead [] = []
    return std::list<T1>();
}

template<typename T1>
std::list<T1> DelListTail(std::list<T1> arg1) {
    // DelListTail [] = []
    if (arg1.empty()) {
        return std::list<T1>();
    }

    // DelListTail (Cons a []) = []
    if (!arg1.empty()) {
        if (std::list<T1>(std::next(arg1.begin()), arg1.end()).empty()) {
            return std::list<T1>();
        }
    }

    // DelListTail (x#xs) =  Cons x (DelListTail xs)
    auto x = arg1.front();
    auto xs = std::list<T1>(std::next(arg1.begin()), arg1.end());
    auto temp0 = DelListTail(xs);
    temp0.push_front(x);
    return temp0;
}

template<typename T1>
std::list<T1> DelListI(std::uint64_t arg1, std::list<T1> arg2) {
    // DelListI i [] = []
    if (arg2.empty()) {
        return std::list<T1>();
    }

    // DelListI i (Cons a []) = []
    if (!arg2.empty()) {
        if (std::list<T1>(std::next(arg2.begin()), arg2.end()).empty()) {
            return std::list<T1>();
        }
    }

    // DelListI 0 (x#xs) = DelListHead (x#xs)
    if (arg1 == 0) {
        if (!arg2.empty()) {
            auto x = arg2.front();
            auto xs = std::list<T1>(std::next(arg2.begin()), arg2.end());
            auto temp0 = xs;
            temp0.push_front(x);
            return DelListHead(temp0);
        }
    }

    // DelListI (Suc i) (x#xs) = x # (DelListI i xs)
    auto i = arg1 - 1;
    auto x = arg2.front();
    auto xs = std::list<T1>(std::next(arg2.begin()), arg2.end());
    auto temp0 = DelListI(i, xs);
    temp0.push_front(x);
    return temp0;
}

template<typename T1>
bool SearchList(T1 arg1, std::list<T1> arg2) {
    // SearchList a [] = False
    if (arg2.empty()) {
        return false;
    }

    // SearchList a (x#xs) = (if a=x then True else (SearchList a xs))
    auto a = arg1;
    auto x = arg2.front();
    auto xs = std::list<T1>(std::next(arg2.begin()), arg2.end());
    bool temp2;
    if (a == x) {
        temp2 = true;
    } else {
        temp2 = SearchList(a, xs);
    }
    return temp2;
}

template<typename T1>
std::list<T1> ModifyValue(T1 arg1, T1 arg2, std::list<T1> arg3) {
    // ModifyValue a b [] = []
    if (arg3.empty()) {
        return std::list<T1>();
    }

    // ModifyValue a b (x#xs) = (if x=a then b#(ModifyValue a b xs) else x#(ModifyValue a b xs))
    auto a = arg1;
    auto b = arg2;
    auto x = arg3.front();
    auto xs = std::list<T1>(std::next(arg3.begin()), arg3.end());
    std::list<T1> temp2;
    if (x == a) {
        auto temp3 = ModifyValue(a, b, xs);
        temp3.push_front(b);
        temp2 = temp3;
    } else {
        auto temp4 = ModifyValue(a, b, xs);
        temp4.push_front(x);
        temp2 = temp4;
    }
    return temp2;
}

template<typename T1>
std::list<T1> ModifyIndex(std::uint64_t arg1, T1 arg2, std::list<T1> arg3) {
    // ModifyIndex n b [] = []
    if (arg3.empty()) {
        return std::list<T1>();
    }

    // ModifyIndex 0 b (x#xs) =(b#xs)
    if (arg1 == 0) {
        if (!arg3.empty()) {
            auto b = arg2;
            auto xs = std::list<T1>(std::next(arg3.begin()), arg3.end());
            auto temp0 = xs;
            temp0.push_front(b);
            return temp0;
        }
    }

    // ModifyIndex (Suc n) b (x#xs) = (x#(ModifyIndex n b xs))
    auto n = arg1 - 1;
    auto b = arg2;
    auto x = arg3.front();
    auto xs = std::list<T1>(std::next(arg3.begin()), arg3.end());
    auto temp0 = ModifyIndex(n, b, xs);
    temp0.push_front(x);
    return temp0;
}

template<typename T1>
std::list<T1> ffilter(std::function<bool(T1 )> arg1, std::list<T1> arg2) {
    // ffilter f [] = []
    if (arg2.empty()) {
        return std::list<T1>();
    }

    // ffilter f(x#xs) = (if (f x) then (x#(ffilter f xs))else(ffilter f xs ))
    auto f = arg1;
    auto x = arg2.front();
    auto xs = std::list<T1>(std::next(arg2.begin()), arg2.end());
    std::list<T1> temp0;
    if (f(x)) {
        auto temp1 = ffilter(f, xs);
        temp1.push_front(x);
        temp0 = temp1;
    } else {
        temp0 = ffilter(f, xs);
    }
    return temp0;
}

template<typename T1>
std::list<T1> app(std::list<T1> arg1, std::list<T1> arg2) {
    // app Nil as =as
    if (arg1.empty()) {
        auto as = arg2;
        return as;
    }

    // app(Cons a as )bs= Cons a (app as bs)
    auto a = arg1.front();
    auto as = std::list<T1>(std::next(arg1.begin()), arg1.end());
    auto bs = arg2;
    auto temp0 = app(as, bs);
    temp0.push_front(a);
    return temp0;
}

template<typename T1>
std::list<T1> Reverse(std::list<T1> arg1) {
    // Reverse Nil =Nil
    if (arg1.empty()) {
        return std::list<T1>();
    }

    // Reverse (Cons a as) = app(Reverse as)(Cons a Nil)
    auto a = arg1.front();
    auto as = std::list<T1>(std::next(arg1.begin()), arg1.end());
    auto temp0 = std::list<T1>();
    temp0.push_front(a);
    return app(Reverse(as), temp0);
}

template<typename T1>
std::list<T1> Reverse2(std::list<T1> arg1) {
    // Reverse2 [] = []
    if (arg1.empty()) {
        return std::list<T1>();
    }

    // Reverse2 (Cons a []) =Cons a []
    if (!arg1.empty()) {
        if (std::list<T1>(std::next(arg1.begin()), arg1.end()).empty()) {
            auto a = arg1.front();
            auto temp0 = std::list<T1>();
            temp0.push_front(a);
            return temp0;
        }
    }

    // Reverse2 (x#xs) = ( Reverse2 xs)@ (Cons x Nil)
    auto x = arg1.front();
    auto xs = std::list<T1>(std::next(arg1.begin()), arg1.end());
    auto temp0 = std::list<T1>();
    temp0.push_front(x);
    auto temp1 = Reverse2(xs);
    auto temp2 = temp0;
    temp1.splice(temp1.end(), temp2);
    return temp1;
}

template<typename T1>
std::list<T1> Insert(T1 arg1, std::list<T1> arg2) {
    // Insert a [] =Cons a []
    if (arg2.empty()) {
        auto a = arg1;
        auto temp0 = std::list<T1>();
        temp0.push_front(a);
        return temp0;
    }

    // Insert a (x#xs) =(if a \<le> x then a#x#xs else x#(Insert a xs))
    auto a = arg1;
    auto x = arg2.front();
    auto xs = std::list<T1>(std::next(arg2.begin()), arg2.end());
    std::list<T1> temp2;
    if (a <= x) {
        auto temp3 = xs;
        temp3.push_front(x);
        auto temp4 = temp3;
        temp4.push_front(a);
        temp2 = temp4;
    } else {
        auto temp5 = Insert(a, xs);
        temp5.push_front(x);
        temp2 = temp5;
    }
    return temp2;
}

template<typename T1>
std::list<T1> InsertSortPart(std::list<T1> arg1, std::list<T1> arg2) {
    // InsertSortPart [] ys=ys
    if (arg1.empty()) {
        auto ys = arg2;
        return ys;
    }

    // InsertSortPart (x#xs) ys=InsertSortPart xs (Insert x ys)
    auto x = arg1.front();
    auto xs = std::list<T1>(std::next(arg1.begin()), arg1.end());
    auto ys = arg2;
    return InsertSortPart(xs, Insert(x, ys));
}

template<typename T1>
std::list<T1> InsertSort(std::list<T1> arg1) {
    // InsertSort xs = InsertSortPart xs Nil
    auto xs = arg1;
    return InsertSortPart(xs, std::list<T1>());
}

template<typename T1>
std::list<T1> Merge(std::list<T1> arg1, std::list<T1> arg2) {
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
        auto temp3 = ys;
        temp3.push_front(y);
        auto temp4 = Merge(xs, temp3);
        temp4.push_front(x);
        temp2 = temp4;
    } else {
        auto temp5 = xs;
        temp5.push_front(x);
        auto temp6 = Merge(temp5, ys);
        temp6.push_front(y);
        temp2 = temp6;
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
    if (!arg1.empty()) {
        if (std::list<T1>(std::next(arg1.begin()), arg1.end()).empty()) {
            auto a = arg1.front();
            return std::list<T1>{a};
        }
    }

    // MergeSort xs = Merge (MergeSort(take ((size xs) div 2) xs))  (MergeSort(drop ((size xs) div 2) xs))
    auto xs = arg1;
    return Merge(MergeSort(std::list<T1>(xs.begin(), std::next(xs.begin(), size(xs) / 2))), MergeSort(std::list<T1>(std::next(xs.begin(), size(xs) / 2), xs.end())));
}

std::optional<std::uint64_t> bs(std::uint64_t arg1, std::list<std::uint64_t> arg2) {
    // bs x [] = None
    if (arg2.empty()) {
        return std::optional<std::uint64_t>();
    }

    // bs x [y] = If (x = y) (Some 0) None
    if (arg2.size() == 1) {
        auto x = arg1;
        auto y = *std::next(arg2.begin(), 0);
        std::optional<std::uint64_t> temp2;
        if (x == y) {
            temp2 = std::make_optional<std::uint64_t>(0);
        } else {
            temp2 = std::optional<std::uint64_t>();
        }
        return temp2;
    }

    // bs x ys = (let m = (length ys) div 2 in ...
    auto x = arg1;
    auto ys = arg2;
    auto temp0 = ys.size() / 2;
    auto m = temp0;
    auto temp4 = ys;
    auto temp3 = *std::next(temp4.begin(), m);
    auto y = temp3;
    std::optional<std::uint64_t> temp7;
    if (y == x) {
        temp7 = std::make_optional<std::uint64_t>(m);
    } else {
        std::optional<std::uint64_t> temp10;
        if (y < x) {
            auto temp11 = ([&] {
                auto temp14 = bs(x, std::list<std::uint64_t>(std::next(ys.begin(), m + 1), ys.end()));

                // Some n \<Rightarrow> Some (m + n + 1)
                if (temp14.has_value()) {
                    auto n = temp14.value();
                    return std::make_optional<std::uint64_t>((m + n) + 1);
                }

                // None \<Rightarrow> None
                return std::optional<std::uint64_t>();
            })();
            temp10 = temp11;
        } else {
            temp10 = bs(x, std::list<std::uint64_t>(ys.begin(), std::next(ys.begin(), m)));
        }
        temp7 = temp10;
    }
    return temp7;
}

}

namespace list_after{

template<typename T1>
std::list<T1> AddListHead(const T1 &arg1, std::list<T1> arg2) {
    // AddListHead a xs =a # xs
    auto a = arg1;
    auto xs = std::move(arg2);
    auto temp0 = std::move(xs);
    temp0.push_front(a);
    return temp0;
}

template<typename T1>
std::list<T1> AddListTail(const T1 &arg1, std::list<T1> arg2) {
    // AddListTail a [] =Cons a []
    if (arg2.empty()) {
        auto a = arg1;
        auto temp0 = std::list<T1>();
        temp0.push_front(a);
        return temp0;
    }

    // AddListTail a (x#xs) = x # (AddListTail a xs )
    auto a = arg1;
    auto x = arg2.front();
    arg2.erase(arg2.begin(), std::next(arg2.begin(), 1));
    auto xs = std::move(arg2);
    auto temp0 = AddListTail(a, std::move(xs));
    temp0.push_front(x);
    return temp0;
}

template<typename T1>
std::list<T1> AddListI(const std::uint64_t &arg1, const T1 &arg2, std::list<T1> arg3) {
    // AddListI i a [] = Cons a []
    if (arg3.empty()) {
        auto a = arg2;
        auto temp0 = std::list<T1>();
        temp0.push_front(a);
        return temp0;
    }

    // AddListI 0 a (x#xs) = AddListHead a (x#xs)
    if (arg1 == 0) {
        if (arg3.size() >= 1) {
            auto a = arg2;
            auto x = arg3.front();
            arg3.erase(arg3.begin(), std::next(arg3.begin(), 1));
            auto xs = std::move(arg3);
            auto temp1 = std::move(xs);
            temp1.push_front(x);
            auto temp0 = std::move(temp1);
            return AddListHead(a, std::move(temp0));
        }
    }

    // AddListI (Suc i) a (x#xs) = x # (AddListI i a xs)
    auto i = arg1 - 1;
    auto a = arg2;
    auto x = arg3.front();
    arg3.erase(arg3.begin(), std::next(arg3.begin(), 1));
    auto xs = std::move(arg3);
    auto temp0 = AddListI(i, a, std::move(xs));
    temp0.push_front(x);
    return temp0;
}

template<typename T1>
std::list<T1> DelListHead(std::list<T1> arg1) {
    // DelListHead (x#xs) = xs
    if (arg1.size() >= 1) {
        arg1.erase(arg1.begin(), std::next(arg1.begin(), 1));
        auto xs = std::move(arg1);
        return xs;
    }

    // DelListHead [] = []
    return std::list<T1>();
}

template<typename T1>
std::list<T1> DelListTail(std::list<T1> arg1) {
    // DelListTail [] = []
    if (arg1.empty()) {
        return std::list<T1>();
    }

    // DelListTail (Cons a []) = []
    if (arg1.size() == 1) {
        return std::list<T1>();
    }

    // DelListTail (x#xs) =  Cons x (DelListTail xs)
    auto x = arg1.front();
    arg1.erase(arg1.begin(), std::next(arg1.begin(), 1));
    auto xs = std::move(arg1);
    auto temp0 = DelListTail(std::move(xs));
    temp0.push_front(x);
    return temp0;
}

template<typename T1>
std::list<T1> DelListI(const std::uint64_t &arg1, std::list<T1> arg2) {
    // DelListI i [] = []
    if (arg2.empty()) {
        return std::list<T1>();
    }

    // DelListI i (Cons a []) = []
    if (arg2.size() == 1) {
        return std::list<T1>();
    }

    // DelListI 0 (x#xs) = DelListHead (x#xs)
    if (arg1 == 0) {
        if (arg2.size() >= 1) {
            auto x = arg2.front();
            arg2.erase(arg2.begin(), std::next(arg2.begin(), 1));
            auto xs = std::move(arg2);
            auto temp1 = std::move(xs);
            temp1.push_front(x);
            auto temp0 = std::move(temp1);
            return DelListHead(std::move(temp0));
        }
    }

    // DelListI (Suc i) (x#xs) = x # (DelListI i xs)
    auto i = arg1 - 1;
    auto x = arg2.front();
    arg2.erase(arg2.begin(), std::next(arg2.begin(), 1));
    auto xs = std::move(arg2);
    auto temp0 = DelListI(i, std::move(xs));
    temp0.push_front(x);
    return temp0;
}

template<typename T1>
bool SearchList(const T1 &arg1, std::list<T1> arg2) {
    // SearchList a [] = False
    if (arg2.empty()) {
        return false;
    }

    // SearchList a (x#xs) = (if a=x then True else (SearchList a xs))
    auto a = arg1;
    auto x = arg2.front();
    arg2.erase(arg2.begin(), std::next(arg2.begin(), 1));
    auto xs = std::move(arg2);
    bool temp2;
    if (a == x) {
        temp2 = true;
    } else {
        temp2 = SearchList(a, std::move(xs));
    }
    return temp2;
}

template<typename T1>
std::list<T1> ModifyValue(const T1 &arg1, const T1 &arg2, std::list<T1> arg3) {
    // ModifyValue a b [] = []
    if (arg3.empty()) {
        return std::list<T1>();
    }

    // ModifyValue a b (x#xs) = (if x=a then b#(ModifyValue a b xs) else x#(ModifyValue a b xs))
    auto a = arg1;
    auto b = arg2;
    auto x = arg3.front();
    arg3.erase(arg3.begin(), std::next(arg3.begin(), 1));
    auto xs = std::move(arg3);
    std::list<T1> temp2;
    if (x == a) {
        auto temp3 = ModifyValue(a, b, std::move(xs));
        temp3.push_front(b);
        temp2 = std::move(temp3);
    } else {
        auto temp4 = ModifyValue(a, b, std::move(xs));
        temp4.push_front(x);
        temp2 = std::move(temp4);
    }
    return temp2;
}

template<typename T1>
std::list<T1> ModifyIndex(const std::uint64_t &arg1, const T1 &arg2, std::list<T1> arg3) {
    // ModifyIndex n b [] = []
    if (arg3.empty()) {
        return std::list<T1>();
    }

    // ModifyIndex 0 b (x#xs) =(b#xs)
    if (arg1 == 0) {
        if (arg3.size() >= 1) {
            auto b = arg2;
            arg3.erase(arg3.begin(), std::next(arg3.begin(), 1));
            auto xs = std::move(arg3);
            auto temp0 = std::move(xs);
            temp0.push_front(b);
            return temp0;
        }
    }

    // ModifyIndex (Suc n) b (x#xs) = (x#(ModifyIndex n b xs))
    auto n = arg1 - 1;
    auto b = arg2;
    auto x = arg3.front();
    arg3.erase(arg3.begin(), std::next(arg3.begin(), 1));
    auto xs = std::move(arg3);
    auto temp0 = ModifyIndex(n, b, std::move(xs));
    temp0.push_front(x);
    return temp0;
}

template<typename T1>
std::list<T1> ffilter(const std::function<bool(const T1 &)> &arg1, std::list<T1> arg2) {
    // ffilter f [] = []
    if (arg2.empty()) {
        return std::list<T1>();
    }

    // ffilter f(x#xs) = (if (f x) then (x#(ffilter f xs))else(ffilter f xs ))
    auto f = arg1;
    auto x = arg2.front();
    arg2.erase(arg2.begin(), std::next(arg2.begin(), 1));
    auto xs = std::move(arg2);
    std::list<T1> temp0;
    if (f(x)) {
        auto temp1 = ffilter(f, std::move(xs));
        temp1.push_front(x);
        temp0 = std::move(temp1);
    } else {
        temp0 = ffilter(f, std::move(xs));
    }
    return temp0;
}

template<typename T1>
std::list<T1> app(std::list<T1> arg1, std::list<T1> arg2) {
    // app Nil as =as
    if (arg1.empty()) {
        auto as = std::move(arg2);
        return as;
    }

    // app(Cons a as )bs= Cons a (app as bs)
    auto a = arg1.front();
    arg1.erase(arg1.begin(), std::next(arg1.begin(), 1));
    auto as = std::move(arg1);
    auto bs = std::move(arg2);
    auto temp0 = app(std::move(as), std::move(bs));
    temp0.push_front(a);
    return temp0;
}

template<typename T1>
std::list<T1> Reverse(std::list<T1> arg1) {
    // Reverse Nil =Nil
    if (arg1.empty()) {
        return std::list<T1>();
    }

    // Reverse (Cons a as) = app(Reverse as)(Cons a Nil)
    auto a = arg1.front();
    arg1.erase(arg1.begin(), std::next(arg1.begin(), 1));
    auto as = std::move(arg1);
    auto temp0 = Reverse(std::move(as));
    auto temp2 = std::list<T1>();
    temp2.push_front(a);
    auto temp1 = std::move(temp2);
    return app(std::move(temp0), std::move(temp1));
}

template<typename T1>
std::list<T1> Reverse2(std::list<T1> arg1) {
    // Reverse2 [] = []
    if (arg1.empty()) {
        return std::list<T1>();
    }

    // Reverse2 (Cons a []) =Cons a []
    if (arg1.size() == 1) {
        auto a = arg1.front();
        auto temp0 = std::list<T1>();
        temp0.push_front(a);
        return temp0;
    }

    // Reverse2 (x#xs) = ( Reverse2 xs)@ (Cons x Nil)
    auto x = arg1.front();
    arg1.erase(arg1.begin(), std::next(arg1.begin(), 1));
    auto xs = std::move(arg1);
    auto temp0 = std::list<T1>();
    temp0.push_front(x);
    auto temp1 = Reverse2(std::move(xs));
    auto temp2 = std::move(temp0);
    temp1.splice(temp1.end(), temp2);
    return temp1;
}

template<typename T1>
std::list<T1> Insert(const T1 &arg1, std::list<T1> arg2) {
    // Insert a [] =Cons a []
    if (arg2.empty()) {
        auto a = arg1;
        auto temp0 = std::list<T1>();
        temp0.push_front(a);
        return temp0;
    }

    // Insert a (x#xs) =(if a \<le> x then a#x#xs else x#(Insert a xs))
    auto a = arg1;
    auto x = arg2.front();
    arg2.erase(arg2.begin(), std::next(arg2.begin(), 1));
    auto xs = std::move(arg2);
    std::list<T1> temp2;
    if (a <= x) {
        auto temp3 = std::move(xs);
        temp3.push_front(x);
        auto temp4 = std::move(temp3);
        temp4.push_front(a);
        temp2 = std::move(temp4);
    } else {
        auto temp5 = Insert(a, std::move(xs));
        temp5.push_front(x);
        temp2 = std::move(temp5);
    }
    return temp2;
}

template<typename T1>
std::list<T1> InsertSortPart(std::list<T1> arg1, std::list<T1> arg2) {
    // InsertSortPart [] ys=ys
    if (arg1.empty()) {
        auto ys = std::move(arg2);
        return ys;
    }

    // InsertSortPart (x#xs) ys=InsertSortPart xs (Insert x ys)
    auto x = arg1.front();
    arg1.erase(arg1.begin(), std::next(arg1.begin(), 1));
    auto xs = std::move(arg1);
    auto ys = std::move(arg2);
    auto temp0 = Insert(x, std::move(ys));
    return InsertSortPart(std::move(xs), std::move(temp0));
}

template<typename T1>
std::list<T1> InsertSort(std::list<T1> arg1) {
    // InsertSort xs = InsertSortPart xs Nil
    auto xs = std::move(arg1);
    return InsertSortPart(std::move(xs), std::list<T1>());
}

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
    return Merge(std::move(temp0), std::move(temp3));
}

std::optional<std::uint64_t> bs(const std::uint64_t &arg1, std::list<std::uint64_t> arg2) {
    // bs x [] = None
    if (arg2.empty()) {
        return std::optional<std::uint64_t>();
    }

    // bs x [y] = If (x = y) (Some 0) None
    if (arg2.size() == 1) {
        auto x = arg1;
        auto y = *std::next(arg2.begin(), 0);
        std::optional<std::uint64_t> temp2;
        if (x == y) {
            temp2 = std::make_optional<std::uint64_t>(0);
        } else {
            temp2 = std::optional<std::uint64_t>();
        }
        return temp2;
    }

    // bs x ys = (let m = (length ys) div 2 in ...
    auto x = arg1;
    auto ys = std::move(arg2);
    auto temp0 = ys.size() / 2;
    auto m = temp0;
    auto temp4 = ys;
    auto temp3 = *std::next(temp4.begin(), m);
    auto y = temp3;
    std::optional<std::uint64_t> temp7;
    if (y == x) {
        temp7 = std::make_optional<std::uint64_t>(m);
    } else {
        std::optional<std::uint64_t> temp10;
        if (y < x) {
            auto temp11 = ([&] {
                auto temp14 = m + 1;
                auto temp15 = std::move(ys);
                temp15.erase(temp15.begin(), std::next(temp15.begin(), temp14));
                auto temp16 = bs(x, std::move(temp15));

                // Some n \<Rightarrow> Some (m + n + 1)
                if (temp16.has_value()) {
                    auto n = temp16.value();
                    return std::make_optional<std::uint64_t>((m + n) + 1);
                }

                // None \<Rightarrow> None
                return std::optional<std::uint64_t>();
            })();
            temp10 = temp11;
        } else {
            auto temp23 = m;
            auto temp24 = std::move(ys);
            temp24.erase(std::next(temp24.begin(), temp23), temp24.end());
            temp10 = bs(x, std::move(temp24));
        }
        temp7 = temp10;
    }
    return temp7;
}

}

namespace deque_raw{
    
}

namespace deque_after{

template<typename T1>
std::deque<T1> AddListHead(const T1 &arg1, std::deque<T1> arg2) {
    // AddListHead a xs =a # xs
    auto a = arg1;
    auto xs = std::move(arg2);
    auto temp0 = std::move(xs);
    temp0.push_front(a);
    return temp0;
}

template<typename T1>
std::deque<T1> AddListTail(const T1 &arg1, std::deque<T1> arg2) {
    // AddListTail a [] =Cons a []
    if (arg2.empty()) {
        auto a = arg1;
        auto temp0 = std::deque<T1>();
        temp0.push_front(a);
        return temp0;
    }

    // AddListTail a (x#xs) = x # (AddListTail a xs )
    auto a = arg1;
    auto x = arg2.front();
    arg2.erase(arg2.begin(), arg2.begin() + 1);
    auto xs = std::move(arg2);
    auto temp0 = AddListTail(a, std::move(xs));
    temp0.push_front(x);
    return temp0;
}

template<typename T1>
std::deque<T1> AddListI(const std::uint64_t &arg1, const T1 &arg2, std::deque<T1> arg3) {
    // AddListI i a [] = Cons a []
    if (arg3.empty()) {
        auto a = arg2;
        auto temp0 = std::deque<T1>();
        temp0.push_front(a);
        return temp0;
    }

    // AddListI 0 a (x#xs) = AddListHead a (x#xs)
    if (arg1 == 0) {
        if (arg3.size() >= 1) {
            auto a = arg2;
            auto x = arg3.front();
            arg3.erase(arg3.begin(), arg3.begin() + 1);
            auto xs = std::move(arg3);
            auto temp1 = std::move(xs);
            temp1.push_front(x);
            auto temp0 = std::move(temp1);
            return AddListHead(a, std::move(temp0));
        }
    }

    // AddListI (Suc i) a (x#xs) = x # (AddListI i a xs)
    auto i = arg1 - 1;
    auto a = arg2;
    auto x = arg3.front();
    arg3.erase(arg3.begin(), arg3.begin() + 1);
    auto xs = std::move(arg3);
    auto temp0 = AddListI(i, a, std::move(xs));
    temp0.push_front(x);
    return temp0;
}

template<typename T1>
std::deque<T1> DelListHead(std::deque<T1> arg1) {
    // DelListHead (x#xs) = xs
    if (arg1.size() >= 1) {
        arg1.erase(arg1.begin(), arg1.begin() + 1);
        auto xs = std::move(arg1);
        return xs;
    }

    // DelListHead [] = []
    return std::deque<T1>();
}

template<typename T1>
std::deque<T1> DelListTail(std::deque<T1> arg1) {
    // DelListTail [] = []
    if (arg1.empty()) {
        return std::deque<T1>();
    }

    // DelListTail (Cons a []) = []
    if (arg1.size() == 1) {
        return std::deque<T1>();
    }

    // DelListTail (x#xs) =  Cons x (DelListTail xs)
    auto x = arg1.front();
    arg1.erase(arg1.begin(), arg1.begin() + 1);
    auto xs = std::move(arg1);
    auto temp0 = DelListTail(std::move(xs));
    temp0.push_front(x);
    return temp0;
}

template<typename T1>
std::deque<T1> DelListI(const std::uint64_t &arg1, std::deque<T1> arg2) {
    // DelListI i [] = []
    if (arg2.empty()) {
        return std::deque<T1>();
    }

    // DelListI i (Cons a []) = []
    if (arg2.size() == 1) {
        return std::deque<T1>();
    }

    // DelListI 0 (x#xs) = DelListHead (x#xs)
    if (arg1 == 0) {
        if (arg2.size() >= 1) {
            auto x = arg2.front();
            arg2.erase(arg2.begin(), arg2.begin() + 1);
            auto xs = std::move(arg2);
            auto temp1 = std::move(xs);
            temp1.push_front(x);
            auto temp0 = std::move(temp1);
            return DelListHead(std::move(temp0));
        }
    }

    // DelListI (Suc i) (x#xs) = x # (DelListI i xs)
    auto i = arg1 - 1;
    auto x = arg2.front();
    arg2.erase(arg2.begin(), arg2.begin() + 1);
    auto xs = std::move(arg2);
    auto temp0 = DelListI(i, std::move(xs));
    temp0.push_front(x);
    return temp0;
}

template<typename T1>
bool SearchList(const T1 &arg1, std::deque<T1> arg2) {
    // SearchList a [] = False
    if (arg2.empty()) {
        return false;
    }

    // SearchList a (x#xs) = (if a=x then True else (SearchList a xs))
    auto a = arg1;
    auto x = arg2.front();
    arg2.erase(arg2.begin(), arg2.begin() + 1);
    auto xs = std::move(arg2);
    bool temp2;
    if (a == x) {
        temp2 = true;
    } else {
        temp2 = SearchList(a, std::move(xs));
    }
    return temp2;
}

template<typename T1>
std::deque<T1> ModifyValue(const T1 &arg1, const T1 &arg2, std::deque<T1> arg3) {
    // ModifyValue a b [] = []
    if (arg3.empty()) {
        return std::deque<T1>();
    }

    // ModifyValue a b (x#xs) = (if x=a then b#(ModifyValue a b xs) else x#(ModifyValue a b xs))
    auto a = arg1;
    auto b = arg2;
    auto x = arg3.front();
    arg3.erase(arg3.begin(), arg3.begin() + 1);
    auto xs = std::move(arg3);
    std::deque<T1> temp2;
    if (x == a) {
        auto temp3 = ModifyValue(a, b, std::move(xs));
        temp3.push_front(b);
        temp2 = std::move(temp3);
    } else {
        auto temp4 = ModifyValue(a, b, std::move(xs));
        temp4.push_front(x);
        temp2 = std::move(temp4);
    }
    return temp2;
}

template<typename T1>
std::deque<T1> ModifyIndex(const std::uint64_t &arg1, const T1 &arg2, std::deque<T1> arg3) {
    // ModifyIndex n b [] = []
    if (arg3.empty()) {
        return std::deque<T1>();
    }

    // ModifyIndex 0 b (x#xs) =(b#xs)
    if (arg1 == 0) {
        if (arg3.size() >= 1) {
            auto b = arg2;
            arg3.erase(arg3.begin(), arg3.begin() + 1);
            auto xs = std::move(arg3);
            auto temp0 = std::move(xs);
            temp0.push_front(b);
            return temp0;
        }
    }

    // ModifyIndex (Suc n) b (x#xs) = (x#(ModifyIndex n b xs))
    auto n = arg1 - 1;
    auto b = arg2;
    auto x = arg3.front();
    arg3.erase(arg3.begin(), arg3.begin() + 1);
    auto xs = std::move(arg3);
    auto temp0 = ModifyIndex(n, b, std::move(xs));
    temp0.push_front(x);
    return temp0;
}

template<typename T1>
std::deque<T1> ffilter(const std::function<bool(const T1 &)> &arg1, std::deque<T1> arg2) {
    // ffilter f [] = []
    if (arg2.empty()) {
        return std::deque<T1>();
    }

    // ffilter f(x#xs) = (if (f x) then (x#(ffilter f xs))else(ffilter f xs ))
    auto f = arg1;
    auto x = arg2.front();
    arg2.erase(arg2.begin(), arg2.begin() + 1);
    auto xs = std::move(arg2);
    std::deque<T1> temp0;
    if (f(x)) {
        auto temp1 = ffilter(f, std::move(xs));
        temp1.push_front(x);
        temp0 = std::move(temp1);
    } else {
        temp0 = ffilter(f, std::move(xs));
    }
    return temp0;
}

template<typename T1>
std::deque<T1> app(std::deque<T1> arg1, std::deque<T1> arg2) {
    // app Nil as =as
    if (arg1.empty()) {
        auto as = std::move(arg2);
        return as;
    }

    // app(Cons a as )bs= Cons a (app as bs)
    auto a = arg1.front();
    arg1.erase(arg1.begin(), arg1.begin() + 1);
    auto as = std::move(arg1);
    auto bs = std::move(arg2);
    auto temp0 = app(std::move(as), std::move(bs));
    temp0.push_front(a);
    return temp0;
}

template<typename T1>
std::deque<T1> Reverse(std::deque<T1> arg1) {
    // Reverse Nil =Nil
    if (arg1.empty()) {
        return std::deque<T1>();
    }

    // Reverse (Cons a as) = app(Reverse as)(Cons a Nil)
    auto a = arg1.front();
    arg1.erase(arg1.begin(), arg1.begin() + 1);
    auto as = std::move(arg1);
    auto temp0 = Reverse(std::move(as));
    auto temp2 = std::deque<T1>();
    temp2.push_front(a);
    auto temp1 = std::move(temp2);
    return app(std::move(temp0), std::move(temp1));
}

template<typename T1>
std::deque<T1> Reverse2(std::deque<T1> arg1) {
    // Reverse2 [] = []
    if (arg1.empty()) {
        return std::deque<T1>();
    }

    // Reverse2 (Cons a []) =Cons a []
    if (arg1.size() == 1) {
        auto a = arg1.front();
        auto temp0 = std::deque<T1>();
        temp0.push_front(a);
        return temp0;
    }

    // Reverse2 (x#xs) = ( Reverse2 xs)@ (Cons x Nil)
    auto x = arg1.front();
    arg1.erase(arg1.begin(), arg1.begin() + 1);
    auto xs = std::move(arg1);
    auto temp0 = std::deque<T1>();
    temp0.push_front(x);
    auto temp1 = Reverse2(std::move(xs));
    auto temp2 = std::move(temp0);
    temp1.insert(temp1.end(), temp2.begin(), temp2.end());
    return temp1;
}

template<typename T1>
std::deque<T1> Insert(const T1 &arg1, std::deque<T1> arg2) {
    // Insert a [] =Cons a []
    if (arg2.empty()) {
        auto a = arg1;
        auto temp0 = std::deque<T1>();
        temp0.push_front(a);
        return temp0;
    }

    // Insert a (x#xs) =(if a \<le> x then a#x#xs else x#(Insert a xs))
    auto a = arg1;
    auto x = arg2.front();
    arg2.erase(arg2.begin(), arg2.begin() + 1);
    auto xs = std::move(arg2);
    std::deque<T1> temp2;
    if (a <= x) {
        auto temp3 = std::move(xs);
        temp3.push_front(x);
        auto temp4 = std::move(temp3);
        temp4.push_front(a);
        temp2 = std::move(temp4);
    } else {
        auto temp5 = Insert(a, std::move(xs));
        temp5.push_front(x);
        temp2 = std::move(temp5);
    }
    return temp2;
}

template<typename T1>
std::deque<T1> InsertSortPart(std::deque<T1> arg1, std::deque<T1> arg2) {
    // InsertSortPart [] ys=ys
    if (arg1.empty()) {
        auto ys = std::move(arg2);
        return ys;
    }

    // InsertSortPart (x#xs) ys=InsertSortPart xs (Insert x ys)
    auto x = arg1.front();
    arg1.erase(arg1.begin(), arg1.begin() + 1);
    auto xs = std::move(arg1);
    auto ys = std::move(arg2);
    auto temp0 = Insert(x, std::move(ys));
    return InsertSortPart(std::move(xs), std::move(temp0));
}

template<typename T1>
std::deque<T1> InsertSort(std::deque<T1> arg1) {
    // InsertSort xs = InsertSortPart xs Nil
    auto xs = std::move(arg1);
    return InsertSortPart(std::move(xs), std::deque<T1>());
}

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
    std::deque<T1> temp2;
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
std::deque<T1> MergeSort(std::deque<T1> arg1) {
    // MergeSort [] = []
    if (arg1.empty()) {
        return std::deque<T1>();
    }

    // MergeSort (Cons a []) = [a]
    if (arg1.size() == 1) {
        auto a = arg1.front();
        return std::deque<T1>{a};
    }

    // MergeSort xs = Merge (MergeSort(take ((size xs) div 2) xs))  (MergeSort(drop ((size xs) div 2) xs))
    auto xs = std::move(arg1);
    auto temp0 = MergeSort(std::deque<T1>(xs.begin(), xs.begin() + size(xs) / 2));
    auto temp6 = size(xs) / 2;
    auto temp7 = std::move(xs);
    temp7.erase(temp7.begin(), std::next(temp7.begin(), temp6));
    auto temp3 = MergeSort(std::move(temp7));
    return Merge(std::move(temp0), std::move(temp3));
}

std::optional<std::uint64_t> bs(const std::uint64_t &arg1, std::deque<std::uint64_t> arg2) {
    // bs x [] = None
    if (arg2.empty()) {
        return std::optional<std::uint64_t>();
    }

    // bs x [y] = If (x = y) (Some 0) None
    if (arg2.size() == 1) {
        auto x = arg1;
        auto y = arg2[0];
        std::optional<std::uint64_t> temp2;
        if (x == y) {
            temp2 = std::make_optional<std::uint64_t>(0);
        } else {
            temp2 = std::optional<std::uint64_t>();
        }
        return temp2;
    }

    // bs x ys = (let m = (length ys) div 2 in ...
    auto x = arg1;
    auto ys = std::move(arg2);
    auto temp0 = ys.size() / 2;
    auto m = temp0;
    auto temp4 = ys;
    auto temp3 = temp4[m];
    auto y = temp3;
    std::optional<std::uint64_t> temp7;
    if (y == x) {
        temp7 = std::make_optional<std::uint64_t>(m);
    } else {
        std::optional<std::uint64_t> temp10;
        if (y < x) {
            auto temp11 = ([&] {
                auto temp14 = m + 1;
                auto temp15 = std::move(ys);
                temp15.erase(temp15.begin(), std::next(temp15.begin(), temp14));
                auto temp16 = bs(x, std::move(temp15));

                // Some n \<Rightarrow> Some (m + n + 1)
                if (temp16.has_value()) {
                    auto n = temp16.value();
                    return std::make_optional<std::uint64_t>((m + n) + 1);
                }

                // None \<Rightarrow> None
                return std::optional<std::uint64_t>();
            })();
            temp10 = temp11;
        } else {
            auto temp23 = m;
            auto temp24 = std::move(ys);
            temp24.erase(std::next(temp24.begin(), temp23), temp24.end());
            temp10 = bs(x, std::move(temp24));
        }
        temp7 = temp10;
    }
    return temp7;
}

}



namespace slist_raw{

template<typename T1>
slist<T1> AddListHead(T1 arg1, slist<T1> arg2) {
    // AddListHead a xs = sCons a  xs
    auto a = arg1;
    auto xs = arg2;
    return slist<T1>::sCons(a, xs);
}

template<typename T1>
slist<T1> DelListHead(slist<T1> arg1) {
    // DelListHead (sCons x xs) = xs
    if (arg1.is_sCons()) {
        auto xs = arg1.as_sCons().p2();
        return xs;
    }

    // DelListHead sNil = sNil
    return slist<T1>::sNil();
}

template<typename T1>
slist<T1> AddListTail(T1 arg1, slist<T1> arg2) {
    // AddListTail a sNil =sCons a sNil
    if (arg2.is_sNil()) {
        auto a = arg1;
        return slist<T1>::sCons(a, slist<T1>::sNil());
    }

    // AddListTail a (sCons x xs) = sCons x  (AddListTail a xs )
    auto a = arg1;
    auto x = arg2.as_sCons().p1();
    auto xs = arg2.as_sCons().p2();
    return slist<T1>::sCons(x, AddListTail(a, xs));
}

template<typename T1>
slist<T1> DelListTail(slist<T1> arg1) {
    // DelListTail sNil = sNil
    if (arg1.is_sNil()) {
        return slist<T1>::sNil();
    }

    // DelListTail (sCons a sNil) = sNil
    if (arg1.is_sCons()) {
        if (arg1.as_sCons().p2().is_sNil()) {
            return slist<T1>::sNil();
        }
    }

    // DelListTail (sCons x xs) =  sCons x (DelListTail xs)
    auto x = arg1.as_sCons().p1();
    auto xs = arg1.as_sCons().p2();
    return slist<T1>::sCons(x, DelListTail(xs));
}

template<typename T1>
slist<T1> AddListIs(snat arg1, T1 arg2, slist<T1> arg3) {
    // AddListIs i a sNil = sCons a sNil
    if (arg3.is_sNil()) {
        auto a = arg2;
        return slist<T1>::sCons(a, slist<T1>::sNil());
    }

    // AddListIs sZero a (sCons x xs) = AddListHead a (sCons x xs)
    if (arg1.is_sZero()) {
        if (arg3.is_sCons()) {
            auto a = arg2;
            auto x = arg3.as_sCons().p1();
            auto xs = arg3.as_sCons().p2();
            return AddListHead(a, slist<T1>::sCons(x, xs));
        }
    }

    // AddListIs (sSuc i) a (sCons x xs) = sCons x  (AddListIs i a xs)
    auto i = arg1.as_sSuc().p1();
    auto a = arg2;
    auto x = arg3.as_sCons().p1();
    auto xs = arg3.as_sCons().p2();
    return slist<T1>::sCons(x, AddListIs(i, a, xs));
}

template<typename T1>
slist<T1> DelListIs(snat arg1, slist<T1> arg2) {
    // DelListIs i sNil = sNil
    if (arg2.is_sNil()) {
        return slist<T1>::sNil();
    }

    // DelListIs i (sCons a sNil) = sNil
    if (arg2.is_sCons()) {
        if (arg2.as_sCons().p2().is_sNil()) {
            return slist<T1>::sNil();
        }
    }

    // DelListIs sZero (sCons x xs) = DelListHead (sCons x xs)
    if (arg1.is_sZero()) {
        if (arg2.is_sCons()) {
            auto x = arg2.as_sCons().p1();
            auto xs = arg2.as_sCons().p2();
            return DelListHead(slist<T1>::sCons(x, xs));
        }
    }

    // DelListIs (sSuc i) (sCons x xs) = sCons x  (DelListIs i xs)
    auto i = arg1.as_sSuc().p1();
    auto x = arg2.as_sCons().p1();
    auto xs = arg2.as_sCons().p2();
    return slist<T1>::sCons(x, DelListIs(i, xs));
}

template<typename T1>
slist<T1> AddListI(std::uint64_t arg1, T1 arg2, slist<T1> arg3) {
    // AddListI i a sNil = sCons a sNil
    if (arg3.is_sNil()) {
        auto a = arg2;
        return slist<T1>::sCons(a, slist<T1>::sNil());
    }

    // AddListI Zero a (sCons x xs) = AddListHead a (sCons x xs)
    if (arg1 == 0) {
        if (arg3.is_sCons()) {
            auto a = arg2;
            auto x = arg3.as_sCons().p1();
            auto xs = arg3.as_sCons().p2();
            return AddListHead(a, slist<T1>::sCons(x, xs));
        }
    }

    // AddListI (Suc i) a (sCons x xs) = sCons x  (AddListI i a xs)
    auto i = arg1 - 1;
    auto a = arg2;
    auto x = arg3.as_sCons().p1();
    auto xs = arg3.as_sCons().p2();
    return slist<T1>::sCons(x, AddListI(i, a, xs));
}

template<typename T1>
slist<T1> DelListI(std::uint64_t arg1, slist<T1> arg2) {
    // DelListI i sNil = sNil
    if (arg2.is_sNil()) {
        return slist<T1>::sNil();
    }

    // DelListI i (sCons a sNil) = sNil
    if (arg2.is_sCons()) {
        if (arg2.as_sCons().p2().is_sNil()) {
            return slist<T1>::sNil();
        }
    }

    // DelListI Zero (sCons x xs) = DelListHead (sCons x xs)
    if (arg1 == 0) {
        if (arg2.is_sCons()) {
            auto x = arg2.as_sCons().p1();
            auto xs = arg2.as_sCons().p2();
            return DelListHead(slist<T1>::sCons(x, xs));
        }
    }

    // DelListI (Suc i) (sCons x xs) = sCons x  (DelListI i xs)
    auto i = arg1 - 1;
    auto x = arg2.as_sCons().p1();
    auto xs = arg2.as_sCons().p2();
    return slist<T1>::sCons(x, DelListI(i, xs));
}

template<typename T1>
slist<T1> ModifyValue(T1 arg1, T1 arg2, slist<T1> arg3) {
    // ModifyValue a b sNil = sNil
    if (arg3.is_sNil()) {
        return slist<T1>::sNil();
    }

    // ModifyValue a b (sCons x xs) = (if x=a then (sCons b (ModifyValue a b xs)) else (sCons x (ModifyValue a b xs)))
    auto a = arg1;
    auto b = arg2;
    auto x = arg3.as_sCons().p1();
    auto xs = arg3.as_sCons().p2();
    slist<T1> temp2;
    if (x == a) {
        temp2 = slist<T1>::sCons(b, ModifyValue(a, b, xs));
    } else {
        temp2 = slist<T1>::sCons(x, ModifyValue(a, b, xs));
    }
    return temp2;
}

template<typename T1>
slist<T1> ModifyIndex(snat arg1, T1 arg2, slist<T1> arg3) {
    // ModifyIndex n b sNil = sNil
    if (arg3.is_sNil()) {
        return slist<T1>::sNil();
    }

    // ModifyIndex sZero b (sCons x xs) =(sCons b xs)
    if (arg1.is_sZero()) {
        if (arg3.is_sCons()) {
            auto b = arg2;
            auto xs = arg3.as_sCons().p2();
            return slist<T1>::sCons(b, xs);
        }
    }

    // ModifyIndex (sSuc n) b (sCons x xs) = (sCons x (ModifyIndex n b xs))
    auto n = arg1.as_sSuc().p1();
    auto b = arg2;
    auto x = arg3.as_sCons().p1();
    auto xs = arg3.as_sCons().p2();
    return slist<T1>::sCons(x, ModifyIndex(n, b, xs));
}

template<typename T1>
bool SearchList(T1 arg1, slist<T1> arg2) {
    // SearchList a sNil = False
    if (arg2.is_sNil()) {
        return false;
    }

    // SearchList a (sCons x xs) = (if a=x then True else (SearchList a xs))
    auto a = arg1;
    auto x = arg2.as_sCons().p1();
    auto xs = arg2.as_sCons().p2();
    bool temp2;
    if (a == x) {
        temp2 = true;
    } else {
        temp2 = SearchList(a, xs);
    }
    return temp2;
}

template<typename T1>
slist<T1> app(slist<T1> arg1, slist<T1> arg2) {
    // app sNil as =as
    if (arg1.is_sNil()) {
        auto as = arg2;
        return as;
    }

    // app(sCons a as ) bs= sCons a (app as bs)
    auto a = arg1.as_sCons().p1();
    auto as = arg1.as_sCons().p2();
    auto bs = arg2;
    return slist<T1>::sCons(a, app(as, bs));
}

template<typename T1>
slist<T1> Reverse(slist<T1> arg1) {
    // Reverse sNil = sNil
    if (arg1.is_sNil()) {
        return slist<T1>::sNil();
    }

    // Reverse (sCons a as) = app(Reverse as)(sCons a sNil)
    auto a = arg1.as_sCons().p1();
    auto as = arg1.as_sCons().p2();
    return app(Reverse(as), slist<T1>::sCons(a, slist<T1>::sNil()));
}

template<typename T1>
slist<T1> Insert(T1 arg1, slist<T1> arg2) {
    // Insert a sNil =sCons a sNil
    if (arg2.is_sNil()) {
        auto a = arg1;
        return slist<T1>::sCons(a, slist<T1>::sNil());
    }

    // Insert a (sCons x xs) =(if a \<le> x then (sCons a (sCons x xs)) else (sCons x (Insert a xs)))
    auto a = arg1;
    auto x = arg2.as_sCons().p1();
    auto xs = arg2.as_sCons().p2();
    slist<T1> temp2;
    if (a <= x) {
        temp2 = slist<T1>::sCons(a, slist<T1>::sCons(x, xs));
    } else {
        temp2 = slist<T1>::sCons(x, Insert(a, xs));
    }
    return temp2;
}

template<typename T1>
slist<T1> InsertSortPart(slist<T1> arg1, slist<T1> arg2) {
    // InsertSortPart sNil ys=ys
    if (arg1.is_sNil()) {
        auto ys = arg2;
        return ys;
    }

    // InsertSortPart (sCons x xs) ys=InsertSortPart xs (Insert x ys)
    auto x = arg1.as_sCons().p1();
    auto xs = arg1.as_sCons().p2();
    auto ys = arg2;
    return InsertSortPart(xs, Insert(x, ys));
}

template<typename T1>
slist<T1> InsertSort(slist<T1> arg1) {
    // InsertSort xs = InsertSortPart xs sNil
    auto xs = arg1;
    return InsertSortPart(xs, slist<T1>::sNil());
}

template<typename T1>
slist<T1> Merge(const std::list<T1> &arg1, slist<T1> arg2) {
    // Merge sNil xs=xs
    if (arg1.is_sNil()) {
        auto xs = arg2;
        return xs;
    }

    // Merge xs sNil = xs
    if (arg2.is_sNil()) {
        auto xs = arg1;
        return xs;
    }

    // Merge (x#xs)(y#ys) = (if x\<le>y then (x#(Merge xs (y#ys)) )else y # (Merge (x#xs)ys))
    auto x = arg1.front();
    auto xs = std::list<T1>(std::next(arg1.begin()), arg1.end());
    auto y = arg2.front();
    auto ys = slist<T1>(std::next(arg2.begin()), arg2.end());
    slist<T1> temp2;
    if (x <= y) {
        auto temp3 = ys;
        temp3.push_front(y);
        auto temp4 = Merge(xs, temp3);
        temp4.push_front(x);
        temp2 = temp4;
    } else {
        auto temp5 = xs;
        temp5.push_front(x);
        auto temp6 = Merge(temp5, ys);
        temp6.push_front(y);
        temp2 = temp6;
    }
    return temp2;
}

template<typename T1>
slist<T1> MergeSort(const std::list<T1> &arg1) {
    // MergeSort sNil = sNil
    if (arg1.is_sNil()) {
        return slist<T1>::sNil();
    }

    // MergeSort  (sCons a sNil) = [a]
    if (arg1.is_sCons()) {
        if (arg1.as_sCons().p2().is_sNil()) {
            auto a = arg1.as_sCons().p1();
            return slist<T1>{a};
        }
    }

    // MergeSort xs = Merge (MergeSort(take ((size xs) div 2) xs))  (MergeSort(drop ((size xs) div 2) xs))
    auto xs = arg1;
    return Merge(MergeSort(std::list<T1>(xs.begin(), std::next(xs.begin(), size(xs) / 2))), MergeSort(std::list<T1>(std::next(xs.begin(), size(xs) / 2), xs.end())));
}

}

namespace slist_after{

template<typename T1>
slist<T1> AddListHead(const T1 &arg1, const slist<T1> &arg2) {
    // AddListHead a xs = sCons a  xs
    auto a = arg1;
    auto xs = arg2.self();
    return slist<T1>::sCons(a, xs);
}

template<typename T1>
slist<T1> DelListHead(const slist<T1> &arg1) {
    // DelListHead (sCons x xs) = xs
    if (arg1.is_sCons()) {
        auto xs = arg1.as_sCons().p2();
        return xs;
    }

    // DelListHead sNil = sNil
    return slist<T1>::sNil();
}

template<typename T1>
slist<T1> AddListTail(const T1 &arg1, const slist<T1> &arg2) {
    // AddListTail a sNil =sCons a sNil
    if (arg2.is_sNil()) {
        auto a = arg1;
        return slist<T1>::sCons(a, slist<T1>::sNil());
    }

    // AddListTail a (sCons x xs) = sCons x  (AddListTail a xs )
    auto a = arg1;
    auto x = arg2.as_sCons().p1();
    auto xs = arg2.as_sCons().p2();
    return slist<T1>::sCons(x, AddListTail(a, xs));
}

template<typename T1>
slist<T1> DelListTail(const slist<T1> &arg1) {
    // DelListTail sNil = sNil
    if (arg1.is_sNil()) {
        return slist<T1>::sNil();
    }

    // DelListTail (sCons a sNil) = sNil
    if (arg1.is_sCons()) {
        if (arg1.as_sCons().p2().is_sNil()) {
            return slist<T1>::sNil();
        }
    }

    // DelListTail (sCons x xs) =  sCons x (DelListTail xs)
    auto x = arg1.as_sCons().p1();
    auto xs = arg1.as_sCons().p2();
    return slist<T1>::sCons(x, DelListTail(xs));
}

template<typename T1>
slist<T1> AddListIs(const snat &arg1, const T1 &arg2, const slist<T1> &arg3) {
    // AddListIs i a sNil = sCons a sNil
    if (arg3.is_sNil()) {
        auto a = arg2;
        return slist<T1>::sCons(a, slist<T1>::sNil());
    }

    // AddListIs sZero a (sCons x xs) = AddListHead a (sCons x xs)
    if (arg1.is_sZero()) {
        if (arg3.is_sCons()) {
            auto a = arg2;
            auto x = arg3.as_sCons().p1();
            auto xs = arg3.as_sCons().p2();
            return AddListHead(a, slist<T1>::sCons(x, xs));
        }
    }

    // AddListIs (sSuc i) a (sCons x xs) = sCons x  (AddListIs i a xs)
    auto i = arg1.as_sSuc().p1();
    auto a = arg2;
    auto x = arg3.as_sCons().p1();
    auto xs = arg3.as_sCons().p2();
    return slist<T1>::sCons(x, AddListIs(i, a, xs));
}

template<typename T1>
slist<T1> DelListIs(const snat &arg1, const slist<T1> &arg2) {
    // DelListIs i sNil = sNil
    if (arg2.is_sNil()) {
        return slist<T1>::sNil();
    }

    // DelListIs i (sCons a sNil) = sNil
    if (arg2.is_sCons()) {
        if (arg2.as_sCons().p2().is_sNil()) {
            return slist<T1>::sNil();
        }
    }

    // DelListIs sZero (sCons x xs) = DelListHead (sCons x xs)
    if (arg1.is_sZero()) {
        if (arg2.is_sCons()) {
            auto x = arg2.as_sCons().p1();
            auto xs = arg2.as_sCons().p2();
            return DelListHead(slist<T1>::sCons(x, xs));
        }
    }

    // DelListIs (sSuc i) (sCons x xs) = sCons x  (DelListIs i xs)
    auto i = arg1.as_sSuc().p1();
    auto x = arg2.as_sCons().p1();
    auto xs = arg2.as_sCons().p2();
    return slist<T1>::sCons(x, DelListIs(i, xs));
}

template<typename T1>
slist<T1> AddListI(const std::uint64_t &arg1, const T1 &arg2, const slist<T1> &arg3) {
    // AddListI i a sNil = sCons a sNil
    if (arg3.is_sNil()) {
        auto a = arg2;
        return slist<T1>::sCons(a, slist<T1>::sNil());
    }

    // AddListI Zero a (sCons x xs) = AddListHead a (sCons x xs)
    if (arg1 == 0) {
        if (arg3.is_sCons()) {
            auto a = arg2;
            auto x = arg3.as_sCons().p1();
            auto xs = arg3.as_sCons().p2();
            return AddListHead(a, slist<T1>::sCons(x, xs));
        }
    }

    // AddListI (Suc i) a (sCons x xs) = sCons x  (AddListI i a xs)
    auto i = arg1 - 1;
    auto a = arg2;
    auto x = arg3.as_sCons().p1();
    auto xs = arg3.as_sCons().p2();
    return slist<T1>::sCons(x, AddListI(i, a, xs));
}

template<typename T1>
slist<T1> DelListI(const std::uint64_t &arg1, const slist<T1> &arg2) {
    // DelListI i sNil = sNil
    if (arg2.is_sNil()) {
        return slist<T1>::sNil();
    }

    // DelListI i (sCons a sNil) = sNil
    if (arg2.is_sCons()) {
        if (arg2.as_sCons().p2().is_sNil()) {
            return slist<T1>::sNil();
        }
    }

    // DelListI Zero (sCons x xs) = DelListHead (sCons x xs)
    if (arg1 == 0) {
        if (arg2.is_sCons()) {
            auto x = arg2.as_sCons().p1();
            auto xs = arg2.as_sCons().p2();
            return DelListHead(slist<T1>::sCons(x, xs));
        }
    }

    // DelListI (Suc i) (sCons x xs) = sCons x  (DelListI i xs)
    auto i = arg1 - 1;
    auto x = arg2.as_sCons().p1();
    auto xs = arg2.as_sCons().p2();
    return slist<T1>::sCons(x, DelListI(i, xs));
}

template<typename T1>
slist<T1> ModifyValue(const T1 &arg1, const T1 &arg2, const slist<T1> &arg3) {
    // ModifyValue a b sNil = sNil
    if (arg3.is_sNil()) {
        return slist<T1>::sNil();
    }

    // ModifyValue a b (sCons x xs) = (if x=a then (sCons b (ModifyValue a b xs)) else (sCons x (ModifyValue a b xs)))
    auto a = arg1;
    auto b = arg2;
    auto x = arg3.as_sCons().p1();
    auto xs = arg3.as_sCons().p2();
    slist<T1> temp2;
    if (x == a) {
        temp2 = slist<T1>::sCons(b, ModifyValue(a, b, xs));
    } else {
        temp2 = slist<T1>::sCons(x, ModifyValue(a, b, xs));
    }
    return temp2;
}

template<typename T1>
slist<T1> ModifyIndex(const snat &arg1, const T1 &arg2, const slist<T1> &arg3) {
    // ModifyIndex n b sNil = sNil
    if (arg3.is_sNil()) {
        return slist<T1>::sNil();
    }

    // ModifyIndex sZero b (sCons x xs) =(sCons b xs)
    if (arg1.is_sZero()) {
        if (arg3.is_sCons()) {
            auto b = arg2;
            auto xs = arg3.as_sCons().p2();
            return slist<T1>::sCons(b, xs);
        }
    }

    // ModifyIndex (sSuc n) b (sCons x xs) = (sCons x (ModifyIndex n b xs))
    auto n = arg1.as_sSuc().p1();
    auto b = arg2;
    auto x = arg3.as_sCons().p1();
    auto xs = arg3.as_sCons().p2();
    return slist<T1>::sCons(x, ModifyIndex(n, b, xs));
}

template<typename T1>
bool SearchList(const T1 &arg1, const slist<T1> &arg2) {
    // SearchList a sNil = False
    if (arg2.is_sNil()) {
        return false;
    }

    // SearchList a (sCons x xs) = (if a=x then True else (SearchList a xs))
    auto a = arg1;
    auto x = arg2.as_sCons().p1();
    auto xs = arg2.as_sCons().p2();
    bool temp2;
    if (a == x) {
        temp2 = true;
    } else {
        temp2 = SearchList(a, xs);
    }
    return temp2;
}

template<typename T1>
slist<T1> app(const slist<T1> &arg1, const slist<T1> &arg2) {
    // app sNil as =as
    if (arg1.is_sNil()) {
        auto as = arg2.self();
        return as;
    }

    // app(sCons a as ) bs= sCons a (app as bs)
    auto a = arg1.as_sCons().p1();
    auto as = arg1.as_sCons().p2();
    auto bs = arg2.self();
    return slist<T1>::sCons(a, app(as, bs));
}

template<typename T1>
slist<T1> Reverse(const slist<T1> &arg1) {
    // Reverse sNil = sNil
    if (arg1.is_sNil()) {
        return slist<T1>::sNil();
    }

    // Reverse (sCons a as) = app(Reverse as)(sCons a sNil)
    auto a = arg1.as_sCons().p1();
    auto as = arg1.as_sCons().p2();
    auto temp0 = Reverse(as);
    return app(temp0, slist<T1>::sCons(a, slist<T1>::sNil()));
}

template<typename T1>
slist<T1> Insert(const T1 &arg1, const slist<T1> &arg2) {
    // Insert a sNil =sCons a sNil
    if (arg2.is_sNil()) {
        auto a = arg1;
        return slist<T1>::sCons(a, slist<T1>::sNil());
    }

    // Insert a (sCons x xs) =(if a \<le> x then (sCons a (sCons x xs)) else (sCons x (Insert a xs)))
    auto a = arg1;
    auto x = arg2.as_sCons().p1();
    auto xs = arg2.as_sCons().p2();
    slist<T1> temp2;
    if (a <= x) {
        temp2 = slist<T1>::sCons(a, slist<T1>::sCons(x, xs));
    } else {
        temp2 = slist<T1>::sCons(x, Insert(a, xs));
    }
    return temp2;
}

template<typename T1>
slist<T1> InsertSortPart(const slist<T1> &arg1, const slist<T1> &arg2) {
    // InsertSortPart sNil ys=ys
    if (arg1.is_sNil()) {
        auto ys = arg2.self();
        return ys;
    }

    // InsertSortPart (sCons x xs) ys=InsertSortPart xs (Insert x ys)
    auto x = arg1.as_sCons().p1();
    auto xs = arg1.as_sCons().p2();
    auto ys = arg2.self();
    auto temp0 = Insert(x, ys);
    return InsertSortPart(xs, temp0);
}

template<typename T1>
slist<T1> InsertSort(const slist<T1> &arg1) {
    // InsertSort xs = InsertSortPart xs sNil
    auto xs = arg1.self();
    return InsertSortPart(xs, slist<T1>::sNil());
}

template<typename T1>
slist<T1> Merge(std::list<T1> arg1, const slist<T1> &arg2) {
    // Merge sNil xs=xs
    if (arg1.is_sNil()) {
        auto xs = arg2.self();
        return xs;
    }

    // Merge xs sNil = xs
    if (arg2.is_sNil()) {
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
    slist<T1> temp2;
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
slist<T1> MergeSort(std::list<T1> arg1) {
    // MergeSort sNil = sNil
    if (arg1.is_sNil()) {
        return slist<T1>::sNil();
    }

    // MergeSort  (sCons a sNil) = [a]
    if (arg1.is_sCons()) {
        if (arg1.as_sCons().p2().is_sNil()) {
            auto a = arg1.as_sCons().p1();
            return slist<T1>{a};
        }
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



