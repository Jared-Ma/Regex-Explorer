#include <cctype>
#include <iostream>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>


bool dfs(
	std::string_view input_string,
	int index,
	int curr_state,
	std::unordered_map<int, std::unordered_map<char, std::vector<int>>> const& state_transition_table
) {
	if (index == input_string.length() && curr_state == state_transition_table.size()) {
		return true;
	}

	if (state_transition_table.contains(curr_state)) {
		// check transitions at this input symbol
		if (index < input_string.length() && state_transition_table.at(curr_state).contains(input_string[index])) {
			for (int output_state : state_transition_table.at(curr_state).at(input_string[index])) {
				if (dfs(input_string, index + 1, output_state, state_transition_table)) {
					return true;
				}
			}
		}

		// check transitions for empty-expression: \0
		if (state_transition_table.at(curr_state).contains('\0')) {
			for (int output_state : state_transition_table.at(curr_state).at('\0')) {
				if (dfs(input_string, index, output_state, state_transition_table)) {
					return true;
				}
			}
		}
	}
	
	return false;
}

std::vector<std::string> split_subexpressions(std::string regex) {
	std::vector<std::string> subexpressions {};
	std::string subexpression {};

	for (char symbol : regex) {
		if (isalnum(symbol)) {
			if (!subexpression.empty()) {
				subexpressions.push_back(subexpression);
				subexpression.clear();
			}
			subexpression.push_back(symbol);
		}
	}

	if (!subexpression.empty()) {
		subexpressions.push_back(subexpression);
	}

	return subexpressions;
}

std::unordered_map<int, std::unordered_map<char, std::vector<int>>> parse_regex(std::string regex) {
	std::unordered_map<int, std::unordered_map<char, std::vector<int>>> state_transition_table {};

	std::vector<std::string> subexpressions = split_subexpressions(regex);

	std::cout << "[ ";
	for (std::string subexpression : subexpressions) {
		std::cout << subexpression << ' ';
	}
	std::cout << "]\n";


	for (int i = 0; i < subexpressions.size(); ++i) {
		std::unordered_map<char, std::vector<int>> transition_function {};
		
		for (char symbol : subexpressions[i]) {
			transition_function[symbol].push_back(i + 1);
		}

		state_transition_table[i] = transition_function;
	}

	return state_transition_table;
}

void print(std::unordered_map<int, std::unordered_map<char, std::vector<int>>> const& state_transition_table) {
	for (auto const& [state, transition_function] : state_transition_table) {
		std::cout << state << ": ";
		for (auto const& [input, output_states] : transition_function) {
			std::cout << input << ": [ ";
			for (int output_state : output_states) {
				std::cout << output_state << ' ';
			}
			std::cout << "] ";
		}
		std::cout << "\n";
	}
}

int main() {
	std::unordered_map<int, std::unordered_map<char, std::vector<int>>> state_transition_table {};
	
	// (a|b)b+c
	state_transition_table[0]['a'].push_back(1);
	state_transition_table[0]['b'].push_back(1);
	state_transition_table[1]['b'].push_back(1);
	state_transition_table[1]['b'].push_back(2);
	state_transition_table[2]['c'].push_back(3);

	print(state_transition_table);

	//int start_state = 0;
	//int final_state = static_cast<int>(state_transition_table.size());

	//std::cout << "start_state : " << start_state << '\n';
	//std::cout << "final_state : " << final_state << '\n';

	std::cout << std::boolalpha << dfs("abc", 0, 0, state_transition_table) << '\n';
	std::cout << std::boolalpha << dfs("bc", 0, 0, state_transition_table) << '\n';
	std::cout << std::boolalpha << dfs("bbc", 0, 0, state_transition_table) << '\n';
	std::cout << std::boolalpha << dfs("abbcc", 0, 0, state_transition_table) << '\n';
	std::cout << std::boolalpha << dfs("abbc", 0, 0, state_transition_table) << '\n';
	std::cout << std::boolalpha << dfs("abbbbbbc", 0, 0, state_transition_table) << '\n';
	std::cout << std::boolalpha << dfs("", 0, 0, state_transition_table) << '\n';
	std::cout << '\n';

	state_transition_table = parse_regex("abc");

	state_transition_table.clear();

	// a
	state_transition_table[0]['\0'].push_back(1);
	state_transition_table[1]['a'].push_back(2);
	state_transition_table[2]['\0'].push_back(3);

	print(state_transition_table);

	//int start_state = 0;
	//int final_state = static_cast<int>(state_transition_table.size());

	std::cout << std::boolalpha << dfs("a", 0, 0, state_transition_table) << '\n';
	std::cout << std::boolalpha << dfs("ab", 0, 0, state_transition_table) << '\n';
	std::cout << std::boolalpha << dfs("aa", 0, 0, state_transition_table) << '\n';
	std::cout << std::boolalpha << dfs("", 0, 0, state_transition_table) << '\n';
	std::cout << '\n';

	// "" empty expression test
	state_transition_table.clear();
	state_transition_table[0]['\0'].push_back(1);

	print(state_transition_table);

	std::cout << std::boolalpha << dfs("", 0, 0, state_transition_table) << '\n';
	std::cout << std::boolalpha << dfs("a", 0, 0, state_transition_table) << '\n';
	std::cout << '\n';

	// "" empty table test
	state_transition_table.clear();

	print(state_transition_table);

	std::cout << std::boolalpha << dfs("", 0, 0, state_transition_table) << '\n';
	std::cout << std::boolalpha << dfs("a", 0, 0, state_transition_table) << '\n';
	std::cout << '\n';
}
