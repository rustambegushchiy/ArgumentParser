#pragma once
#include <string>
#include <deque>

class Flag {
public:
    Flag(const Flag& flag);
    Flag(const std::string& flag);
    std::string getArgument();
private:
    std::string flag;
};

class Option {
public:
    Option(const Option& option);
    Option(const std::string& option);
    std::string getArgument();
private:
    std::string option;
};

class ArgumentParser {
public:
    ArgumentParser(int argc, char **argv);
    Flag& addFlag(const std::string& flag);
    Option& addOption(const std::string& option);
    bool checkArgument(Flag& flag);
    bool checkArgument(Option& option);
    std::string getValue(Option& option);
private:
    char **argv;
    int argc;
    std::deque<Flag> flags;
    std::deque<Option> options;
};