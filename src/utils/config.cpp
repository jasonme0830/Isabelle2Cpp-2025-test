#include "config.hpp"



map<string, int> func_map = {
  // for defi list
  {"AddListHead",  1},  //0次递归，引用
  {"AddListTail",  2},  //1次递归，移动
  {"AddListI",     3},  //1次递归，移动
  {"DelListHead",  4},  //0次递归，引用
  {"DelListTail",  5},  //1次递归，移动
  {"DelListI",     6},  //1次递归，移动
  {"ChangeList",   7},  //1次递归，移动 
  {"SearchList",   8},  //1次递归，移动 
  {"AppList",      9},  //1次递归，移动    
  {"ReverseList",  10}, //1次递归，移动

  {"TestListMove", 18},
  {"TestListFunc", 19},

  // for defi tree
  {"SearchTree1",       41},
  {"InsertTree",        42},
  {"RightestTree",      43},
  {"RightestleftTree",  44},
  {"DelTreeRoot",       45},
  {"DelTree",           46},
  {"ChangeTree",        47},
  {"SearchTree2",       48},
  {"SearchTree3",       49},

  {"TestTreeFunc",      58},
  {"TestTreeType",      59},

  // for rule list
  {"addLHead",   21},  
  {"addLTail",   22},  
  {"addLI",      23},     
  {"delLHead",   24},  
  {"delLTail",   25},  
  {"delLI",      26},     
  {"changeL",    27},       
  {"searchL",    28},       
  {"appL",       29},          
  {"reverseL",   30},     
  {"mergeSortL", 31},   
  {"bs",         32},          
  {"fib",        33}, 

  {"testLFunc",  38},  
  {"testLMove",  39},       

  // for rule tree
  {"searchT1",      61},
  {"insertT",       62},
  {"rightestT",     63},
  {"rightestleftT", 64},
  {"delTroot",      65},
  {"delT",          66},
  {"changeT",       67},
  {"searchT2",      68},
  {"searchT3",      69},
  {"sortT",         70},
  {"tolistT",       71},

  {"testTFunc",     77},
  {"testTCopy",     78},
  {"treeMove",      79}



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
