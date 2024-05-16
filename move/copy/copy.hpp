// #include <cstdlib>
// #include <memory>
// #include <variant>
// #include <list>

#include <cstdint>
#include <cstdlib>
#include <list>
#include <memory>
#include <variant>
// using namespace std;

// template<typename T1>
// class newTree {
//     struct _newLeaf {
//         //默认构造函数
//         _newLeaf() {}
//         //拷贝构造函数
//         _newLeaf(const _newLeaf& other){ }
//         //移动构造函数
//         _newLeaf(_newLeaf&& other) noexcept {   }

//         //比较运算符
//         bool operator<(const _newLeaf &) const { return false; }
//         //拷贝赋值运算符
//         _newLeaf& operator=(const _newLeaf& other) { return *this; }
//         //移动赋值运算符
//         _newLeaf& operator=(_newLeaf&& other){ return *this; }
//     };
//     struct _newNode {
//         std::shared_ptr<newTree<T1>> p1_;
//         std::list<T1> p2_;
//         std::shared_ptr<newTree<T1>> p3_;

//         newTree<T1> p1() const { return *p1_; }
//         const std::list<T1> &p2() const { return p2_; }
//         newTree<T1> p3() const { return *p3_; }

//         //深拷贝构造函数
//         _newNode(const newTree<T1> &p1, const std::list<T1> &p2, const newTree<T1> &p3)
//             :p1_(std::make_shared<newTree<T1>>(p1))
//             ,p2_(p2)
//             ,p3_(std::make_shared<newTree<T1>>(p3))
//         {
//         }  
//         // 深拷贝复制构造函数
//         _newNode(const _newNode& other) 
//         :p1_(std::make_shared<newTree<T1>>(*other.p1_))
//         ,p2_(other.p2_)
//         ,p3_(std::make_shared<newTree<T1>>(*other.p3_))
//         {
//             // p1_ = std::make_shared<newTree<T1>>(*other_.p1_);
//             // p3_ = std::make_shared<newTree<T1>>(*other_.p3_);
//         }
//         //移动构造函数
//         _newNode(_newNode&& other_) noexcept
//         :p1_(std::move(other_.p1_))
//         ,p2_(std::move(other_.p2_))
//         ,p3_(std::move(other_.p3_))
//         {
//         }

//         //比较运算符
//         bool operator<(const _newNode &rhs) const {
//             return std::tie(*p1_, p2_, *p3_) < std::tie(*rhs.p1_, rhs.p2_, *rhs.p3_);
//         }
//         //拷贝赋值运算符
//         _newNode& operator=(const _newNode& other){
//             if(this != &other){
//                 p1_.reset();
//                 p1_ = std::make_shared<newTree<T1>>(*other.p1_);
//                 p2_ = other.p2_;
//                 p3_.reset();
//                 p3_ = std::make_shared<newTree<T1>>(*other.p3_);
//             }
//             return *this;            
//         }
//         //移动赋值运算符
//         _newNode& operator=(_newNode&& other) noexcept {
//             if(this != &other) {
//                 p1_ = std::move(other.p1_);
//                 p2_ = std::move(other.p2_);
//                 p3_ = std::move(other.p3_);
//             }
//             return *this;
//         }

//     };


//   public:

//     std::variant<_newLeaf, _newNode> value_;

//     //for static method to new object
//     newTree(const std::variant<_newLeaf, _newNode> &value) : value_(value) {}
//     //深拷贝构造
//     newTree(const newTree<T1>& other) {
//         if(std::holds_alternative<_newLeaf>(other.value_)){ 
//             const _newLeaf& other_node = std::get<_newLeaf>(other.value_);
//             // value_ = _newLeaf(other_node);
//             value_ = other_node;
//         } 
//         if(std::holds_alternative<_newNode>(other.value_)){ 
//             const _newNode& other_node = std::get<_newNode>(other.value_);
//             // value_ = _newNode(other_node);
//             value_ = other_node;
//         } 
//     }
//     //移动构造函数
//     newTree(newTree<T1>&& other){
//         if(std::holds_alternative<_newLeaf>(other.value_)){ 
//             _newLeaf& other_node = std::get<_newLeaf>(other.value_);
//             value_ = std::move(other_node);
//         } 
//         if(std::holds_alternative<_newNode>(other.value_)){ 
//             _newNode& other_node = std::get<_newNode>(other.value_);
//             value_ = std::move(other_node);
//         }      
//     }

//     static newTree<T1> new_newLeaf() {
//         //使用构造函数给variant变量赋值是允许的
//         return newTree<T1>( _newLeaf());
//     }
//     //TODO：目前构建新节点是复制，不是引用
//     static newTree<T1> new_newNode(const newTree<T1> &p1, const std::list<T1> &p2, const newTree<T1> &p3) {
//         //使用构造函数给variant变量赋值是允许的
//         return newTree<T1>(_newNode(p1,p2,p3) );
//     }

//     bool is_newLeaf() const { return std::holds_alternative<_newLeaf>(value_); }
//     bool is_newNode() const { return std::holds_alternative<_newNode>(value_); }

//     const _newNode &as_newNode() const { return std::get<_newNode>(value_); }

//     bool operator<(const newTree<T1> &rhs) const { return value_ < rhs.value_; }
//     // 拷贝赋值运算符  
//     newTree<T1>& operator=(const newTree<T1>& other) {  
//         if (this != &other) {  
//             if(std::holds_alternative<_newLeaf>(other.value_)){ 
//                 const _newLeaf& other_node = std::get<_newLeaf>(other.value_);
//                 value_ = other_node;
//             } 
//             if(std::holds_alternative<_newNode>(other.value_)){ 
//                 const _newNode& other_node = std::get<_newNode>(other.value_);
//                 value_ = other_node;
//             } 
//         }  
//         return *this;  
//     } 
//     //移动赋值运算符
//     newTree<T1>& operator=(newTree<T1>&& other){
//         if(this != &other){
//             if(std::holds_alternative<_newLeaf>(other)){
//                 _newLeaf& other_value = std::get<_newLeaf>(other.value_);
//                 value_ = std::move(other_value);
//             }
//             if(std::holds_alternative<_newNode>(other)){
//                 _newNode& other_value = std::get<_newNode>(other.value_);
//                 value_ = std::move(other_value);
//             }
//         }
//         return *this;
//     }

// };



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
// generated by HOL2Cpp
