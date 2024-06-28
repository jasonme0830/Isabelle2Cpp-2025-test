#include "config.hpp"



map<string, int> func_map = {
  //base defi
  {"AddListHead", 1},  {"searchtree1", 21},
  {"AddListTail", 2},  {"inserttree", 22},
  {"AddListI", 3},     {"rightest", 23},
  {"DelListHead", 4},  {"rightestleft", 24},
  {"DelListTail", 5},  {"deltreeroot", 25},
  {"DelListI", 6},     {"deltree", 26},
  {"change", 7},       {"changetree", 27},
  {"search", 8},       {"searchtree2", 28},
  {"app", 9},          {"searchtree3", 29},
  {"reverse", 10},     
  {"test_array", 11},  
  // base rule
  {"Merge", 12},        {"sorttree", 32},
  {"MergeSort", 13},    
  {"bs", 14},           
  {"fib", 15}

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
