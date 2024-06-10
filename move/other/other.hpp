#include <cstdint>
#include <cstdlib>
#include <list>
#include <memory>
#include <variant>
#include <deque>
#include <functional>
#include <map>
#include <optional>
// using namespace std;


template<typename T1>
class newTree {
    struct _newLeaf {
        _newLeaf() {}
        _newLeaf(const _newLeaf& other){ }
        _newLeaf(_newLeaf&& other) noexcept{ }
        bool operator<(const _newLeaf &) const { return false; }
        _newLeaf& operator=(const _newLeaf& other) { return *this; }
        _newLeaf& operator=(_newLeaf&& other) noexcept { return *this; }
    };
    struct _newNode {
        std::shared_ptr<newTree<T1>> p1_;
        std::list<T1> p2_;
        std::shared_ptr<newTree<T1>> p3_;

        newTree<T1> p1() const { return *p1_; }
        const std::list<T1> &p2() const { return p2_; }
        newTree<T1> p3() const { return *p3_; }


        _newNode(const newTree<T1> &p1, const std::list<T1> &p2, const newTree<T1> &p3 )
            :p1_(std::make_shared<newTree<T1>>(p1))
            ,p2_(p2)
            ,p3_(std::make_shared<newTree<T1>>(p3))
        {}
        _newNode(const _newNode& other)
            :p1_(std::make_shared<newTree<T1>>(*other.p1_))
            ,p2_(other.p2_)
            ,p3_(std::make_shared<newTree<T1>>(*other.p3_))
        {}
        _newNode(_newNode&& other) noexcept 
            :p1_(std::move(other.p1_))
            ,p2_(std::move(other.p2_))
            ,p3_(std::move(other.p3_))
        { }

        bool operator<(const _newNode &rhs) const {
            return std::tie(*p1_, p2_, *p3_) < std::tie(*rhs.p1_, rhs.p2_, *rhs.p3_);
        }
        _newNode& operator=(const _newNode& other){ 
            if(this != &other){ 
                p1_.reset();
                p1_ = std::make_shared<newTree<T1>>(*other.p1_);
                p2_ = other.p2_; 
                p3_.reset();
                p3_ = std::make_shared<newTree<T1>>(*other.p3_);
            } 
            return *this; 
        } 
        _newNode& operator=(_newNode&& other) noexcept {
            if(this != &other) {
                p1_ = std::move(other.p1_);
                p2_ = std::move(other.p2_);
                p3_ = std::move(other.p3_);
            }
            return *this;
        }
    };



  public:
    std::variant<_newLeaf, _newNode> value_;
    newTree(const std::variant<_newLeaf, _newNode> &value) : value_(value) {}
    //深拷贝构造函数
    newTree(const newTree<T1>& other) { 
        if(std::holds_alternative<_newLeaf>(other.value_)){ 
            const _newLeaf& other_node = std::get<_newLeaf>(other.value_); 
            value_ = other_node;
        } 
        if(std::holds_alternative<_newNode>(other.value_)){ 
            const _newNode& other_node = std::get<_newNode>(other.value_); 
            value_ = other_node;
        } 
    } 
    //移动构造函数
    newTree(newTree<T1>&& other){
        if(std::holds_alternative<_newLeaf>(other.value_)){ 
            _newLeaf& other_node = std::get<_newLeaf>(other.value_); 
            value_ = std::move(other_node);
        } 
        if(std::holds_alternative<_newNode>(other.value_)){ 
            _newNode& other_node = std::get<_newNode>(other.value_); 
            value_ = std::move(other_node);
        } 
    }

    static newTree<T1> new_newLeaf() {
        return newTree<T1> ( _newLeaf (  ) );
    }
    static newTree<T1> new_newNode(const newTree<T1> &p1, const std::list<T1> &p2, const newTree<T1> &p3) {
        return newTree<T1> ( _newNode ( p1, p2, p3 ) );
    }

    bool is_newLeaf() const { return std::holds_alternative<_newLeaf>(value_); }
    bool is_newNode() const { return std::holds_alternative<_newNode>(value_); }
    const _newNode &as_newNode() const { return std::get<_newNode>(value_); }

    bool operator<(const newTree<T1> &rhs) const { return value_ < rhs.value_; }
    newTree<T1>& operator=(newTree<T1>&& other) noexcept {
        if(this != &other){
            if(std::holds_alternative<_newLeaf>(other)){
                _newLeaf& other_value = std::get<_newLeaf>(other.value_);
                value_ = std::move(other_value);
            }
            if(std::holds_alternative<_newNode>(other)){
                _newNode& other_value = std::get<_newNode>(other.value_);
                value_ = std::move(other_value);
            }
        }
        return *this;
    }
    //拷贝赋值运算符
    newTree<T1>& operator=(const newTree<T1>& other){ 
        if(this != &other){ 
            if(std::holds_alternative<_newLeaf>(other.value_)){ 
                const _newLeaf& other_node = std::get<_newLeaf>(other.value_); 
                value_ = other.value_; 
            } 
            if(std::holds_alternative<_newNode>(other.value_)){ 
                const _newNode& other_node = std::get<_newNode>(other.value_); 
                value_ = other.value_; 
            } 
        } 
        return *this; 
    }

};

namespace other_raw{

std::optional<std::uint64_t> bs(std::uint64_t arg1, std::deque<std::uint64_t> arg2) {
    // bs x [] = None
    if (arg2.empty()) {
        return std::optional<std::uint64_t>();
    }

    // bs x [y] = If (x = y) (Some 0) None
    if (arg2.size() == 1) {
        auto y = arg2[0];
        std::optional<std::uint64_t> temp0;
        if (arg1 == y) {
            temp0 = std::make_optional<std::uint64_t>(0);
        } else {
            temp0 = std::optional<std::uint64_t>();
        }
        return temp0;
    }

    // bs x ys = (let m = (length ys) div 2 in ...
    auto temp0 = arg2.size() / 2;
    auto m = temp0;
    auto temp2 = arg2;
    auto temp1 = temp2[m];
    auto y = temp1;
    std::optional<std::uint64_t> temp3;
    if (y == arg1) {
        temp3 = std::make_optional<std::uint64_t>(m);
    } else {
        std::optional<std::uint64_t> temp4;
        if (y < arg1) {
            auto temp5 = ([&] {
                auto temp6 = bs(arg1, std::deque<std::uint64_t>(arg2.begin() + m + 1, arg2.end()));

                // Some n \<Rightarrow> Some (m + n + 1)
                if (temp6.has_value()) {
                    auto n = temp6.value();
                    return std::make_optional<std::uint64_t>((m + n) + 1);
                }

                // None \<Rightarrow> None
                return std::optional<std::uint64_t>();
            })();
            temp4 = temp5;
        } else {
            temp4 = bs(arg1, std::deque<std::uint64_t>(arg2.begin(), arg2.begin() + m));
        }
        temp3 = temp4;
    }
    return temp3;
}

std::uint64_t fib(std::uint64_t arg1) {
    // fib 0 = 1
    if (arg1 == 0) {
        return 1;
    }

    // fib (Suc 0) = 1
    if (arg1 != 0) {
        if (arg1 - 1 == 0) {
            return 1;
        }
    }

    // fib n = (fib (n - 1)) + (fib (n - 2))
    return fib(arg1 - 1) + fib(arg1 - 2);
}

}

namespace other_addr{

std::optional<std::uint64_t> bs(const std::uint64_t &arg1, const std::deque<std::uint64_t> &arg2) {
    // bs x [] = None
    if (arg2.empty()) {
        return std::optional<std::uint64_t>();
    }

    // bs x [y] = If (x = y) (Some 0) None
    if (arg2.size() == 1) {
        auto y = arg2[0];
        std::optional<std::uint64_t> temp0;
        if (std::move(arg1) == std::move(y)) {
            temp0 = std::make_optional<std::uint64_t>(0);
        } else {
            temp0 = std::optional<std::uint64_t>();
        }
        return temp0;
    }

    // bs x ys = (let m = (length ys) div 2 in ...
    auto temp0 = arg2.size() / 2;
    auto m = temp0;
    auto temp2 = arg2;
    auto temp1 = temp2[m];
    auto y = temp1;
    std::optional<std::uint64_t> temp3;
    if (y == arg1) {
        temp3 = std::make_optional<std::uint64_t>(std::move(m));
    } else {
        std::optional<std::uint64_t> temp4;
        if (std::move(y) < arg1) {
            auto temp5 = ([&] {
                auto temp6 = m + 1;
                auto temp7 = std::move(arg2);
                temp7.erase(temp7.begin(), std::next(temp7.begin(), temp6));
                auto temp8 = bs(std::move(arg1), std::move(temp7));

                // Some n \<Rightarrow> Some (m + n + 1)
                if (temp8.has_value()) {
                    auto n = temp8.value();
                    return std::make_optional<std::uint64_t>((std::move(m) + std::move(n)) + 1);
                }

                // None \<Rightarrow> None
                return std::optional<std::uint64_t>();
            })();
            temp4 = temp5;
        } else {
            auto temp9 = std::move(m);
            auto temp10 = std::move(arg2);
            temp10.erase(std::next(temp10.begin(), temp9), temp10.end());
            temp4 = bs(std::move(arg1), std::move(temp10));
        }
        temp3 = std::move(temp4);
    }
    return temp3;
}

std::uint64_t fib(const std::uint64_t &arg1) {
    // fib 0 = 1
    if (arg1 == 0) {
        return 1;
    }

    // fib (Suc 0) = 1
    if (arg1 != 0) {
        if (arg1 - 1 == 0) {
            return 1;
        }
    }

    // fib n = (fib (n - 1)) + (fib (n - 2))
    return fib(arg1 - 1) + fib(std::move(arg1) - 2);
}

}

namespace other_recu{

std::optional<std::uint64_t> bs(std::uint64_t arg1, std::deque<std::uint64_t> arg2) {
    // bs x [] = None
    if (arg2.empty()) {
        return std::optional<std::uint64_t>();
    }

    // bs x [y] = If (x = y) (Some 0) None
    if (arg2.size() == 1) {
        auto x = std::move(arg1);
        auto y = arg2[0];
        std::optional<std::uint64_t> temp0;
        if (std::move(x) == std::move(y)) {
            temp0 = std::make_optional<std::uint64_t>(0);
        } else {
            temp0 = std::optional<std::uint64_t>();
        }
        return temp0;
    }

    // bs x ys = (let m = (length ys) div 2 in ...
    auto x = std::move(arg1);
    auto ys = std::move(arg2);
    auto temp0 = ys.size() / 2;
    auto m = temp0;
    auto temp2 = ys;
    auto temp1 = temp2[m];
    auto y = temp1;
    std::optional<std::uint64_t> temp3;
    if (y == x) {
        temp3 = std::make_optional<std::uint64_t>(std::move(m));
    } else {
        std::optional<std::uint64_t> temp4;
        if (std::move(y) < x) {
            auto temp5 = ([&] {
                auto temp6 = m + 1;
                auto temp7 = std::move(ys);
                temp7.erase(temp7.begin(), std::next(temp7.begin(), temp6));
                auto temp8 = bs(std::move(x), std::move(temp7));

                // Some n \<Rightarrow> Some (m + n + 1)
                if (temp8.has_value()) {
                    auto n = temp8.value();
                    return std::make_optional<std::uint64_t>((std::move(m) + std::move(n)) + 1);
                }

                // None \<Rightarrow> None
                return std::optional<std::uint64_t>();
            })();
            temp4 = temp5;
        } else {
            auto temp9 = std::move(m);
            auto temp10 = std::move(ys);
            temp10.erase(std::next(temp10.begin(), temp9), temp10.end());
            temp4 = bs(std::move(x), std::move(temp10));
        }
        temp3 = std::move(temp4);
    }
    return temp3;
}

std::uint64_t fib(const std::uint64_t &arg1) {
    auto impl = [&]() -> std::uint64_t {
        // fib 0 = 1
        if (arg1 == 0) {
            return 1;
        }

        // fib (Suc 0) = 1
        if (arg1 != 0) {
            if (arg1 - 1 == 0) {
                return 1;
            }
        }

        // fib n = (fib (n - 1)) + (fib (n - 2))
        auto n = arg1;
        return fib(n - 1) + fib(std::move(n) - 2);
    };

    static std::map<std::tuple<std::uint64_t>, std::uint64_t> cache;
    auto args = std::make_tuple(arg1);
    auto it = cache.find(args);
    return it != cache.end() ? it->second : (cache.emplace(std::move(args), impl()).first->second);
}

}












// generated by HOL2Cpp
