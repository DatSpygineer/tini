# Tiny INI

Single header ini parser library using C++ 23.

## Examples:
You can initialize an IniDocument using initializer lists
```c++
IniDocument doc = {
    {
        "GroupName",
        {
            { "A", "Value" },
            { "B", "Value" },
            { "C", "Value" },
        }
    },
    {
        "Another Group",
        {
            { "D", "123" },
            { "E", "456" },
            { "F", "789" }
        }
    }
};
```
You can add new groups or key-value pairs using access operators
```c++
IniDocument doc;
doc["GroupName"]["A"] = "Value";
doc["GroupName"]["B"] = "Value";
doc["GroupName"]["C"] = "Value";
```
You can parse strings or istream classes
```c++
std::ifstream ifs("example.ini");
IniDocument doc1 = IniDocument::Parse(ifs);
IniDocument doc2 = IniDocument::ParseString("[GroupName]\nA = 123\nB = 456\nC = 789\n");
```
Alternatively, you can use a string literal operator:
```c++
IniDocument doc = R"(
[GroupName]
A = 123
B = 456
C = 789
)"_ini;
```
You can iterate over the groups and pairs:
```c++
for (const auto& [ group_name, group_pairs ] : doc2) {
    for (const auto& [ key, value ] : group_pairs) {
        std::println("{}::{} = {}", group_name, key, value);
    }
}
/* Prints out:
GroupName::A = 123
GroupName::B = 456
GroupName::C = 789
 */
```
Ini document can be printed using std::format or std::print from C++ 23
```c++
std::println("{}", doc2);
/* Prints out:
[GroupName]
A = 123
B = 456
C = 789
 */
```
Documents can be merged together
```c++
IniDocument doc1 = {
    {
        "GroupName",
        {
            { "A", "1" },
            { "B", "2" },
            { "C", "3" },
        }
    }
};
IniDocument doc2 = {
    {
        "GroupName",
        {
            { "D", "4" },
            { "E", "5" },
            { "F", "6" },
        }
    }
};

// Same as: IniDocument doc3 = doc1.merge(doc2);
IniDocument doc3 = doc1 + doc2;
std::println("{}", doc3);
/* Prints out:
[GroupName]
A = 1
B = 2
C = 3
D = 4
E = 5
F = 6
*/
```