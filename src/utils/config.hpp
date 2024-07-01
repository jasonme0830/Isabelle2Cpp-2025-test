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

  // for func set param
  int get_float() { return float_size; }
  int get_dequeMax() { return deque_max; }
  bool get_testModel() { return test_model; }
  int get_defiFuncSize() { return defi_func_size; }
  int get_ruleFuncSize() { return rule_func_size; }
  
public:
  // set theConfig var
  void set_base(bool value) { base_defi_ = value; }
  void set_data(bool value) { data_small_ = value; }
  void set_func(int value) { func_num_ = value; }
  // all func param
  void trans_func(string);

  // for func set param
  void set_float(int value) { float_size = value; }
  void set_dequeMax(int value) { deque_max = value; }
  void set_testModel(bool value) { test_model = value; }
  void set_defiFuncSize(int value) { defi_func_size = value; }
  void set_ruleFuncSize(int value) { rule_func_size = value; }

private:

  // options for choose model
  bool base_defi_;
  // options for choose data
  bool data_small_;
  // options for choose functions
  int func_num_;

  // for func params
  int float_size;
  int deque_max;
  bool test_model;
  int defi_func_size;
  int rule_func_size;

};

inline Config theConfig;

