#include <cstdlib>
#include <memory>
#include <variant>
#include <list>




template<typename T1>
class newTree {
    struct _newLeaf {
        // _newLeaf() {}
        // _newLeaf(_newLeaf&& other) noexcept{ }
        // _newLeaf(const _newLeaf& other){ }
        bool operator<(const _newLeaf &) const { return false; }
        // _newLeaf& operator=(_newLeaf&& other) noexcept { return *this; }
        // _newLeaf& operator=(const _newTree& other) { return _newLeaf {  }; }
    };
    struct _newNode {
        std::shared_ptr<newTree<T1>> p1_;
        std::list<T1> p2_;
        std::shared_ptr<newTree<T1>> p3_;

        newTree<T1> p1() const { return *p1_; }
        const std::list<T1> &p2() const { return p2_; }
        newTree<T1> p3() const { return *p3_; }

        // _newNode(const _newNode& other)
        // :p2_(other.p2_)
        // {
        //     p1_ = std::make_shared<newTree<T1>>(*other.p1_);
        //     p3_ = std::make_shared<newTree<T1>>(*other.p3_);
        // }

        _newNode(const newTree<T1> &p1, const std::list<T1> &p2, const newTree<T1> &p3)
        :p2_(p2)
        {
            p1_ = std::make_shared<newTree<T1>>(p1);
            p3_ = std::make_shared<newTree<T1>>(p3);
        }  

        // 深拷贝复制构造函数
        // _newNode(const std::variant<_newLeaf, _newNode>& other_) {
        //     if(!std::holds_alternative<_newNode>(other_) ) return ;
        //     const _newNode& other = std::get<_newNode>(other_);
        //     // 复制 p1_
        //     if (other.p1_) {
        //         p1_ = std::make_shared<newTree<T1>>(*(other.p1_));
        //     } else {
        //         p1_ = nullptr;
        //     }
        //     p2_ = std::list<T1>
        //     // 复制 p3_
        //     if (other.p3_) {
        //         p3_ = std::make_shared<newTree<T1>>(*(other.p3_));
        //     } else {
        //         p3_ = nullptr;
        //     }
        // }

        bool operator<(const _newNode &rhs) const {
            return std::tie(*p1_, p2_, *p3_) < std::tie(*rhs.p1_, rhs.p2_, *rhs.p3_);
        }
        // _newNode& operator=(_newNode&& other) noexcept {
        //     if(this != &other) {
        //         delete p1_;
        //         p1_ = other.p1_;
        //         other.p1_ = nullptr;
        //         p2_ = std::move(other.p2_);
        //         delete p3_;
        //         p3_ = other.p3_;
        //         other.p3_ = nullptr;
        //     }
        //     return *this;
        // }
        // _newNode& operator=(const _newNode& other){ 
        //     if(this != &other){ 
        //         delete p1_;
        //         p1_ = other.p1_;
        //         p2_ = other.p2_; 
        //         delete p3_;
        //         p3_ = other.p3_;
        //     } 
        //     return *this; 
        // } 
    };

    std::variant<_newLeaf, _newNode> value_;
    //目前是浅拷贝
    newTree(const std::variant<_newLeaf, _newNode> &value) : value_(value) {}
    //做深拷贝
    // newTree(const std::variant<_newLeaf, _newNode> &value) {
    //     if(std::holds_alternative<_newLeaf>(value)){ 
    //         value_ = value;
    //     } 
    //     if(std::holds_alternative<_newNode>(value)){ 
    //         const _newNode& other = std::get<_newNode>(value);
    //         const newTree<T1>& p1 = *other.p1_;
    //         const std::list<T1>& p2 = other.p2_;
    //         const newTree<T1>& p3 = *other.p3_;
    //         // value_ = _newNode(p1, p2, p3);
    //         value_ = other;
    //     } 
    // }



  public:

    newTree() = default;
    // newTree(const newTree<T1> &other) {
    //     if(std::holds_alternative<_newLeaf>(other.value_)){ 
    //         value_ = other.value_;
    //     } 
    //     if(std::holds_alternative<_newNode>(other.value_)){ 
    //         const _newNode& other_node = std::get<_newNode>(other.value_);
    //         const newTree<T1>& p1 = *other_node.p1_;
    //         const std::list<T1>& p2 = other_node.p2_;
    //         const newTree<T1>& p3 = *other_node.p3_;
    //         // value_ = _newNode(p1, p2, p3);
    //         // value_ = other_node;
    //     } 
    // }


    static newTree<T1> new_newLeaf() {
        return newTree<T1>( _newLeaf());
    }
    static newTree<T1> new_newNode(const newTree<T1> &p1, const std::list<T1> &p2, const newTree<T1> &p3) {
        return newTree<T1>(_newNode(p1,p2,p3) );
    }

    bool is_newLeaf() const { return std::holds_alternative<_newLeaf>(value_); }
    bool is_newNode() const { return std::holds_alternative<_newNode>(value_); }

    const _newNode &as_newNode() const { return std::get<_newNode>(value_); }

    bool operator<(const newTree<T1> &rhs) const { return value_ < rhs.value_; }
    // newTree<T1>& operator=(newTree<T1>&& other) noexcept {
    //     if(this != &other){
    //         value_ = std::move(other.value_);
    //     }
    //     return *this;
    // }

    // newTree<T1>& operator=(const newTree<T1>& other){ 
    //     //指向同一个地址，直接返回
    //     if(this == &other) return *this;
    //     //递归删除this原有的数据
    //     if(std::holds_alternative<_newLeaf>(value_)){
    //     }
    //     if(std::holds_alternative<_newNode>(value_)){
    //         _newNode& currentNode = std::get<_newNode>(value_);
    //         //reset函数虽然不是递归的操作，但是可以递归消除所有节点
    //         currentNode.p1_.reset();
    //         currentNode.p3_.reset();
    //     }
    //     //向空变量中拷贝数据
    //     if(std::holds_alternative<_newLeaf>(other.value_)){ 
    //         value_ = _newLeaf(){};
    //     } 
    //     if(std::holds_alternative<_newNode>(other.value_)){ 
    //         _newNode& other_node = std::get<_newNode>(other.value_);
    //         value_ = _newNode(
    //             std::make_shared<newTree<T1>>(*other_node.p1_),
    //             other_node.p2_,
    //             std::make_shared<newTree<T1>>(*other_node.p3_)
    //         );
    //     } 
    //     return *this; 
    // }

    // 拷贝赋值运算符  
    // newTree& operator=(const newTree& other) {  
    //     if (this != &other) {  
    //         std::visit([&](const auto& arg) {  
    //             using T = std::decay_t<decltype(arg)>;  
    //             if constexpr (std::is_same_v<T, _newLeaf>) {  
    //                 value_ = _newLeaf{};  
    //             } else if constexpr (std::is_same_v<T, _newNode>) {  
    //                 if (std::holds_alternative<_newNode>(value_)) {  
    //                     // 如果当前是节点，且已有一个子树，则先释放它  
    //                     auto& current_node = std::get<_newNode>(value_);  
    //                     if (current_node.p1_.use_count() == 1) {  
    //                         current_node.p1_.reset();  
    //                     }  
    //                 }  
    //                 value_ = _newNode{  
    //                     arg.p1_ ? std::make_shared<newTree<T1>>(*arg.p1_) : nullptr, // 拷贝或保持nullptr  
    //                     arg.p2_                                                     // 直接拷贝列表  
    //                 };  
    //             }  
    //         }, other.value_);  
    //     }  
    //     return *this;  
    // } 


};



// generated by HOL2Cpp
