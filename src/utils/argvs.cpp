#include "argvs.hpp"

ArgumentParser::ArgumentParser(std::string){

  add_argument("--help")
    .help("print help message")
    .default_value(false)
    .implict_value(true);

  add_argument("base")
    .help("base definition or rule");

  add_argument("type")
    .help("choose list or tree");

  add_argument("data")
    .help("choose big or small data");

  add_argument("func")
    .help("source hol file");

}


