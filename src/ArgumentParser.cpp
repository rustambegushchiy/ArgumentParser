#include "ArgumentParser.hpp"
#include <iostream>

ArgumentParser::ArgumentParser(int argc, char **argv) {
	for (int i = 1; i < argc; i++) {
		flags.push_back(argv[i]);
	}
}
bool ArgumentParser::Check(std::string_view flag) {
	for (const auto& f : flags) {
		if (f == flag) { return true; }
	}
    return false;
}

bool ArgumentParser::CheckSequence(std::string_view sequence) {
	std::vector<std::string_view> s;
	size_t pos = 0;
	if (sequence.size() == 0) { return false; }
	while (pos < sequence.size()) {
		size_t start = sequence.find_first_not_of(' ', pos);
		if (start == std::string_view::npos) { break; }
		size_t end = sequence.find(' ', start);
		s.push_back(sequence.substr(start, end - start));
		if (end == std::string_view::npos) { break; }
		pos = end + 1;
	}
	if (s.size() > flags.size()) { return false; }
	if (s.size() > 1) {
		for (int i = 0; i < flags.size(); i++) {
			if (flags[i] == s[0]) {
				for (int j = i + 1; j < i + s.size(); j++) {
					if (flags[j] != s[j - i]) { break; }
					if (j - i == s.size() - 1) { return true; }
				}
			}
		}
	}
	else {
		for (const auto& f : flags) {
			if (f == s[0]) { return true; }
		}
	}
	return false;
}
std::string ArgumentParser::GetValue(std::string_view flag) {
	for (int i = 0; i < flags.size(); i++) {
		if (flags[i] == flag) {
			if (i + 1 < flags.size()) { return flags[i + 1]; }
			return "";
		}
	}
    return "";
}
