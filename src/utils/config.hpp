#pragma once

#include <string>

#include "argvs.hpp"

using namespace std;

class Config
{
public:
  // affect the global config
  void  parse_config(int, char*[]);

  // get theConfig var value
  bool get_base() { return base_defi_; }
  bool get_data() { return data_small_; }
  int get_func() { return func_num_; }

  
public:
  // set theConfig var
  void set_base(bool value) { base_defi_ = value; }
  void set_data(bool value) { data_small_ = value; }
  void set_func(int value) { func_num_ = value; }
  // all func param
  void trans_func(string);

private:

  // options for choose model
  bool base_defi_;
  // options for choose data
  bool data_small_;
  // options for choose functions
  int func_num_;

};

inline Config theConfig;

