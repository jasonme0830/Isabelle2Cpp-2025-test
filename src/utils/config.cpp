#include "config.hpp"

map<string, int> base_map = { {"snat", 1}, {"defi", 2}, {"rule", 3} };
map<string, int> type_map = { {"list", 0}, {"tree", 1} };
map<string, int> data_map = { {"print", 0}, {"small", 1}, {"big", 2} };
map<string, int> func_map = {
  // for defi list
  {"AddListHead",  1},  //0次递归，引用
  {"AddListTail",  2},  //1次递归，移动
  {"AddListI",     3},  //1次递归，移动
  {"DelListHead",  4},  //0次递归，引用
  {"DelListTail",  5},  //1次递归，移动
  {"DelListI",     6},  //1次递归，移动
  {"SearchList",   7},  //1次递归，移动 
  {"Modify1",      8},
  {"Modify2",      9},
  {"Reverse2",     10}, //1次递归，移动    
  {"App",          11}, //1次递归，移动
  {"Reverse",      12},
  {"MergeSort",    13},
  {"Bs",           14},
  {"Fib",          15},

  {"TestListMove", 18},
  {"TestListFunc", 19},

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

  {"TestTreeFunc",      58},
  {"TestTreeType",      59},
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
  cout<<"base: "<<base<<endl;
  if(base_map.count(base)){
    theConfig.set_base(base_map[base]);
  }else{
    cout<<"!!! error base model" <<endl;
    exit(EXIT_SUCCESS);
  }
}
void Config::trans_type(string type)
{
  cout<<"type: "<<type<<endl;
  if(type_map.count(type)){
    theConfig.set_type(type_map[type]);
  }else{
    cout<<"!!! error base model" <<endl;
    exit(EXIT_SUCCESS);
  }
}
void Config::trans_data(string data)
{
  cout<<"data: "<<data<<endl;
  if(data_map.count(data)){
    theConfig.set_data(data_map[data]);
  }else{
    cout<<"!!! error base model" <<endl;
    exit(EXIT_SUCCESS);
  }
}
void Config::trans_func(string func_name)
{
  cout<<"func: "<<func_name<<endl;
  if(func_map.count(func_name)){
    theConfig.set_func(func_map[func_name]);
  }else{
    cout<<"!!! error func name! "<<endl;
    exit(EXIT_SUCCESS);
  }
}
