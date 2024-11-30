#include "config.hpp"

map<string, int> base_map = { {"snat", 1}, {"defi", 2}, {"rule", 3} };
map<string, int> type_map = { {"list", 0}, {"tree", 1} };
map<string, int> data_map = { 
  {"print", 0}, 
  {"one", 1}, 
  {"two", 2},
  {"three", 3},
  {"four", 4},
  {"five", 5},
  {"six", 6},
  {"seven", 7},
  {"eight", 8},
  {"nine", 9},
  {"ten", 10} 
  };
map<string, int> func_map = {
  // for defi list
  {"AddListHead",  1},  //0次递归，引用
  {"AddListTail",  2},  //1次递归，移动
  {"AddListI",     3},  //1次递归，移动
  {"DelListHead",  4},  //0次递归，引用
  {"DelListTail",  5},  //1次递归，移动
  {"DelListI",     6},  //1次递归，移动
  {"SearchList",   7},  //1次递归，移动 
  {"ModifyValue",      8},
  {"ModifyIndex",      9},
  {"Ffilter",     10}, //1次递归，移动    
  {"App",            11}, //1次递归，移动
  {"Reverse",        12},
  {"Reverse2",       13},
  {"Insert",         14},
  {"InsertSortPart", 15},
  {"InsertSort",     16},

  {"Slength",     17},
  {"Stake",       18},
  {"Sdrop",       19},
  {"Supto",       20},
  {"Snth",        21},

  {"MergeSort",   22},
  {"Bs",          23},

  {"FiveRuleFunc",  27},
  {"TestListMove",  28},
  {"TestListFunc",  29},
  {"TestListCompare", 30},

  {"TwoFib", 71},
  {"ThreeFib", 72},
  {"FourFib", 73},
  {"Jacobsthal", 74},
  {"Narayana", 75},
  {"Leonardo", 76},
  {"Padua", 77},
  {"Pell", 78},
  {"Lucas", 79},
  {"NineFib", 80},

  // for defi tree
  {"searchTree1",       41},
  {"searchTree2",       42},
  {"searchTree3",       43},
  {"insertTree",        44},
  {"transtolist",       45},
  {"rightest",          46},
  {"rightestleft",      47},
  {"delTreeRoot",       48},
  {"delTree",           49},
  {"changeTree",        50},
  {"sortTree",          51},
  {"addTreeRoot",       52},

  {"TestTreeFunc",      58},
  {"TestTreeCompare",      59},
  {"testTreeMove",      60}

};

void
Config::parse_config(int argc, char* argv[]){

  auto arg_parser = ArgumentParser("Test");
  arg_parser.parse(argc, argv);

  if (arg_parser.get<bool>("help")) {
    arg_parser.print_help();
    exit(0);
  }

  theConfig.trans_base(arg_parser.get<string>("base"));
  theConfig.trans_type(arg_parser.get<string>("type"));
  theConfig.trans_data(arg_parser.get<string>("data"));
  theConfig.trans_func(arg_parser.get<string>("func"));


}

void Config::trans_base(string base)
{
  if(base_map.count(base)){
    theConfig.set_base(base_map[base]);
  }else{
    cout<<"!!! error base model" <<endl;
    exit(EXIT_SUCCESS);
  }
}
void Config::trans_type(string type)
{
  if(type_map.count(type)){
    theConfig.set_type(type_map[type]);
  }else{
    cout<<"!!! error base model" <<endl;
    exit(EXIT_SUCCESS);
  }
}
void Config::trans_data(string data)
{
  if(data_map.count(data)){
    theConfig.set_data(data_map[data]);
  }else{
    cout<<"!!! error base model" <<endl;
    exit(EXIT_SUCCESS);
  }
}
void Config::trans_func(string func_name)
{
  if(func_map.count(func_name)){
    theConfig.set_func(func_map[func_name]);
  }else{
    cout<<"!!! error func name! "<<endl;
    exit(EXIT_SUCCESS);
  }
}
