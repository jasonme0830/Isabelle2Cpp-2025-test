#include "config.hpp"



map<string, int> func_map = {
  //base defi
  {"AddListHead", 1},  {"searchtree1", 51},
  {"AddListTail", 2},  {"inserttree", 52},
  {"AddListI", 3},     {"rightest", 53},
  {"DelListHead", 4},  {"rightestleft", 54},
  {"DelListTail", 5},  {"deltreeroot", 55},
  {"DelListI", 6},     {"deltree", 56},
  {"change", 7},       {"changetree", 57},
  {"search", 8},       {"searchtree2", 58},
  {"app", 9},          {"searchtree3", 59},
  {"reverse", 10},     {"test_tree_func", 60},
  {"test_array", 11},  {"test_type", 61},
  {"test_move", 12},
  
  // base rule
  {"MergeSort", 22},   {"sorttree", 62},
  {"bs", 24},          {"tolist", 63},
  {"fib", 25},         {"tree_move", 64}

};

void
Config::parse_config(int argc, char* argv[]){

  auto arg_parser = ArgumentParser("Test");
  arg_parser.parse(argc, argv);

  if (arg_parser.get<bool>("help")) {
    arg_parser.print_help();
    exit(0);
  }

  theConfig.trans_func(arg_parser.get<string>("func"));
  theConfig.set_base(arg_parser.get<bool>("base-defi"));
  theConfig.set_data(arg_parser.get<bool>("data-small"));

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
