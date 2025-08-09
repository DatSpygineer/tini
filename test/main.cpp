#include "tini.hpp"

#include <print>

extern void example();

int main() {
	IniDocument doc({
		{
			"Test",
		{
				{ "A", "123" },
				{ "B", "456" },
				{ "C", "789" },
			}
		}
	});

	std::println("{}", doc.to_string());

	std::println("[Test]");
	std::println("{}", doc["Test"]);

	std::println("Test::A = {}\n", doc["Test"]["A"]);

	doc["NewGroup"]["NewKey"] = "NewValue";
	std::println("NewGroup::NewKey = {}\n", doc["NewGroup"]["NewKey"]);

	example();

	doc = R"(
		[GroupName]
		A = 123
		B = 456
		C = 789
	)"_ini;
	std::println("{}", doc);

	const IniDocument doc1 = {
		{
			"GroupName",
			{
				{ "A", "1" },
				{ "B", "2" },
				{ "C", "3" },
			}
		}
	};
	const IniDocument doc2 = {
		{
			"GroupName",
			{
				{ "D", "4" },
				{ "E", "5" },
				{ "F", "6" },
			}
		}
	};

	IniDocument doc3 = doc1 + doc2;
	std::println("{}", doc3);

	return 0;
}