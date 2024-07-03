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
  int get_base() { return base_; }
  int get_type() { return type_; }
  int get_data() { return data_; }
  int get_func() { return func_; }

  // for func set param
  int get_float() { return float_size; }
  int get_dequeMax() { return deque_max; }
  int get_allFuncSize() { return all_func_size; }
  
public:
  // set theConfig var
  void set_base(int value) { base_ = value; }
  void set_type(int value) { type_ = value; }
  void set_data(int value) { data_ = value; }
  void set_func(int value) { func_ = value; }

  // trans param to config
  void trans_base(string);
  void trans_type(string);
  void trans_data(string);
  void trans_func(string);

  // for func set param
  void set_float(int value) { float_size = value; }
  void set_dequeMax(int value) { deque_max = value; }
  void set_allFuncSize(int value) { all_func_size = value; }

private:

  // options for choose model
  int base_;
  // options for choose type
  int type_;
  // options for choose data size
  int data_;
  // options for choose functions
  int func_;

  // for func params
  int float_size;
  int deque_max;
  int all_func_size;

};

inline Config theConfig;

