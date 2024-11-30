#pragma once

#include "../../utils/config.hpp"
#include "../datatype.hpp"


//for test
class DefiList{

  bool copy;
  bool linklist;
  int float_size;
  
  void print_list(const slist<uint64_t> &);
  slist<uint64_t> receive_deque(slist<uint64_t>);

  std::deque<std::uint64_t> generateRandomNumbers(int);
  void checkRandomDeque(const std::deque<std::uint64_t>&);

public:
  DefiList(){
    copy = false;
    float_size = theConfig.get_float();
  }

    //non-recursive
    void test_AddListHead(const std::deque<int> &);
    void test_DelListHead(const std::deque<int> &);

    //recursive
    void test_AddListTail(const std::deque<int> &);
    void test_AddListI(const std::deque<int> &);
    void test_DelListTail(const std::deque<int> &);
    void test_DelListI(const std::deque<int> &);
    void test_SearchList(const std::deque<int> &);
    void test_ModifyValue(const std::deque<int> &);
    void test_ModifyIndex(const std::deque<int> &);
    void test_App(const std::deque<int> &);
    void test_Reverse(const std::deque<int> &);

    //others
    void test_deque_move(const std::deque<int> &);
    void test_list_func(const std::deque<int> &);

    //memory
    void test_TwoFib(const std::deque<int> &);
    void test_ThreeFib(const std::deque<int> &);
    void test_FourFib(const std::deque<int> &);
    void test_Jacobsthal(const std::deque<int> &);
    void test_Narayana(const std::deque<int> &);
    void test_Leonardo(const std::deque<int> &);
    void test_Padua(const std::deque<int> &);
    void test_Pell(const std::deque<int> &);
    void test_Lucas(const std::deque<int> &);
    void test_nineFib(int);
};

class DefiTree{

  bool copy;
  int float_size;

  std::deque<std::uint64_t> generateRandomNumbers(int);
  void checkRandomDeque(const deque<uint64_t>&);

  void print_tree(const tree<uint64_t> &);
  tree<uint64_t> receive_tree(tree<uint64_t>);

public:
  DefiTree(){
        copy = false;
        float_size = theConfig.get_float();
  }

    //non_recursive
    void test_delroot(const std::deque<int> &);
    void test_addroot(const std::deque<int> &);

    //recursive
    void test_searchTree1(const std::deque<int> &);
    void test_searchTree2(const std::deque<int> &);
    void test_searchTree3(const std::deque<int> &);
    void test_insertTree(const std::deque<int> &);
    void test_delete(const std::deque<int> &);
    void test_changeTree(const std::deque<int> &);

    //others
    void test_rightest(const std::deque<int> &);
    void test_rightestleft(const std::deque<int> &);
    void test_tree_func(const std::deque<int> &);
    void test_tree_move(const std::deque<int> &);

};

;

namespace defi_raw{

template<typename T1>
slist<T1> AddListHead(T1 arg1, slist<T1> arg2) {
    // AddListHead a xs = sCons a  xs
    auto a = arg1;
    auto xs = arg2;
    auto temp0 = slist<T1>::sCons(
        a,
        xs
    );
    return temp0;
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
        auto temp0 = slist<T1>::sCons(
            a,
            slist<T1>::sNil()
        );
        return temp0;
    }

    // AddListTail a (sCons x xs) = sCons x  (AddListTail a xs )
    auto a = arg1;
    auto x = arg2.as_sCons().p1();
    auto xs = arg2.as_sCons().p2();
    auto temp0 = slist<T1>::sCons(
        x,
        AddListTail(a, xs)
    );
    return temp0;
}
template<typename T1>
slist<T1> AddListI(std::uint64_t arg1, T1 arg2, slist<T1> arg3) {
    // AddListI i a sNil = sCons a sNil
    if (arg3.is_sNil()) {
        auto a = arg2;
        auto temp0 = slist<T1>::sCons(
            a,
            slist<T1>::sNil()
        );
        return temp0;
    }

    // AddListI Zero a (sCons x xs) = AddListHead a (sCons x xs)
    if (arg1 == 0) {
        if (arg3.is_sCons()) {
            auto a = arg2;
            auto x = arg3.as_sCons().p1();
            auto xs = arg3.as_sCons().p2();
            auto temp0 = slist<T1>::sCons(
                x,
                xs
            );
            return AddListHead(a, temp0);
        }
    }

    // AddListI (Suc i) a (sCons x xs) = sCons x  (AddListI i a xs)
    auto i = arg1 - 1;
    auto a = arg2;
    auto x = arg3.as_sCons().p1();
    auto xs = arg3.as_sCons().p2();
    auto temp0 = slist<T1>::sCons(
        x,
        AddListI(i, a, xs)
    );
    return temp0;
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
    auto temp0 = slist<T1>::sCons(
        x,
        DelListTail(xs)
    );
    return temp0;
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
            auto temp0 = slist<T1>::sCons(
                x,
                xs
            );
            return DelListHead(temp0);
        }
    }

    // DelListI (Suc i) (sCons x xs) = sCons x  (DelListI i xs)
    auto i = arg1 - 1;
    auto x = arg2.as_sCons().p1();
    auto xs = arg2.as_sCons().p2();
    auto temp0 = slist<T1>::sCons(
        x,
        DelListI(i, xs)
    );
    return temp0;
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
    slist<T1> temp0;
    if (x == a) {
        auto temp1 = slist<T1>::sCons(
            b,
            ModifyValue(a, b, xs)
        );
        temp0 = temp1;
    } else {
        auto temp2 = slist<T1>::sCons(
            x,
            ModifyValue(a, b, xs)
        );
        temp0 = temp2;
    }
    return temp0;
}
template<typename T1>
slist<T1> ModifyIndex(std::uint64_t arg1, T1 arg2, slist<T1> arg3) {
    // ModifyIndex n b sNil = sNil
    if (arg3.is_sNil()) {
        return slist<T1>::sNil();
    }

    // ModifyIndex Zero b (sCons x xs) =(sCons b xs)
    if (arg1 == 0) {
        if (arg3.is_sCons()) {
            auto b = arg2;
            auto xs = arg3.as_sCons().p2();
            auto temp0 = slist<T1>::sCons(
                b,
                xs
            );
            return temp0;
        }
    }

    // ModifyIndex (Suc n) b (sCons x xs) = (sCons x (ModifyIndex n b xs))
    auto n = arg1 - 1;
    auto b = arg2;
    auto x = arg3.as_sCons().p1();
    auto xs = arg3.as_sCons().p2();
    auto temp0 = slist<T1>::sCons(
        x,
        ModifyIndex(n, b, xs)
    );
    return temp0;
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
    bool temp0;
    if (a == x) {
        temp0 = true;
    } else {
        temp0 = SearchList(a, xs);
    }
    return temp0;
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
    auto temp0 = slist<T1>::sCons(
        a,
        app(as, bs)
    );
    return temp0;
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
    auto temp0 = slist<T1>::sCons(
        a,
        slist<T1>::sNil()
    );
    return app(Reverse(as), temp0);
}


std::uint64_t two_fib(std::uint64_t arg1);
std::uint64_t three_fib(std::uint64_t arg1);
std::uint64_t four_fib(std::uint64_t arg1);
std::uint64_t Jacobsthal(std::uint64_t arg1);
std::uint64_t Narayana(std::uint64_t arg1);
std::uint64_t Leonardo(std::uint64_t arg1);
std::uint64_t Padua(std::uint64_t arg1);
std::uint64_t Pell(std::uint64_t arg1);
std::uint64_t Lucas(std::uint64_t arg1);



template<typename T1>
tree<T1> copy_tree(tree<T1> arg1) {
    // copy_tree (Node left x right) = Node (copy_tree left) x (copy_tree right)
    if (arg1.is_Node()) {
        auto left = arg1.as_Node().p1();
        auto x = arg1.as_Node().p2();
        auto right = arg1.as_Node().p3();
        auto temp0 = tree<T1>::Node(
            copy_tree(left),
            x,
            copy_tree(right)
        );
        return temp0;
    }

    // copy_tree Tip = Tip
    return tree<T1>::Tip();
}

template<typename T1>
T1 rightest(tree<T1> arg1) {
    // rightest ( Node left x right) = (if right= Tip then x  ...
    auto x = arg1.as_Node().p2();
    auto right = arg1.as_Node().p3();
    T1 temp0;
    if (right.is_Tip()) {
        temp0 = x;
    } else {
        temp0 = rightest(right);
    }
    return temp0;
}
template<typename T1>
tree<T1> rightestleft(tree<T1> arg1) {
    // rightestleft Tip= Tip
    if (arg1.is_Tip()) {
        return tree<T1>::Tip();
    }

    // rightestleft ( Node left x right) =(if right= Tip then left  ...
    auto left = arg1.as_Node().p1();
    auto right = arg1.as_Node().p3();
    tree<T1> temp0;
    if (right.is_Tip()) {
        temp0 = left;
    } else {
        temp0 = rightestleft(right);
    }
    return temp0;
}

template<typename T1>
tree<T1> deltreeroot(tree<T1> arg1) {
    // deltreeroot Tip= Tip
    if (arg1.is_Tip()) {
        return tree<T1>::Tip();
    }

    // deltreeroot ( Node left x right) =(if right= Tip then left else if left= Tip then right else( Node (rightestleft left)(rightest left)right ) )
    auto left = arg1.as_Node().p1();
    auto right = arg1.as_Node().p3();
    tree<T1> temp0;
    if (right.is_Tip()) {
        temp0 = left;
    } else {
        tree<T1> temp1;
        if (left.is_Tip()) {
            temp1 = right;
        } else {
            auto temp2 = tree<T1>::Node(
                rightestleft(left),
                rightest(left),
                right
            );
            temp1 = temp2;
        }
        temp0 = temp1;
    }
    return temp0;
}
template<typename T1>
tree<T1> addtreeroot(T1 arg1, tree<T1> arg2) {
    // addtreeroot x Tip = Node Tip x Tip
    if (arg2.is_Tip()) {
        auto x = arg1;
        auto temp0 = tree<T1>::Node(
            tree<T1>::Tip(),
            x,
            tree<T1>::Tip()
        );
        return temp0;
    }

    // addtreeroot x (Node left m Tip) = Node left x (Node Tip m Tip)
    if (arg2.is_Node()) {
        if (arg2.as_Node().p3().is_Tip()) {
            auto x = arg1;
            auto left = arg2.as_Node().p1();
            auto m = arg2.as_Node().p2();
            auto temp0 = tree<T1>::Node(
                tree<T1>::Tip(),
                m,
                tree<T1>::Tip()
            );
            auto temp1 = tree<T1>::Node(
                std::move(left),
                x,
                std::move(temp0)
            );
            return temp1;
        }
    }

    // addtreeroot x (Node Tip m right) = Node (Node Tip m Tip) x right
    if (arg2.is_Node()) {
        if (arg2.as_Node().p1().is_Tip()) {
            auto x = arg1;
            auto m = arg2.as_Node().p2();
            auto right = arg2.as_Node().p3();
            auto temp0 = tree<T1>::Node(
                tree<T1>::Tip(),
                m,
                tree<T1>::Tip()
            );
            auto temp1 = tree<T1>::Node(
                temp0,
                x,
                right
            );
            return temp1;
        }
    }

    // addtreeroot x (Node left m right) = (Node (Node left m right) x Tip)
    auto x = arg1;
    auto left = arg2.as_Node().p1();
    auto m = arg2.as_Node().p2();
    auto right = arg2.as_Node().p3();
    auto temp0 = tree<T1>::Node(
        left,
        m,
        right
    );
    auto temp1 = tree<T1>::Node(
        temp0,
        x,
        tree<T1>::Tip()
    );
    return temp1;
}

template<typename T1>
bool searchtree1(T1 arg1, tree<T1> arg2) {
    // searchtree1 a Tip=False
    if (arg2.is_Tip()) {
        return false;
    }

    // searchtree1 a ( Node left x right) = (a= x \<or> (searchtree1 a left)\<or> (searchtree1 a right))
    auto a = arg1;
    auto left = arg2.as_Node().p1();
    auto x = arg2.as_Node().p2();
    auto right = arg2.as_Node().p3();
    return (a == x) || (searchtree1(a, left) || searchtree1(a, right));
}
template<typename T1>
bool searchtree2(T1 arg1, tree<T1> arg2) {
    // searchtree2 a Tip=False
    if (arg2.is_Tip()) {
        return false;
    }

    // searchtree2 a ( Node left x right) = ( (searchtree2 a left) \<or> (a=x) \<or>  (searchtree2 a right))
    auto a = arg1;
    auto left = arg2.as_Node().p1();
    auto x = arg2.as_Node().p2();
    auto right = arg2.as_Node().p3();
    return searchtree2(a, left) || ((a == x) || searchtree2(a, right));
}
template<typename T1>
bool searchtree3(T1 arg1, tree<T1> arg2) {
    // searchtree3 a Tip=False
    if (arg2.is_Tip()) {
        return false;
    }

    // searchtree3 a ( Node left x right) = ( (searchtree3 a left)\<or> (searchtree3 a right) \<or> (a=x) )
    auto a = arg1;
    auto left = arg2.as_Node().p1();
    auto x = arg2.as_Node().p2();
    auto right = arg2.as_Node().p3();
    return searchtree3(a, left) || (searchtree3(a, right) || (a == x));
}
template<typename T1>
tree<T1> inserttree(T1 arg1, tree<T1> arg2) {
    // inserttree a Tip= Node Tip a Tip
    if (arg2.is_Tip()) {
        auto a = arg1;
        auto temp0 = tree<T1>::Node(
            tree<T1>::Tip(),
            a,
            tree<T1>::Tip()
        );
        return temp0;
    }

    // inserttree a ( Node left x right) = (if a\<le>x then ( Node (inserttree a left) x right)  ...
    auto a = arg1;
    auto left = arg2.as_Node().p1();
    auto x = arg2.as_Node().p2();
    auto right = arg2.as_Node().p3();
    tree<T1> temp0;
    if (a <= x) {
        auto temp1 = tree<T1>::Node(
            inserttree(a, left),
            x,
            right
        );
        temp0 = temp1;
    } else {
        auto temp2 = tree<T1>::Node(
            left,
            x,
            inserttree(a, right)
        );
        temp0 = temp2;
    }
    return temp0;
}
template<typename T1>
tree<T1> deltree(T1 arg1, tree<T1> arg2) {
    // deltree a Tip = Tip
    if (arg2.is_Tip()) {
        return tree<T1>::Tip();
    }

    // deltree a ( Node left x right) =( if a=x then(deltreeroot( Node left x right)) ...
    auto a = arg1;
    auto left = arg2.as_Node().p1();
    auto x = arg2.as_Node().p2();
    auto right = arg2.as_Node().p3();
    tree<T1> temp0;
    if (a == x) {
        auto temp1 = tree<T1>::Node(
            left,
            x,
            right
        );
        temp0 = deltreeroot(temp1);
    } else {
        tree<T1> temp2;
        if (a < x) {
            auto temp3 = tree<T1>::Node(
                deltree(a, left),
                x,
                right
            );
            temp2 = temp3;
        } else {
            auto temp4 = tree<T1>::Node(
                left,
                x,
                deltree(a, right)
            );
            temp2 = temp4;
        }
        temp0 = temp2;
    }
    return temp0;
}
template<typename T1>
tree<T1> changetree(T1 arg1, T1 arg2, tree<T1> arg3) {
    // changetree a b Tip = Tip
    if (arg3.is_Tip()) {
        return tree<T1>::Tip();
    }

    // changetree a b ( Node left x right) = ( if (a=x) then ( Node left b right) ...
    auto a = arg1;
    auto b = arg2;
    auto left = arg3.as_Node().p1();
    auto x = arg3.as_Node().p2();
    auto right = arg3.as_Node().p3();
    tree<T1> temp0;
    if (a == x) {
        auto temp1 = tree<T1>::Node(
            left,
            b,
            right
        );
        temp0 = temp1;
    } else {
        tree<T1> temp2;
        if (a < x) {
            auto temp3 = tree<T1>::Node(
                changetree(a, b, left),
                x,
                right
            );
            temp2 = temp3;
        } else {
            auto temp4 = tree<T1>::Node(
                left,
                x,
                changetree(a, b, right)
            );
            temp2 = temp4;
        }
        temp0 = temp2;
    }
    return temp0;
}






}


namespace defi_recu{

template<typename T1>
slist<T1> AddListHead(const T1 &arg1, const slist<T1> &arg2) {
    // AddListHead a xs = sCons a  xs
    auto a = arg1;
    auto xs = arg2;
    auto temp0 = slist<T1>::sCons(
        std::move(a),
        std::move(xs)
    );
    return temp0;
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
slist<T1> AddListTail(T1 arg1, slist<T1> arg2) {
    // AddListTail a sNil =sCons a sNil
    if (arg2.is_sNil()) {
        auto a = std::move(arg1);
        auto temp0 = slist<T1>::sCons(
            std::move(a),
            slist<T1>::sNil()
        );
        return temp0;
    }

    // AddListTail a (sCons x xs) = sCons x  (AddListTail a xs )
    auto a = std::move(arg1);
    auto x = std::move(arg2.as_sCons().p1_);
    auto xs = std::move(*arg2.as_sCons().p2_);
    auto temp0 = slist<T1>::sCons(
        std::move(x),
        AddListTail(std::move(a), std::move(xs))
    );
    return temp0;
}
template<typename T1>
slist<T1> AddListI(std::uint64_t arg1, T1 arg2, slist<T1> arg3) {
    // AddListI i a sNil = sCons a sNil
    if (arg3.is_sNil()) {
        auto a = std::move(arg2);
        auto temp0 = slist<T1>::sCons(
            std::move(a),
            slist<T1>::sNil()
        );
        return temp0;
    }

    // AddListI Zero a (sCons x xs) = AddListHead a (sCons x xs)
    if (arg1 == 0) {
        if (arg3.is_sCons()) {
            auto a = std::move(arg2);
            auto x = std::move(arg3.as_sCons().p1_);
            auto xs = std::move(*arg3.as_sCons().p2_);
            auto temp0 = std::move(a);
            auto temp1 = slist<T1>::sCons(
                std::move(x),
                std::move(xs)
            );
            return AddListHead(std::move(temp0), std::move(temp1));
        }
    }

    // AddListI (Suc i) a (sCons x xs) = sCons x  (AddListI i a xs)
    auto i = arg1 - 1;
    auto a = std::move(arg2);
    auto x = std::move(arg3.as_sCons().p1_);
    auto xs = std::move(*arg3.as_sCons().p2_);
    auto temp0 = slist<T1>::sCons(
        std::move(x),
        AddListI(std::move(i), std::move(a), std::move(xs))
    );
    return temp0;
}
template<typename T1>
slist<T1> DelListTail(slist<T1> arg1) {
    // DelListTail sNil = sNil
    if (arg1.is_sNil()) {
        return slist<T1>::sNil();
    }

    // DelListTail (sCons a sNil) = sNil
    if (arg1.is_sCons()) {
        if (std::move(*arg1.as_sCons().p2_).is_sNil()) {
            return slist<T1>::sNil();
        }
    }

    // DelListTail (sCons x xs) =  sCons x (DelListTail xs)
    auto x = std::move(arg1.as_sCons().p1_);
    auto xs = std::move(*arg1.as_sCons().p2_);
    auto temp0 = slist<T1>::sCons(
        std::move(x),
        DelListTail(std::move(xs))
    );
    return temp0;
}
template<typename T1>
slist<T1> DelListI(std::uint64_t arg1, slist<T1> arg2) {
    // DelListI i sNil = sNil
    if (arg2.is_sNil()) {
        return slist<T1>::sNil();
    }

    // DelListI i (sCons a sNil) = sNil
    if (arg2.is_sCons()) {
        if (std::move(*arg2.as_sCons().p2_).is_sNil()) {
            return slist<T1>::sNil();
        }
    }

    // DelListI Zero (sCons x xs) = DelListHead (sCons x xs)
    if (arg1 == 0) {
        if (arg2.is_sCons()) {
            auto x = std::move(arg2.as_sCons().p1_);
            auto xs = std::move(*arg2.as_sCons().p2_);
            auto temp0 = slist<T1>::sCons(
                std::move(x),
                std::move(xs)
            );
            return DelListHead(std::move(temp0));
        }
    }

    // DelListI (Suc i) (sCons x xs) = sCons x  (DelListI i xs)
    auto i = arg1 - 1;
    auto x = std::move(arg2.as_sCons().p1_);
    auto xs = std::move(*arg2.as_sCons().p2_);
    auto temp0 = slist<T1>::sCons(
        std::move(x),
        DelListI(std::move(i), std::move(xs))
    );
    return temp0;
}
template<typename T1>
slist<T1> ModifyValue(T1 arg1, T1 arg2, slist<T1> arg3) {
    // ModifyValue a b sNil = sNil
    if (arg3.is_sNil()) {
        return slist<T1>::sNil();
    }

    // ModifyValue a b (sCons x xs) = (if x=a then (sCons b (ModifyValue a b xs)) else (sCons x (ModifyValue a b xs)))
    auto a = std::move(arg1);
    auto b = std::move(arg2);
    auto x = std::move(arg3.as_sCons().p1_);
    auto xs = std::move(*arg3.as_sCons().p2_);
    slist<T1> temp0;
    if (x == a) {
        auto temp1 = slist<T1>::sCons(
            b,
            ModifyValue(std::move(a), b, std::move(xs))
        );
        temp0 = std::move(temp1);
    } else {
        auto temp2 = slist<T1>::sCons(
            std::move(x),
            ModifyValue(std::move(a), std::move(b), std::move(xs))
        );
        temp0 = std::move(temp2);
    }
    return temp0;
}
template<typename T1>
slist<T1> ModifyIndex(std::uint64_t arg1, T1 arg2, slist<T1> arg3) {
    // ModifyIndex n b sNil = sNil
    if (arg3.is_sNil()) {
        return slist<T1>::sNil();
    }

    // ModifyIndex Zero b (sCons x xs) =(sCons b xs)
    if (arg1 == 0) {
        if (arg3.is_sCons()) {
            auto b = std::move(arg2);
            auto xs = std::move(*arg3.as_sCons().p2_);
            auto temp0 = slist<T1>::sCons(
                std::move(b),
                std::move(xs)
            );
            return temp0;
        }
    }

    // ModifyIndex (Suc n) b (sCons x xs) = (sCons x (ModifyIndex n b xs))
    auto n = arg1 - 1;
    auto b = std::move(arg2);
    auto x = std::move(arg3.as_sCons().p1_);
    auto xs = std::move(*arg3.as_sCons().p2_);
    auto temp0 = slist<T1>::sCons(
        std::move(x),
        ModifyIndex(std::move(n), std::move(b), std::move(xs))
    );
    return temp0;
}
template<typename T1>
bool SearchList(T1 arg1, slist<T1> arg2) {
    // SearchList a sNil = False
    if (arg2.is_sNil()) {
        return false;
    }

    // SearchList a (sCons x xs) = (if a=x then True else (SearchList a xs))
    auto a = std::move(arg1);
    auto x = std::move(arg2.as_sCons().p1_);
    auto xs = std::move(*arg2.as_sCons().p2_);
    bool temp0;
    if (a == x) {
        temp0 = true;
    } else {
        temp0 = SearchList(std::move(a), std::move(xs));
    }
    return temp0;
}
template<typename T1>
slist<T1> app(slist<T1> arg1, slist<T1> arg2) {
    // app sNil as =as
    if (arg1.is_sNil()) {
        auto as = std::move(arg2);
        return as;
    }

    // app(sCons a as ) bs= sCons a (app as bs)
    auto a = std::move(arg1.as_sCons().p1_);
    auto as = std::move(*arg1.as_sCons().p2_);
    auto bs = std::move(arg2);
    auto temp0 = slist<T1>::sCons(
        std::move(a),
        app(std::move(as), std::move(bs))
    );
    return temp0;
}
template<typename T1>
slist<T1> Reverse(slist<T1> arg1) {
    // Reverse sNil = sNil
    if (arg1.is_sNil()) {
        return slist<T1>::sNil();
    }

    // Reverse (sCons a as) = app(Reverse as)(sCons a sNil)
    auto a = std::move(arg1.as_sCons().p1_);
    auto as = std::move(*arg1.as_sCons().p2_);
    auto temp0 = Reverse(std::move(as));
    auto temp1 = slist<T1>::sCons(
        std::move(a),
        slist<T1>::sNil()
    );
    return app(std::move(temp0), std::move(temp1));
}

std::uint64_t two_fib(const std::uint64_t &arg1);
std::uint64_t three_fib(const std::uint64_t &arg1);
std::uint64_t four_fib(const std::uint64_t &arg1);
std::uint64_t Jacobsthal(const std::uint64_t &arg1);
std::uint64_t Narayana(const std::uint64_t &arg1);
std::uint64_t Leonardo(const std::uint64_t &arg1);
std::uint64_t Padua(const std::uint64_t &arg1);
std::uint64_t Pell(const std::uint64_t &arg1);
std::uint64_t Lucas(const std::uint64_t &arg1);



template<typename T1>
tree<T1> copy_tree(tree<T1> arg1) {
    // copy_tree (Node left x right) = Node (copy_tree left) x (copy_tree right)
    if (arg1.is_Node()) {
        auto left = std::move(*arg1.as_Node().p1_);
        auto x = std::move(arg1.as_Node().p2_);
        auto right = std::move(*arg1.as_Node().p3_);
        auto temp0 = tree<T1>::Node(
            copy_tree(std::move(left)),
            std::move(x),
            copy_tree(std::move(right))
        );
        return temp0;
    }

    // copy_tree Tip = Tip
    return tree<T1>::Tip();
}

template<typename T1>
std::deque<T1> transtolist(tree<T1> arg1) {
    // transtolist Tip=[]
    if (arg1.is_Tip()) {
        return std::deque<T1>();
    }

    // transtolist (Node left a right) =( a # (transtolist left)@(transtolist right))
    auto left = std::move(*arg1.as_Node().p1_);
    auto a = std::move(arg1.as_Node().p2_);
    auto right = std::move(*arg1.as_Node().p3_);
    auto temp0 = transtolist(std::move(left));
    auto temp1 = transtolist(std::move(right));
    temp0.insert(temp0.end(), temp1.begin(), temp1.end());
    auto temp2 = std::move(temp0);
    temp2.push_front(std::move(a));
    return temp2;
}
template<typename T1>
T1 rightest(tree<T1> arg1) {
    // rightest (Node left x right) = (if right=Tip then x  ...
    auto x = std::move(arg1.as_Node().p2_);
    auto right = std::move(*arg1.as_Node().p3_);
    T1 temp0;
    if (right.is_Tip()) {
        temp0 = std::move(x);
    } else {
        temp0 = rightest(std::move(right));
    }
    return temp0;
}
template<typename T1>
tree<T1> rightestleft(tree<T1> arg1) {
    // rightestleft Tip=Tip
    if (arg1.is_Tip()) {
        return tree<T1>::Tip();
    }

    // rightestleft (Node left x right) =(if right=Tip then left  ...
    auto left = std::move(*arg1.as_Node().p1_);
    auto right = std::move(*arg1.as_Node().p3_);
    tree<T1> temp0;
    if (right.is_Tip()) {
        temp0 = std::move(left);
    } else {
        temp0 = rightestleft(std::move(right));
    }
    return temp0;
}
template<typename T1>
std::deque<T1> sorttree(tree<T1> arg1) {
    // sorttree Tip = []
    if (arg1.is_Tip()) {
        return std::deque<T1>();
    }

    // sorttree (Node Tip a Tip) =[a]
    if (arg1.is_Node()) {
        if (std::move(*arg1.as_Node().p1_).is_Tip()) {
            if (std::move(*arg1.as_Node().p3_).is_Tip()) {
                auto a = std::move(arg1.as_Node().p2_);
                return std::deque<T1>{std::move(a)};
            }
        }
    }

    // sorttree (Node left x right) =(MergeSort (transtolist (Node left x right)))
    auto left = std::move(*arg1.as_Node().p1_);
    auto x = std::move(arg1.as_Node().p2_);
    auto right = std::move(*arg1.as_Node().p3_);
    auto temp1 = tree<T1>::Node(
        std::move(left),
        std::move(x),
        std::move(right)
    );
    auto temp0 = transtolist(std::move(temp1));
    return MergeSort(std::move(temp0));
}

template<typename T1>
tree<T1> deltreeroot(const tree<T1> &arg1) {
    // deltreeroot Tip= Tip
    if (arg1.is_Tip()) {
        return tree<T1>::Tip();
    }

    // deltreeroot ( Node left x right) =(if right= Tip then left else if left= Tip then right else( Node (rightestleft left)(rightest left)right ) )
    auto left = arg1.as_Node().p1();
    auto right = arg1.as_Node().p3();
    tree<T1> temp0;
    if (right.is_Tip()) {
        temp0 = std::move(left);
    } else {
        tree<T1> temp1;
        if (left.is_Tip()) {
            temp1 = std::move(right);
        } else {
            auto temp2 = left;
            auto temp3 = left;
            auto temp4 = tree<T1>::Node(
                rightestleft(std::move(temp2)),
                rightest(std::move(temp3)),
                std::move(right)
            );
            temp1 = std::move(temp4);
        }
        temp0 = std::move(temp1);
    }
    return temp0;
}
template<typename T1>
tree<T1> addtreeroot(const T1 &arg1, const tree<T1> &arg2) {
    // addtreeroot x Tip = Node Tip x Tip
    if (arg2.is_Tip()) {
        auto x = arg1;
        auto temp0 = tree<T1>::Node(
            tree<T1>::Tip(),
            std::move(x),
            tree<T1>::Tip()
        );
        return temp0;
    }

    // addtreeroot x (Node left m Tip) = Node left x (Node Tip m Tip)
    if (arg2.is_Node()) {
        if (arg2.as_Node().p3().is_Tip()) {
            auto x = arg1;
            auto left = arg2.as_Node().p1();
            auto m = arg2.as_Node().p2();
            auto temp0 = tree<T1>::Node(
                tree<T1>::Tip(),
                std::move(m),
                tree<T1>::Tip()
            );
            auto temp1 = tree<T1>::Node(
                std::move(left),
                std::move(x),
                std::move(temp0)
            );
            return temp1;
        }
    }

    // addtreeroot x (Node Tip m right) = Node (Node Tip m Tip) x right
    if (arg2.is_Node()) {
        if (arg2.as_Node().p1().is_Tip()) {
            auto x = arg1;
            auto m = arg2.as_Node().p2();
            auto right = arg2.as_Node().p3();
            auto temp0 = tree<T1>::Node(
                tree<T1>::Tip(),
                std::move(m),
                tree<T1>::Tip()
            );
            auto temp1 = tree<T1>::Node(
                std::move(temp0),
                std::move(x),
                std::move(right)
            );
            return temp1;
        }
    }

    // addtreeroot x (Node left m right) = (Node (Node left m right) x Tip)
    auto x = arg1;
    auto left = arg2.as_Node().p1();
    auto m = arg2.as_Node().p2();
    auto right = arg2.as_Node().p3();
    auto temp0 = tree<T1>::Node(
        std::move(left),
        std::move(m),
        std::move(right)
    );
    auto temp1 = tree<T1>::Node(
        std::move(temp0),
        std::move(x),
        tree<T1>::Tip()
    );
    return temp1;
}

template<typename T1>
bool searchtree1(T1 arg1, tree<T1> arg2) {
    // searchtree1 a Tip=False
    if (arg2.is_Tip()) {
        return false;
    }

    // searchtree1 a (Node left x right) = (a= x \<or> (searchtree1 a left)\<or> (searchtree1 a right))
    auto a = std::move(arg1);
    auto left = std::move(*arg2.as_Node().p1_);
    auto x = std::move(arg2.as_Node().p2_);
    auto right = std::move(*arg2.as_Node().p3_);
    return (a == x) || (searchtree1(a, std::move(left)) || searchtree1(std::move(a), std::move(right)));
}
template<typename T1>
bool searchtree2(T1 arg1, tree<T1> arg2) {
    // searchtree2 a Tip=False
    if (arg2.is_Tip()) {
        return false;
    }

    // searchtree2 a (Node left x right) = ( (searchtree2 a left) \<or> (a=x) \<or>  (searchtree2 a right))
    auto a = std::move(arg1);
    auto left = std::move(*arg2.as_Node().p1_);
    auto x = std::move(arg2.as_Node().p2_);
    auto right = std::move(*arg2.as_Node().p3_);
    return searchtree2(a, std::move(left)) || ((a == x) || searchtree2(std::move(a), std::move(right)));
}
template<typename T1>
bool searchtree3(T1 arg1, tree<T1> arg2) {
    // searchtree3 a Tip=False
    if (arg2.is_Tip()) {
        return false;
    }

    // searchtree3 a (Node left x right) = ( (searchtree3 a left)\<or> (searchtree3 a right) \<or> (a=x) )
    auto a = std::move(arg1);
    auto left = std::move(*arg2.as_Node().p1_);
    auto x = std::move(arg2.as_Node().p2_);
    auto right = std::move(*arg2.as_Node().p3_);
    return searchtree3(a, std::move(left)) || (searchtree3(a, std::move(right)) || (a == x));
}
template<typename T1>
tree<T1> inserttree(T1 arg1, tree<T1> arg2) {
    // inserttree a Tip= Node Tip a Tip
    if (arg2.is_Tip()) {
        auto a = std::move(arg1);
        auto temp0 = tree<T1>::Node(
            tree<T1>::Tip(),
            std::move(a),
            tree<T1>::Tip()
        );
        return temp0;
    }

    // inserttree a (Node left x right) = (if a\<le>x then (Node (inserttree a left) x right)  ...
    auto a = std::move(arg1);
    auto left = std::move(*arg2.as_Node().p1_);
    auto x = std::move(arg2.as_Node().p2_);
    auto right = std::move(*arg2.as_Node().p3_);
    tree<T1> temp0;
    if (a <= x) {
        auto temp1 = tree<T1>::Node(
            inserttree(std::move(a), std::move(left)),
            std::move(x),
            std::move(right)
        );
        temp0 = std::move(temp1);
    } else {
        auto temp2 = tree<T1>::Node(
            std::move(left),
            std::move(x),
            inserttree(std::move(a), std::move(right))
        );
        temp0 = std::move(temp2);
    }
    return temp0;
}
template<typename T1>
tree<T1> deltree(T1 arg1, tree<T1> arg2) {
    // deltree a Tip = Tip
    if (arg2.is_Tip()) {
        return tree<T1>::Tip();
    }

    // deltree a (Node left x right) =( if a=x then(deltreeroot(Node left x right)) ...
    auto a = std::move(arg1);
    auto left = std::move(*arg2.as_Node().p1_);
    auto x = std::move(arg2.as_Node().p2_);
    auto right = std::move(*arg2.as_Node().p3_);
    tree<T1> temp0;
    if (a == x) {
        auto temp1 = tree<T1>::Node(
            std::move(left),
            std::move(x),
            std::move(right)
        );
        temp0 = deltreeroot(std::move(temp1));
    } else {
        tree<T1> temp2;
        if (a < x) {
            auto temp3 = tree<T1>::Node(
                deltree(std::move(a), std::move(left)),
                std::move(x),
                std::move(right)
            );
            temp2 = std::move(temp3);
        } else {
            auto temp4 = tree<T1>::Node(
                std::move(left),
                std::move(x),
                deltree(std::move(a), std::move(right))
            );
            temp2 = std::move(temp4);
        }
        temp0 = std::move(temp2);
    }
    return temp0;
}
template<typename T1>
tree<T1> changetree(T1 arg1, T1 arg2, tree<T1> arg3) {
    // changetree a b Tip = Tip
    if (arg3.is_Tip()) {
        return tree<T1>::Tip();
    }

    // changetree a b (Node left x right) = ( if (a=x) then (Node left b right) ...
    auto a = std::move(arg1);
    auto b = std::move(arg2);
    auto left = std::move(*arg3.as_Node().p1_);
    auto x = std::move(arg3.as_Node().p2_);
    auto right = std::move(*arg3.as_Node().p3_);
    tree<T1> temp0;
    if (a == x) {
        auto temp1 = tree<T1>::Node(
            std::move(left),
            std::move(b),
            std::move(right)
        );
        temp0 = std::move(temp1);
    } else {
        tree<T1> temp2;
        if (a < x) {
            auto temp3 = tree<T1>::Node(
                changetree(std::move(a), std::move(b), std::move(left)),
                std::move(x),
                std::move(right)
            );
            temp2 = std::move(temp3);
        } else {
            auto temp4 = tree<T1>::Node(
                std::move(left),
                std::move(x),
                changetree(std::move(a), std::move(b), std::move(right))
            );
            temp2 = std::move(temp4);
        }
        temp0 = std::move(temp2);
    }
    return temp0;
}





}


namespace defi_hand{
// fixed
template<typename T1>
slist<T1> AddListHead(const T1 &arg1, const slist<T1> &arg2) {
    // AddListHead a xs = sCons a  xs
    return slist<T1>::sCons(
        arg1,
        arg2
    );
}
// fixed
template<typename T1>
slist<T1> AddListTail(T1 arg1, slist<T1> arg2) {
    // AddListTail a sNil =sCons a sNil
    if (arg2.is_sNil()) {
        return slist<T1>::sCons(
            arg1,
            slist<T1>::sNil()
        );
    }

    // AddListTail a (sCons x xs) = sCons x  (AddListTail a xs )
    return slist<T1>::sCons(
        arg2.as_sCons().p1_,
        AddListTail(std::move(arg1), std::move(*arg2.as_sCons().p2_))
    );
}
// fixed
template<typename T1>
slist<T1> AddListI(std::uint64_t arg1, T1 arg2, slist<T1> arg3) {
    // AddListI i a sNil = sCons a sNil
    if (arg3.is_sNil()) {
        return slist<T1>::sCons(
            arg2,
            slist<T1>::sNil()
        );
    }

    // AddListI Zero a (sCons x xs) = AddListHead a (sCons x xs)
    if (arg1 == 0) {
        if (arg3.is_sCons()) {
            auto temp1 = slist<T1>::sCons(
                std::move(arg3.as_sCons().p1_),
                std::move(*arg3.as_sCons().p2_)
            );
            return AddListHead(std::move(arg2), std::move(temp1));
        }
    }

    // AddListI (Suc i) a (sCons x xs) = sCons x  (AddListI i a xs)
    auto temp0 = slist<T1>::sCons(
        std::move(arg3.as_sCons().p1_),
        AddListI(arg1 - 1, std::move(arg2), std::move(*arg3.as_sCons().p2_))
    );
    return temp0;
}
// fixed
template<typename T1>
slist<T1> DelListHead(const slist<T1> &arg1) {
    // DelListHead (sCons x xs) = xs
    if (arg1.is_sCons()) {
        return arg1.as_sCons().p2();
    }

    // DelListHead sNil = sNil
    return slist<T1>::sNil();
}
// fixed
template<typename T1>
slist<T1> DelListTail(slist<T1> arg1) {
    // DelListTail sNil = sNil
    if (arg1.is_sNil()) {
        return slist<T1>::sNil();
    }

    // DelListTail (sCons a sNil) = sNil
    if (arg1.is_sCons()) {
        if (std::move(*arg1.as_sCons().p2_).is_sNil()) {
            return slist<T1>::sNil();
        }
    }

    // DelListTail (sCons x xs) =  sCons x (DelListTail xs)
    auto xs = std::move(*arg1.as_sCons().p2_);
    return slist<T1>::sCons(
        std::move(arg1.as_sCons().p1_),
        DelListTail(std::move(xs))
    );
}
// fixed
template<typename T1>
slist<T1> DelListI(std::uint64_t arg1, slist<T1> arg2) {
    // DelListI i sNil = sNil
    if (arg2.is_sNil()) {
        return slist<T1>::sNil();
    }

    // DelListI i (sCons a sNil) = sNil
    if (arg2.is_sCons()) {
        if (std::move(*arg2.as_sCons().p2_).is_sNil()) {
            return slist<T1>::sNil();
        }
    }

    // DelListI Zero (sCons x xs) = DelListHead (sCons x xs)
    if (arg1 == 0) {
        if (arg2.is_sCons()) {
            auto temp0 = slist<T1>::sCons(
                std::move(arg2.as_sCons().p1_),
                std::move(*arg2.as_sCons().p2_)
            );
            return DelListHead(std::move(temp0));
        }
    }

    // DelListI (Suc i) (sCons x xs) = sCons x  (DelListI i xs)
    auto temp0 = slist<T1>::sCons(
        std::move(arg2.as_sCons().p1_),
        DelListI(std::move(arg1 - 1), std::move(*arg2.as_sCons().p2_))
    );
    return temp0;
}
// fixed
template<typename T1>
slist<T1> ModifyValue(T1 arg1, T1 arg2, slist<T1> arg3) {
    // ModifyValue a b sNil = sNil
    if (arg3.is_sNil()) {
        return slist<T1>::sNil();
    }

    // ModifyValue a b (sCons x xs) = (if x=a then (sCons b (ModifyValue a b xs)) else (sCons x (ModifyValue a b xs)))
    auto x = std::move(arg3.as_sCons().p1_);
    auto a = std::move(arg1);
    auto b = std::move(arg2);
    auto xs = std::move(*arg3.as_sCons().p2_);
    slist<T1> temp0;
    if (x == a) {
        auto temp1 = slist<T1>::sCons(
            b,
            ModifyValue(std::move(a), b, std::move(xs))
        );
        temp0 = std::move(temp1);
    } else {
        auto temp2 = slist<T1>::sCons(
            std::move(x),
            ModifyValue(std::move(a), std::move(b), std::move(xs))
        );
        temp0 = std::move(temp2);
    }
    return temp0;
}
// fixed
template<typename T1>
slist<T1> ModifyIndex(std::uint64_t arg1, T1 arg2, slist<T1> arg3) {
    // ModifyIndex n b sNil = sNil
    if (arg3.is_sNil()) {
        return slist<T1>::sNil();
    }

    // ModifyIndex Zero b (sCons x xs) =(sCons b xs)
    if (arg1 == 0) {
        if (arg3.is_sCons()) {
            return slist<T1>::sCons(
                arg2,
                *arg3.as_sCons().p2_
            );
        }
    }

    // ModifyIndex (Suc n) b (sCons x xs) = (sCons x (ModifyIndex n b xs))
    auto temp0 = slist<T1>::sCons(
        arg3.as_sCons().p1_,
        ModifyIndex(std::move(arg1 - 1), std::move(arg2), std::move(*arg3.as_sCons().p2_))
    );
    return temp0;
}
// fixed
template<typename T1>
bool SearchList(T1 arg1, slist<T1> arg2) {
    // SearchList a sNil = False
    if (arg2.is_sNil()) {
        return false;
    }

    // SearchList a (sCons x xs) = (if a=x then True else (SearchList a xs))
    bool temp0;
    if (arg1 == arg2.as_sCons().p1_) {
        temp0 = true;
    } else {
        temp0 = SearchList(std::move(arg1), std::move(*arg2.as_sCons().p2_));
    }
    return temp0;
}
// fixed
template<typename T1>
slist<T1> app(slist<T1> arg1, slist<T1> arg2) {
    // app sNil as =as
    if (arg1.is_sNil()) {
        return arg2;
    }

    // app(sCons a as ) bs= sCons a (app as bs)
    return slist<T1>::sCons(
        arg1.as_sCons().p1_,
        app(std::move(*arg1.as_sCons().p2_), std::move(arg2))
    );
}
//fixed
template<typename T1>
slist<T1> Reverse(slist<T1> arg1) {
    // Reverse sNil = sNil
    if (arg1.is_sNil()) {
        return slist<T1>::sNil();
    }

    // Reverse (sCons a as) = app(Reverse as)(sCons a sNil)
    auto temp0 = Reverse(std::move(*arg1.as_sCons().p2_));
    auto temp1 = slist<T1>::sCons(
        arg1.as_sCons().p1_,
        slist<T1>::sNil()
    );
    return app(std::move(temp0), std::move(temp1));
}


std::uint64_t two_fib(const std::uint64_t &arg1);
std::uint64_t three_fib(const std::uint64_t &arg1);
std::uint64_t four_fib(const std::uint64_t &arg1);
std::uint64_t Jacobsthal(const std::uint64_t &arg1);
std::uint64_t Narayana(const std::uint64_t &arg1);
std::uint64_t Leonardo(const std::uint64_t &arg1);
std::uint64_t Padua(const std::uint64_t &arg1);
std::uint64_t Pell(const std::uint64_t &arg1);
std::uint64_t Lucas(const std::uint64_t &arg1);




// fixed
template<typename T1>
bool searchtree1(T1 arg1, tree<T1> arg2) {
    // searchtree1 a Tip=False
    if (arg2.is_Tip()) {
        return false;
    }

    // searchtree1 a (Node left x right) = (a= x \<or> (searchtree1 a left)\<or> (searchtree1 a right))
    auto left = std::move(*arg2.as_Node().p1_);
    auto right = std::move(*arg2.as_Node().p3_);
    return (arg1 == arg2.as_Node().p2_) || (searchtree1(arg1, std::move(left)) || searchtree1(std::move(arg1), std::move(right)));
}

template<typename T1>
bool searchtree2(const T1 &arg1, const tree<T1> &arg2) {
    // searchtree2 a Tip=False
    if (arg2.is_Tip()) {
        return false;
    }

    // searchtree2 a ( Node left x right) = ( (searchtree2 a left) \<or> (a=x) \<or>  (searchtree2 a right))
    auto a = arg1;
    auto left = arg2.as_Node().p1();
    auto x = arg2.as_Node().p2();
    auto right = arg2.as_Node().p3();
    return searchtree2(a, std::move(left)) || ((a == x) || searchtree2(std::move(a), std::move(right)));
}

template<typename T1>
bool searchtree3(const T1 &arg1, const tree<T1> &arg2) {
    auto impl = [&]() -> bool {
        // searchtree3 a Tip=False
        if (arg2.is_Tip()) {
            return false;
        }

        // searchtree3 a ( Node left x right) = ( (searchtree3 a left)\<or> (searchtree3 a right) \<or> (a=x) )
        auto a = arg1;
        auto left = arg2.as_Node().p1();
        auto x = arg2.as_Node().p2();
        auto right = arg2.as_Node().p3();
        return searchtree3(a, std::move(left)) || (searchtree3(a, std::move(right)) || (a == x));
    };

    static std::map<std::tuple<T1, tree<T1>>, bool> cache;
    auto args = std::make_tuple(arg1, arg2);
    auto it = cache.find(args);
    return it != cache.end() ? it->second : (cache.emplace(std::move(args), impl()).first->second);
}
//fixed
template<typename T1>
tree<T1> inserttree(T1 arg1, tree<T1> arg2) {
    // inserttree a Tip= Node Tip a Tip
    if (arg2.is_Tip()) {
        auto a = std::move(arg1);
        auto temp0 = tree<T1>::Node(
            tree<T1>::Tip(),
            a,
            tree<T1>::Tip()
        );
        return temp0;
    }

    // inserttree a ( Node left x right) = (if a\<le>x then ( Node (inserttree a left) x right)  ...
    auto left = std::move(*arg2.as_Node().p1_);
    auto right = std::move(*arg2.as_Node().p3_);
    tree<T1> temp0;
    if (arg1 <= arg2.as_Node().p2_) {
        auto temp1 = tree<T1>::Node(
            inserttree(std::move(arg1), std::move(left)),
            arg2.as_Node().p2_,
            std::move(right)
        );
        temp0 = std::move(temp1);
    } else {
        auto temp2 = tree<T1>::Node(
            std::move(left),
            arg2.as_Node().p2_,
            inserttree(std::move(arg1), std::move(right))
        );
        temp0 = std::move(temp2);
    }
    return temp0;
}

template<typename T1>
T1 rightest(tree<T1> arg1) {
    // rightest ( Node left x right) = (if right= Tip then x  ...
    auto x = std::move(arg1.as_Node().p2_);
    auto right = std::move(*arg1.as_Node().p3_);
    T1 temp0;
    if (right.is_Tip()) {
        temp0 = std::move(x);
    } else {
        temp0 = rightest(std::move(right));
    }
    return temp0;
}

template<typename T1>
tree<T1> rightestleft(tree<T1> arg1) {
    // rightestleft Tip= Tip
    if (arg1.is_Tip()) {
        return tree<T1>::Tip();
    }

    // rightestleft ( Node left x right) =(if right= Tip then left  ...
    auto left = std::move(*arg1.as_Node().p1_);
    auto right = std::move(*arg1.as_Node().p3_);
    tree<T1> temp0;
    if (right.is_Tip()) {
        temp0 = std::move(left);
    } else {
        temp0 = rightestleft(std::move(right));
    }
    return temp0;
}
//fixed
template<typename T1>
tree<T1> deltreeroot(const tree<T1> &arg1) {
    // deltreeroot Tip= Tip
    if (arg1.is_Tip()) {
        return tree<T1>::Tip();
    }

    // deltreeroot ( Node left x right) =(if right= Tip then left else if left= Tip then right else( Node (rightestleft left)(rightest left)right ) )
    auto left = arg1.as_Node().p1();
    auto right = arg1.as_Node().p3();
    tree<T1> temp0;
    if (right.is_Tip()) {
        temp0 = std::move(left);
    } else {
        tree<T1> temp1;
        if (left.is_Tip()) {
            temp1 = std::move(right);
        } else {
            auto temp2 = left;
            auto temp3 = left;
            auto temp4 = tree<T1>::Node(
                rightestleft(std::move(temp2)),
                rightest(std::move(temp3)),
                std::move(right)
            );
            temp1 = std::move(temp4);
        }
        temp0 = std::move(temp1);
    }
    return temp0;
}

//fixed
template<typename T1>
tree<T1> addtreeroot(const T1 &arg1, const tree<T1> &arg2) {
    // addtreeroot x Tip = Node Tip x Tip
    if (arg2.is_Tip()) {
        auto x = arg1;
        auto temp0 = tree<T1>::Node(
            tree<T1>::Tip(),
            x,
            tree<T1>::Tip()
        );
        return temp0;
    }

    // addtreeroot x (Node left m Tip) = Node left x (Node Tip m Tip)
    if (arg2.is_Node()) {
        if (arg2.as_Node().p3().is_Tip()) {
            auto temp0 = tree<T1>::Node(
                tree<T1>::Tip(),
                arg2.as_Node().p2(),
                tree<T1>::Tip()
            );
            auto temp1 = tree<T1>::Node(
                arg2.as_Node().p1(),
                arg1,
                temp0
            );
            return temp1;
        }
    }

    // addtreeroot x (Node Tip m right) = Node (Node Tip m Tip) x right
    if (arg2.is_Node()) {
        if (arg2.as_Node().p1().is_Tip()) {
            auto temp0 = tree<T1>::Node(
                tree<T1>::Tip(),
                arg2.as_Node().p2(),
                tree<T1>::Tip()
            );
            auto temp1 = tree<T1>::Node(
                temp0,
                arg1,
                arg2.as_Node().p3()
            );
            return temp1;
        }
    }

    // addtreeroot x (Node left m right) = (Node (Node left m right) x Tip)
    auto temp0 = tree<T1>::Node(
        arg2.as_Node().p1(),
        arg2.as_Node().p2(),
        arg2.as_Node().p3()
    );
    auto temp1 = tree<T1>::Node(
        temp0,
        arg1,
        tree<T1>::Tip()
    );
    return temp1;
}

//fixed
template<typename T1>
tree<T1> deltree(T1 arg1, tree<T1> arg2) {
    // deltree a Tip = Tip
    if (arg2.is_Tip()) {
        return tree<T1>::Tip();
    }

    // deltree a ( Node left x right) =( if a=x then(deltreeroot( Node left x right)) ...
    auto left = std::move(*arg2.as_Node().p1_);
    auto right = std::move(*arg2.as_Node().p3_);
    tree<T1> temp0;
    if (arg1 == arg2.as_Node().p2_) {
        auto temp1 = tree<T1>::Node(
            std::move(left),
            arg2.as_Node().p2_,
            std::move(right)
        );
        temp0 = deltreeroot(std::move(temp1));
    } else {
        tree<T1> temp2;
        if (arg1 < arg2.as_Node().p2_) {
            auto temp3 = tree<T1>::Node(
                deltree(std::move(arg1), std::move(left)),
                arg2.as_Node().p2_,
                right
            );
            temp2 = std::move(temp3);
        } else {
            auto temp4 = tree<T1>::Node(
                left,
                arg2.as_Node().p2_,
                deltree(std::move(arg1), std::move(right))
            );
            temp2 = std::move(temp4);
        }
        temp0 = std::move(temp2);
    }
    return temp0;
}
//fixed
template<typename T1>
tree<T1> changetree(T1 arg1, T1 arg2, tree<T1> arg3) {
    // changetree a b Tip = Tip
    if (arg3.is_Tip()) {
        return tree<T1>::Tip();
    }

    // changetree a b ( Node left x right) = ( if (a=x) then ( Node left b right) ...
    auto left = std::move(*arg3.as_Node().p1_);
    auto right = std::move(*arg3.as_Node().p3_);
    tree<T1> temp0;
    if (arg1 == arg3.as_Node().p2_) {
        auto temp1 = tree<T1>::Node(
            left,
            arg2,
            right
        );
        temp0 = std::move(temp1);
    } else {
        tree<T1> temp2;
        if (arg1 < arg3.as_Node().p2_) {
            auto temp3 = tree<T1>::Node(
                changetree(std::move(arg1), std::move(arg2), std::move(left)),
                arg3.as_Node().p2_,
                right
            );
            temp2 = std::move(temp3);
        } else {
            auto temp4 = tree<T1>::Node(
                left,
                arg3.as_Node().p2_,
                changetree(std::move(arg1), std::move(arg2), std::move(right))
            );
            temp2 = std::move(temp4);
        }
        temp0 = std::move(temp2);
    }
    return temp0;
}


}




