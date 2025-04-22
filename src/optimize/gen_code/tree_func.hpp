#pragma once
#include "datatype.hpp"
#include "func_need.hpp"


namespace tree_raw{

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
    bool searchtree1(T1 arg1, tree<T1> arg2) {
        // searchtree1 a Tip = False
        if (arg2.is_Tip()) {
            return false;
        }
    
        // searchtree1 a (Node left x right) = (a= x \<or> (searchtree1 a left)\<or> (searchtree1 a right))
        auto a = arg1;
        auto left = arg2.as_Node().p1();
        auto x = arg2.as_Node().p2();
        auto right = arg2.as_Node().p3();
        return (a == x) || (searchtree1(a, left) || searchtree1(a, right));
    }
    
    template<typename T1>
    bool searchtree2(T1 arg1, tree<T1> arg2) {
        // searchtree2 a Tip = False
        if (arg2.is_Tip()) {
            return false;
        }
    
        // searchtree2 a (Node left x right) = ( (searchtree2 a left) \<or> (a=x) \<or>  (searchtree2 a right))
        auto a = arg1;
        auto left = arg2.as_Node().p1();
        auto x = arg2.as_Node().p2();
        auto right = arg2.as_Node().p3();
        return searchtree2(a, left) || ((a == x) || searchtree2(a, right));
    }
    
    template<typename T1>
    bool searchtree3(T1 arg1, tree<T1> arg2) {
        // searchtree3 a Tip = False
        if (arg2.is_Tip()) {
            return false;
        }
    
        // searchtree3 a (Node left x right) = ( (searchtree3 a left)\<or> (searchtree3 a right) \<or> (a=x) )
        auto a = arg1;
        auto left = arg2.as_Node().p1();
        auto x = arg2.as_Node().p2();
        auto right = arg2.as_Node().p3();
        return searchtree3(a, left) || (searchtree3(a, right) || (a == x));
    }
    
    template<typename T1>
    tree<T1> inserttree(T1 arg1, tree<T1> arg2) {
        // inserttree a Tip = Node Tip a Tip
        if (arg2.is_Tip()) {
            auto a = arg1;
            auto temp0 = tree<T1>::Node(
                tree<T1>::Tip(),
                a,
                tree<T1>::Tip()
            );
            return temp0;
        }
    
        // inserttree a (Node left x right) = (if a\<le>x then (Node (inserttree a left) x right)  ...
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
    std::deque<T1> transtolist(tree<T1> arg1) {
        // transtolist Tip = []
        if (arg1.is_Tip()) {
            return std::deque<T1>();
        }
    
        // transtolist (Node left a right) =( a # (transtolist left)@(transtolist right))
        auto left = arg1.as_Node().p1();
        auto a = arg1.as_Node().p2();
        auto right = arg1.as_Node().p3();
        auto temp0 = transtolist(left);
        auto temp1 = transtolist(right);
        temp0.insert(temp0.end(), temp1.begin(), temp1.end());
        auto temp2 = temp0;
        temp2.push_front(a);
        return temp2;
    }
    
    template<typename T1>
    T1 rightest(tree<T1> arg1) {
        // rightest (Node left x right) = (if right=Tip then x  ...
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
    tree<T1> delRightest(tree<T1> arg1) {
        // delRightest (Node left x Tip) = left
        if (arg1.is_Node()) {
            if (arg1.as_Node().p3().is_Tip()) {
                auto left = arg1.as_Node().p1();
                return left;
            }
        }
    
        // delRightest (Node left x right) = Node left x (delRightest right)
        if (arg1.is_Node()) {
            auto left = arg1.as_Node().p1();
            auto x = arg1.as_Node().p2();
            auto right = arg1.as_Node().p3();
            auto temp0 = tree<T1>::Node(
                left,
                x,
                delRightest(right)
            );
            return temp0;
        }
    
        // delRightest Tip = Tip
        return tree<T1>::Tip();
    }
    
    template<typename T1>
    tree<T1> rightestleft(tree<T1> arg1) {
        // rightestleft Tip = Tip
        if (arg1.is_Tip()) {
            return tree<T1>::Tip();
        }
    
        // rightestleft (Node left x right) =(if right=Tip then left  ...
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
        // deltreeroot Tip = Tip
        if (arg1.is_Tip()) {
            return tree<T1>::Tip();
        }
    
        // deltreeroot (Node left x right) =(if right=Tip  ...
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
                    delRightest(left),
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
                    left,
                    x,
                    temp0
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
    tree<T1> deltree(T1 arg1, tree<T1> arg2) {
        // deltree a Tip = Tip
        if (arg2.is_Tip()) {
            return tree<T1>::Tip();
        }
    
        // deltree a (Node left x right) =( if a=x then(deltreeroot(Node left x right)) ...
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
    
        // changetree a b (Node left x right) = ( if (a=x) then (Node left b right) ...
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
    
    template<typename T1>
    std::deque<T1> sorttree(tree<T1> arg1) {
        // sorttree Tip = []
        if (arg1.is_Tip()) {
            return std::deque<T1>();
        }
    
        // sorttree (Node Tip a Tip) =[a]
        if (arg1.is_Node()) {
            if (arg1.as_Node().p1().is_Tip()) {
                if (arg1.as_Node().p3().is_Tip()) {
                    auto a = arg1.as_Node().p2();
                    return std::deque<T1>{a};
                }
            }
        }
    
        // sorttree (Node left x right) =(MergeSort (transtolist (Node left x right)))
        auto left = arg1.as_Node().p1();
        auto x = arg1.as_Node().p2();
        auto right = arg1.as_Node().p3();
        auto temp0 = tree<T1>::Node(
            left,
            x,
            right
        );
        return MergeSort(transtolist(temp0));
    }
    
}



namespace tree_after{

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
    bool searchtree1(T1 arg1, tree<T1> arg2) {
        // searchtree1 a Tip = False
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
        // searchtree2 a Tip = False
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
        // searchtree3 a Tip = False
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
        // inserttree a Tip = Node Tip a Tip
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
    std::deque<T1> transtolist(tree<T1> arg1) {
        // transtolist Tip = []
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
    tree<T1> delRightest(tree<T1> arg1) {
        // delRightest (Node left x Tip) = left
        if (arg1.is_Node()) {
            if (std::move(*arg1.as_Node().p3_).is_Tip()) {
                auto left = std::move(*arg1.as_Node().p1_);
                return left;
            }
        }
    
        // delRightest (Node left x right) = Node left x (delRightest right)
        if (arg1.is_Node()) {
            auto left = std::move(*arg1.as_Node().p1_);
            auto x = std::move(arg1.as_Node().p2_);
            auto right = std::move(*arg1.as_Node().p3_);
            auto temp0 = tree<T1>::Node(
                std::move(left),
                std::move(x),
                delRightest(std::move(right))
            );
            return temp0;
        }
    
        // delRightest Tip = Tip
        return tree<T1>::Tip();
    }
    
    template<typename T1>
    tree<T1> rightestleft(tree<T1> arg1) {
        // rightestleft Tip = Tip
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
    tree<T1> deltreeroot(tree<T1> arg1) {
        // deltreeroot Tip = Tip
        if (arg1.is_Tip()) {
            return tree<T1>::Tip();
        }
    
        // deltreeroot (Node left x right) =(if right=Tip  ...
        auto left = std::move(*arg1.as_Node().p1_);
        auto right = std::move(*arg1.as_Node().p3_);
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
                    delRightest(std::move(temp2)),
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
    tree<T1> addtreeroot(T1 arg1, tree<T1> arg2) {
        // addtreeroot x Tip = Node Tip x Tip
        if (arg2.is_Tip()) {
            auto x = std::move(arg1);
            auto temp0 = tree<T1>::Node(
                tree<T1>::Tip(),
                std::move(x),
                tree<T1>::Tip()
            );
            return temp0;
        }
    
        // addtreeroot x (Node left m Tip) = Node left x (Node Tip m Tip)
        if (arg2.is_Node()) {
            if (std::move(*arg2.as_Node().p3_).is_Tip()) {
                auto x = std::move(arg1);
                auto left = std::move(*arg2.as_Node().p1_);
                auto m = std::move(arg2.as_Node().p2_);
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
            if (std::move(*arg2.as_Node().p1_).is_Tip()) {
                auto x = std::move(arg1);
                auto m = std::move(arg2.as_Node().p2_);
                auto right = std::move(*arg2.as_Node().p3_);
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
        auto x = std::move(arg1);
        auto left = std::move(*arg2.as_Node().p1_);
        auto m = std::move(arg2.as_Node().p2_);
        auto right = std::move(*arg2.as_Node().p3_);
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
        auto temp0 = tree<T1>::Node(
            std::move(left),
            std::move(x),
            std::move(right)
        );
        return MergeSort(transtolist(std::move(temp0)));
    }
    
    
}



