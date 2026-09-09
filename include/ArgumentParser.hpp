#pragma once
#include <vector>

class Flag {
    Flag(char* flag);
    char* flag;
    friend class ArgumentParser;
};

class Option {
    Option(char* option);
    char* option;
    friend class ArgumentParser;
};

class ArgumentParser {
public:
    ArgumentParser(int argc, char **argv);
    ~ArgumentParser();
    Flag& AddFlag(char* flag);
    Option& AddOption(char* option);
    bool Check(Flag& flag);
    bool Check(Option& option);
    const char* GetValue(Option& option);
private:
    char **argv;
    int argc;
    std::vector<Flag*> flags;
    std::vector<Option*> options;
};