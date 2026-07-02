#include <ArgumentParser.hpp>

//---Flag-----------------------------------------------------------------------
Flag::Flag(const Flag& flag) {
    this->flag = flag.flag;
}
Flag::Flag(const std::string& flag) {
    this->flag = flag;
}
std::string Flag::getArgument() {
    return flag;
}

//---Option---------------------------------------------------------------------
Option::Option(const Option& option) {
    this->option = option.option;
}
Option::Option(const std::string& option) {
    this->option = option;
}
std::string Option::getArgument() {
    return option;
}

//---ArgumentParser-------------------------------------------------------------
ArgumentParser::ArgumentParser(int argc, char **argv) {
    this->argv = argv;
    this->argc = argc;
}
Flag& ArgumentParser::addFlag(const std::string& flag) {
    flags.emplace_back(flag);
    return flags.back();
}
Option& ArgumentParser::addOption(const std::string& option) {
    options.emplace_back(option);
    return options.back();
}
bool ArgumentParser::checkArgument(Flag& flag) {
    for (int i = 1; i < argc; i++) {
        if (flag.getArgument() == argv[i]) {
            return true;
        }
    }
    return false;
}
bool ArgumentParser::checkArgument(Option& option) {
    for (int i = 1; i < argc; i++) {
        if (option.getArgument() == argv[i]) {
            return true;
        }
    }
    return false;
}
std::string ArgumentParser::getValue(Option& option) {
    for (int i = 1; i < argc; i++) {
        if (option.getArgument() == argv[i]) {
            if (i < (argc - 1)) {
                std::string value(argv[i + 1]);
                return value;
            }
            else {
                return "";
            }
        }
    }   
    return "";
}