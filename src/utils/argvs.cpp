#include "argvs.hpp"

ArgumentParser::ArgumentParser(std::string){

  add_argument("--help")
    .help("print help message")
    .default_value(false)
    .implict_value(true);

  add_argument("--base-defi")
    .help("base definition or rule")
    .default_value(false)
    .implict_value(true);

  add_argument("--data-small")
    .help("choose big or small data")
    .default_value(false)
    .implict_value(true);

  add_argument("--func")
    .help("source hol file");

}


