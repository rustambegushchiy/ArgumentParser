#include "ArgumentParser.hpp"

//---Flag-----------------------------------------------------------------------
Flag::Flag(char* flag) {
    this->flag = flag;
}

//---Option---------------------------------------------------------------------
Option::Option(char* option) {
    this->option = option;
}

//---ArgumentParser-------------------------------------------------------------
ArgumentParser::ArgumentParser(int argc, char **argv) {
    this->argv = argv;
    this->argc = argc;
}
ArgumentParser::~ArgumentParser() {
    for (int i = 0; i < flags.size(); i++) { delete flags[i]; }
    for (int i = 0; i < options.size(); i++) { delete options[i]; }
}
Flag& ArgumentParser::AddFlag(char* flag) {
    Flag* newFlag = new Flag(flag);
    flags.push_back(newFlag);
    return *newFlag;    
}
Option& ArgumentParser::AddOption(char* option) {
    Option* newOption = new Option(option);
    options.push_back(newOption);
    return *newOption;
}
bool ArgumentParser::Check(Flag& flag) {
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], flag.flag) == 0) { return true; }
    }
    return false;
}
bool ArgumentParser::Check(Option& option) {
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], option.option) == 0) { return true; }
    }
    return false;
}
const char* ArgumentParser::GetValue(Option& option) {
    for (int i = 1; i < argc; i++) {
        if (strcmp(option.option, argv[i]) == 0) {
            if (i < (argc - 1)) {
                char* value = (argv[i + 1]);
                return value;
            }
            else { return ""; }
        }
    }   
    return "";
}