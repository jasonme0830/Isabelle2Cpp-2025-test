#include "argvs.hpp"

ArgumentParser::ArgumentParser(std::string){

  add_argument("--help")
    .help("print help message")
    .default_value(false)
    .implict_value(true);


  add_argument("type")
    .help("choose type");

  add_argument("data")
    .help("choose data size in main");

  add_argument("func")
    .help("choose the tested function");

}


