//============================================================================
// Name        : Mingularity
// Author      : M.M.M | MasterMindingASF
// Version     : In development
// Copyright   :
// Description : My own compiled programming language
//============================================================================

#include <iostream>
#include <string>
#include <vector>
#include <filesystem>

struct compile_option {
	std::vector<std::filesystem::path> source_files;
	bool showcase = false;
	std::filesystem::path output_file = "OGAS.exe";
};

std::vector<std::string> split_string(std::string& a_user_input) {
	std::vector<std::string> arguments;
	std::string information;

	if(!a_user_input.empty()) {
		for(char chr : a_user_input) {
			if(chr == ' ') {
				arguments.push_back(information);
				information = "";
			}
			else{
				information += chr;
			}
		}
	}
	if(!information.empty()) {
		arguments.push_back(information);
	}
	return arguments;
}

compile_option set_options(const std::vector<std::string>& a_arguments) {
	compile_option option;

	for(const auto& i : a_arguments) {
		std::filesystem::path section(i);
		if(section.extension() == ".mh" && std::filesystem::exists(section)) {
			option.source_files.push_back(section);
		}
		else if(section == "-s") {
			option.showcase = true;
		}
		else if(section.extension() == ".exe") {
			option.output_file = section;
		}
		else {
			std::cout << "Unable to find " << section << " or it doesn't exist." << '\n';
		}
	}
	return option;
}

int main() {
	std::string user_input;
	std::getline(std::cin, user_input);

	std::vector<std::string> arguments = split_string(user_input);
	compile_option option;

	option = set_options(arguments);

	for(const auto& i : option.source_files) {
		std::cout << "Source Files: " << i << '\n';
	}
	std::cout << "Showcase: " << option.showcase << '\n';
	std::cout << "Ouput file name: " << option.output_file << '\n';

	return 0;
}
