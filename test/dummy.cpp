#include "tini.hpp"

#include <print>

void example() {
	try {
		const IniDocument doc2 = IniDocument::ParseString(
			"[Test]\n"
			"x = 123\n"
			"y = 456\n"
			"z = 789\n"
			"[Another Group]\n"
			"test = \"test test\""
		);
		std::println("{}", doc2);
	} catch (const std::exception& e) {
		std::println("Error: {}", e.what());
	}
}