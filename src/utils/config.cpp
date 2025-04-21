#include "config.hpp"

map<string, int> type_map = { {"list", 0}, {"num", 1}, {"tree", 2} };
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

map<string, int> list_func_map = {

  {"AddListHead",    1},  
  {"AddListTail",    2},  
  {"AddListI",       3},  
  {"DelListHead",    4},  
  {"DelListTail",    5},
  {"DelListI",       6},  
  {"SearchList",     7},  
  {"ModifyValue",    8},
  {"ModifyIndex",    9},
  {"Ffilter",        10},  
  {"App",            11}, 
  {"Reverse",        12},
  {"Reverse2",       13},

  {"Insert",         14},
  {"InsertSortPart", 15},
  {"InsertSort",     16},
  {"MergeSort",      17},
  {"Bs",             18},

  {"Slength",     21},
  {"Stake",       22},
  {"Sdrop",       23},
  {"Supto",       24},
  {"Snth",        25},



  {"FiveRuleFunc",    31},
  {"TestListMove",    32},
  {"TestListFunc",    33},
  {"TestListCompare", 34}

};

map<string, int> num_func_map = {

  {"TwoFib",     1},
  {"ThreeFib",   2},
  {"FourFib",    3},
  {"Jacobsthal", 4},
  {"Narayana",   5},
  {"Leonardo",   6},
  {"Padua",      7},
  {"Pell",       8},
  {"Lucas",      9},
  {"NineFib",    10}

};

map<string, int> tree_func_map = {

  {"searchTree1",       1},
  {"searchTree2",       2},
  {"searchTree3",       3},
  {"insertTree",        4},
  {"transtolist",       5},
  {"rightest",          6},
  {"rightestleft",      7},
  {"delTreeRoot",       8},
  {"delTree",           9},
  {"changeTree",        10},
  {"sortTree",          11},
  {"addTreeRoot",       12},

  {"TestTreeFunc",      58},
  {"TestTreeCompare",   59},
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

  theConfig.trans_type(arg_parser.get<string>("type"));
  theConfig.trans_data(arg_parser.get<string>("data"));
  theConfig.trans_func(arg_parser.get<string>("func"));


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
  switch (theConfig.get_type())
  {
  case 0:
    if(list_func_map.count(func_name)){
      theConfig.set_func(list_func_map[func_name]);
    }
    break;
  case 1:
    if(num_func_map.count(func_name)){
      theConfig.set_func(num_func_map[func_name]);
    }
    break;
  case 2:
    if(tree_func_map.count(func_name)){
      theConfig.set_func(tree_func_map[func_name]);
    }
    break;    
  default:
    cout<<"!!! error func name! "<<endl;
    exit(EXIT_SUCCESS);
    break;
  }


  
}
