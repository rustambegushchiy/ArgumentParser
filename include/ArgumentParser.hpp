#pragma once
#include <string>
#include <vector>


class ArgumentParser {
public:
    ArgumentParser(int argc, char **argv);

    bool Check(std::string_view flag);
	bool CheckSequence(std::string_view flags);
    std::string GetValue(std::string_view flag);

private:
    std::vector<std::string> flags;
};
