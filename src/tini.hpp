#pragma once

#include <iostream>
#include <fstream>
#include <sstream>
#include <filesystem>
#include <stdexcept>
#include <string>
#include <format>
#include <algorithm>
#include <functional>
#include <map>

class IniIOException final : public std::runtime_error {
public:
	explicit IniIOException(const std::string& msg) : std::runtime_error(msg) {}
};
class IniUndefinedException final : public std::runtime_error {
public:
	explicit IniUndefinedException(const std::string& msg) : std::runtime_error(msg) {}
};
class IniSyntaxException final : public std::runtime_error {
public:
	IniSyntaxException(const std::string& msg, size_t line_index) : std::runtime_error(std::format("Ini line {}: {}", line_index, msg)) { }
};
class IniIndexOutOfRangeException final : public std::runtime_error {
public:
	explicit IniIndexOutOfRangeException(const std::string& msg) : std::runtime_error(msg) { }
};

/**
 *  This structure used for initializing an ini groups, this struct represents a key-value pair.
 */
struct IniPair {
	std::string key, value;

	IniPair(const std::string& key, const std::string& value) : key(key), value(value) { }
	IniPair(std::string&& key, std::string&& value) : key(std::move(key)), value(std::move(value)) { }
};

/**
 * This structure used for initializing an ini document, this struct represents a group of key-value pairs.
 */
struct IniGroup {
	std::string name;
	std::vector<IniPair> pairs;

	explicit IniGroup(const std::string& name) : name(name) { }
	explicit IniGroup(std::string&& name) noexcept : name(std::move(name)) { }
	IniGroup(const std::string& name, const std::initializer_list<IniPair>& values) : name(name), pairs(values) { }
	IniGroup(std::string&& name, const std::initializer_list<IniPair>& values) noexcept : name(std::move(name)), pairs(values) { }
};

/**
 * This class represents an ini document, with functions to add, set and get values and groups.
 */
class IniDocument {
public:
	/**
	 * Alias for the internal group type
	 */
	using InternalGroup = std::map<std::string, std::string>;
	/**
	 * Alias for the internal map type
	 */
	using InternalMap = std::map<std::string, InternalGroup>;

	/**
	 * Create an empty IniDocument
	 */
	IniDocument() = default;
	/**
	 * Initialize IniDocument from an initializer list.
	 * @param groups Initializer list, containing the groups to create.
	 */
	IniDocument(const std::initializer_list<IniGroup>& groups);

	IniDocument(const IniDocument& other) = default;
	IniDocument(IniDocument&& other) noexcept = default;

	IniDocument& operator=(const IniDocument& other) = default;
	IniDocument& operator=(IniDocument&& other) noexcept = default;

	/**
	 * Add a new group to the document.
	 * @param name Group's name.
	 * @return Return true if the group was created.
	 */
	bool add_group(const std::string& name);

	/**
	 * Get a group from the document or add new if not existing yet.
	 * @param group_name Group's name.
	 * @return Return a reference to the specified group
	 */
	InternalGroup& get_group(const std::string& group_name);

	/**
	 * Get a group from the document, if the group doesn't exist, throws exception @c IniUndefinedException
	 * @param group_name Group's name.
	 * @return Return a reference to the specified group
	 * @exception IniUndefinedException This exception throw, if the group cannot be found.
	 */
	const InternalGroup& get_group(const std::string& group_name) const;

	/**
	 * Get the internal map of groups.
	 * @return Return a reference to the internal map.
	 */
	constexpr const InternalMap& get_groups() const { return m_data; }
	/**
	 * Get the internal map of groups.
	 * @return Return a reference to the internal map.
	 */
	InternalMap& get_groups();

	/**
	 * Set or add new key-value pair. This function creates new group if needed.
	 * @param group_name Target group name.
	 * @param key Key-value pair's keyword.
	 * @param value Key-value pair's value.
	 */
	void set_value(const std::string& group_name, const std::string& key, const std::string& value);

	/**
	 * Get a key-value pair, or return a default value if it doesn't exist.
	 * @param group_name Target group name.
	 * @param key Key-value pair's keyword.
	 * @param default_value Default value to return, if key-value pair cannot be found.
	 * @return Return the key-value pair value or the default value.
	 */
	[[nodiscard]] std::string get_value(const std::string& group_name, const std::string& key, const std::string& default_value = "") const;

	/**
	 * Check if the document contains a specific group.
	 * @param group_name Target group name.
	 * @return Return whether the group exists in this document or not.
	 */
	[[nodiscard]] bool contains_group(const std::string& group_name) const;

	/**
	 * Check if the document contains a specific key-value pair.
	 * @param group_name Target group name.
	 * @param key Target pair's keyword.
	 * @return Return whether the pair exists in this document or not.
	 */
	[[nodiscard]] bool contains_value(const std::string& group_name, const std::string& key) const;

	/**
	 * Merge two ini documents, if there are matching key-value pairs and @c override_identical is set to 'true', those values will be copied and overwritten.
	 * @param other Document to merge into this document.
	 * @param override_identical If set to @c true, matching key-value paris will be overwritten.
	 * @return Return the merged document.
	 */
	[[nodiscard]] IniDocument merge(const IniDocument& other, bool override_identical) const;

	/**
	 * Merge ini document into this document. If there are matching key-value pairs and @c override_identical is set to 'true', those values will be copied and overwritten.
	 * @param other Document to merge into this document.
	 * @param override_identical If set to @c true, matching key-value paris will be overwritten.
	 * @return Return a reference to this document.
	 */
	[[nodiscard]] IniDocument& append(const IniDocument& other, bool override_identical);
	/**
	 * Merge two ini documents, identical key-value pairs are ignored.
	 * @param other Document to merge into this document.
	 * @return Return the merged document.
	 */
	[[nodiscard]] IniDocument operator+(const IniDocument& other) const;
	/**
	 * Merge ini document into this document, identical key-value pairs are ignored.
	 * @param other Document to merge into this document.
	 * @return Return a reference to this document.
	 */
	[[nodiscard]] IniDocument& operator+=(const IniDocument& other);

	/**
	 * Get a key-value pair, if it doesn't exist, a new pair will be created.
	 * @param index std::pair to index group and key-value pair.
	 * @return Return a reference to the pair value.
	 */
	[[nodiscard]] std::string& operator[](const std::pair<std::string, std::string>& index);
	/**
	 * Get a key-value pair, throws exception @c IniUndefinedException on failure.
	 * @param index std::pair to index group and key-value pair.
	 * @return Return a reference to the pair value.
	 * @exception IniUndefinedException This exception throw, if the pair cannot be found.
	 */
	[[nodiscard]] const std::string& operator[](const std::pair<std::string, std::string>& index) const;

	/**
	 * Get a group as std::map, if it doesn't exist, a new group will be created.
	 * @param group_name Target group name.
	 * @return Return a reference to the group.
	 */
	[[nodiscard]] InternalGroup& operator[](const std::string& group_name);
	/**
	 * Get a group as std::map, throws exception @c IniUndefinedException on failure.
	 * @param group_name Target group name.
	 * @return Return a reference to the group.
	 * @exception IniUndefinedException This exception throw, if the group cannot be found.
	 */
	[[nodiscard]] const InternalGroup& operator[](const std::string& group_name) const;

	/**
	 * Clear all entries
	 */
	void clear();

	[[nodiscard]] auto begin() { return m_data.begin(); }
	[[nodiscard]] auto end() { return m_data.end(); }
	[[nodiscard]] auto begin() const { return m_data.begin(); }
	[[nodiscard]] auto end() const { return m_data.end(); }

	/**
	 * Write the document out to a file at the specified path.
	 * @param path Output file path.
	 */
	void write(const std::filesystem::path& path) const;

	/**
	 * Write the document out into a stream.
	 * @param stream Target stream.
	 */
	void write(std::ostream& stream) const;

	/**
	 * Write the document out as a string.
	 * @return Returns the ini document as a string.
	 */
	[[nodiscard]] std::string to_string() const;

	/**
	 * Read and parse ini file.
	 * @param path Ini file to read.
	 * @return Return the parsed document.
	 * @exception IniSyntaxException This exception thrown on a syntax error.
	 */
	static IniDocument Parse(const std::filesystem::path& path);

	/**
	 * Read and parse ini data from a stream.
	 * @param stream Input stream to read.
	 * @return Return the parsed document.
	 * @exception IniSyntaxException This exception thrown on a syntax error.
	 */
	static IniDocument Parse(std::istream& stream);

	/**
	 * Parse ini data from a string.
	 * @param str Input string to parse.
	 * @return Return the parsed document.
	 * @exception IniSyntaxException This exception thrown on a syntax error.
	 */
	static IniDocument ParseString(const std::string& str);
private:
	InternalMap m_data;

	enum class ParserState {
		Default,
		Comment,
		GroupName,
		Keyword,
		PostKeyword,
		Value
	};
	enum class EscapeParserState {
		None,
		Octal,
		Hexadecimal
	};
};

inline IniDocument::IniDocument(const std::initializer_list<IniGroup>& groups) {
	for (const auto& [ group_name, group ] : groups) {
		add_group(group_name);
		for (const auto& [ key, value ] : group) {
			set_value(group_name, key, value);
		}
	}
}

inline bool IniDocument::add_group(const std::string& name) {
	if (m_data.contains(name)) {
		return false;
	}
	m_data.emplace(name, InternalGroup { });
	return true;
}

inline IniDocument::InternalGroup& IniDocument::get_group(const std::string& group_name) {
	if (!m_data.contains(group_name)) {
		m_data.emplace(group_name, InternalGroup { });
	}
	return m_data.at(group_name);
}

inline const IniDocument::InternalGroup& IniDocument::get_group(const std::string& group_name) const {
	if (!m_data.contains(group_name)) {
		throw IniUndefinedException(std::format(R"(Group "{}" is undefined)", group_name));
	}
	return m_data.at(group_name);
}

inline IniDocument::InternalMap& IniDocument::get_groups() {
	return m_data;
}

inline void IniDocument::set_value(const std::string& group_name, const std::string& key, const std::string& value) {
	if (!m_data.contains(group_name)) {
		add_group(group_name);
	}
	if (!m_data.at(group_name).contains(key)) {
		m_data.at(group_name).emplace(key, value);
	} else {
		m_data.at(group_name).at(key) = value;
	}
}

inline std::string IniDocument::get_value(const std::string& group_name, const std::string& key, const std::string& default_value) const {
	if (m_data.contains(group_name) && m_data.at(group_name).contains(key)) {
		return m_data.at(group_name).at(key);
	}
	return default_value;
}

inline bool IniDocument::contains_group(const std::string& group_name) const {
	return m_data.contains(group_name);
}

inline bool IniDocument::contains_value(const std::string& group_name, const std::string& key) const {
	return m_data.contains(group_name) && m_data.at(group_name).contains(key);
}

inline IniDocument IniDocument::merge(const IniDocument& other, const bool override_identical) const {
	IniDocument result = *this;
	for (const auto& [ group_name, group_pairs ] : other) {
		for (const auto& [ key, value ] : group_pairs) {
			if (const auto contains = result.contains_value(group_name, key);
				(contains && override_identical) || !contains) {
				result[group_name][key] = value;
			}
		}
	}
	return result;
}

inline IniDocument& IniDocument::append(const IniDocument& other, const bool override_identical) {
	for (const auto& [ group_name, group_pairs ] : other) {
		for (const auto& [ key, value ] : group_pairs) {
			if (const auto contains = contains_value(group_name, key);
				(contains && override_identical) || !contains) {
				(*this)[group_name][key] = value;
			}
		}
	}
	return *this;
}

inline IniDocument IniDocument::operator+(const IniDocument& other) const {
	return merge(other, false);
}

inline IniDocument& IniDocument::operator+=(const IniDocument& other) {
	return append(other, false);
}

inline std::string& IniDocument::operator[](const std::pair<std::string, std::string>& index) {
	if (!contains_group(index.first)) {
		m_data.emplace(index.first, InternalGroup { });
	}
	if (!contains_value(index.first, index.second)) {
		m_data.at(index.first).emplace(index.second, "");
	}
	return m_data.at(index.first).at(index.second);
}

inline const std::string& IniDocument::operator[](const std::pair<std::string, std::string>& index) const {
	if (!contains_value(index.first, index.second)) {
		throw IniUndefinedException(std::format(R"(Key-value pair "{}" in group "{}" is undefined!)", index.second, index.first));
	}
	return m_data.at(index.first).at(index.second);
}

inline IniDocument::InternalGroup& IniDocument::operator[](const std::string& group_name) {
	return get_group(group_name);
}

inline const IniDocument::InternalGroup& IniDocument::operator[](const std::string& group_name) const {
	return get_group(group_name);
}

inline void IniDocument::clear() {
	m_data.clear();
}

inline void IniDocument::write(const std::filesystem::path& path) const {
	std::ofstream ofs(path);
	write(ofs);
}
inline void IniDocument::write(std::ostream& stream) const {
	for (const auto& [group_name, group] : m_data) {
		stream << "[" << group_name << "]" << std::endl;

		for (const auto& [key, value] : group) {
			std::string key_processed;
			if (key.contains(' ') || key.contains('\t')) {
				key_processed = std::format("\"{}\"", key);
			} else {
				key_processed = key;
			}

			std::string value_processed;
			if (value.contains(' ') || key.contains('\t')) {
				value_processed = std::format("\"{}\"", value);
			} else {
				value_processed = value;
			}
			stream << key_processed << " = " << value_processed << std::endl;
		}
	}
}
inline std::string IniDocument::to_string() const {
	std::ostringstream oss;
	write(oss);
	return oss.str();
}

inline IniDocument IniDocument::Parse(const std::filesystem::path& path) {
	std::ifstream ifs(path);
	return Parse(ifs);
}
inline IniDocument IniDocument::Parse(std::istream& stream) {
	IniDocument doc;

	std::string current_group, escape_sequence, keyword, value;
	int c;
	size_t line_i = 1;
	auto state = ParserState::Default;
	auto escape_state = EscapeParserState::None;
	char q = 0;
	bool escape = false;

	auto process_string = [&](std::string& target_buffer) {
		if (q != 0 && c == '\n') {
			throw IniSyntaxException("Unexpected new line in string literal", line_i);
		}
		if (escape) {
			switch (escape_state) {
				case EscapeParserState::None: {
					if ((q != 0 && (c == '\'' || c == '"')) || c == '\\' || (q == 0 && std::isspace(c))) {
						target_buffer.push_back(static_cast<char>(c));
					} else if (std::isdigit(c)) {
						escape_sequence.push_back(static_cast<char>(c));
						escape_state = EscapeParserState::Octal;
					} else if (c == 'x' || c == 'X') {
						escape_state = EscapeParserState::Hexadecimal;
					} else {
						throw IniSyntaxException(std::format("Unexpected character '{}'", static_cast<char>(c)), line_i);
					}
					escape = false;
				} break;
				case EscapeParserState::Octal: {
					if (escape_sequence.size() < 3 && c >= '0' && c <= '7') {
						escape_sequence.push_back(static_cast<char>(c));
					} else {
						target_buffer.push_back(static_cast<char>(std::stoul(escape_sequence, nullptr, 8)));
						if (c < '0' || c > '7') {
							target_buffer.push_back(static_cast<char>(c));
						}

						escape_sequence.clear();
						escape_state = EscapeParserState::None;
						escape = false;
					}
				} break;
				case EscapeParserState::Hexadecimal: {
					if (escape_sequence.size() < 4 && (std::isdigit(c) || std::tolower(c) >= 'a' && std::tolower(c) <= 'f')) {
						escape_sequence.push_back(static_cast<char>(c));
					} else {
						target_buffer.push_back(static_cast<char>(std::stoul(escape_sequence, nullptr, 16)));
						if (std::isdigit(c) || std::tolower(c) >= 'a' && std::tolower(c) <= 'f') {
							target_buffer.push_back(static_cast<char>(c));
						}

						escape_sequence.clear();
						escape_state = EscapeParserState::None;
						escape = false;
					}
				} break;
			}
		} else {
			if (c == '\\') {
				escape = true;
			} else {
				if ((q == 0 && std::isspace(c)) || (q != 0 && c == q)) {
					if (c == '\n') {
						++line_i;
					}
					return true;
				} else {
					target_buffer.push_back(static_cast<char>(c));
				}
			}
		}
		return false;
	};

	do {
		c = stream.get();
		if (c == EOF || c == 0) {
			break;
		}

		switch (state) {
			default:
			case ParserState::Default: {
				if (c == '[') {
					current_group.clear();
					state = ParserState::GroupName;
				} else if (c == '#' || c == ';') {
					state = ParserState::Comment;
				} else if (c == '\'' || c == '"') {
					q = static_cast<char>(c);
					keyword.clear();
					state = ParserState::Keyword;
				} else if (!std::isspace(c)) {
					q = 0;
					keyword.clear();
					keyword.push_back(static_cast<char>(c));
					state = ParserState::Keyword;
				} else if (c == '\n') {
					++line_i;
				}
			} break;
			case ParserState::Comment: {
				if (c == '\n') {
					++line_i;
					state = ParserState::Default;
				}
			} break;
			case ParserState::GroupName: {
				if (c == ']') {
					doc.add_group(current_group);
					state = ParserState::Default;
				} else {
					if (c == '\n') {
						throw IniSyntaxException("Unexpected new line in group name", line_i);
					}
					current_group.push_back(static_cast<char>(c));
				}
			} break;
			case ParserState::Keyword: {
				if (process_string(keyword)) {
					state = ParserState::PostKeyword;
				}
			} break;
			case ParserState::PostKeyword: {
				if (q != 0) {
					q = 0;
				}
				if (!std::isspace(c)) {
					if (c == '=') {
						state = ParserState::Value;
					} else {
						throw IniSyntaxException("Expected delimiter '=' after keyword!", line_i);
					}
				} else if (c == '\n') {
					++line_i;
				}
			} break;
			case ParserState::Value: {
				if (value.empty() && q == 0) {
					// Ignore leading white space
					if (std::isspace(c)) {
						if (c == '\n') {
							++line_i;
						}
					} else if (c == '\'' || c == '"') {
						q = static_cast<char>(c);
					} else {
						value.push_back(static_cast<char>(c));
					}
				} else {
					if (process_string(value)) {
						doc.set_value(current_group, keyword, value);
						value.clear();
						state = ParserState::Default;
					}
				}
			} break;
		}
	} while (!stream.eof());

	if (state == ParserState::Keyword || state == ParserState::PostKeyword) {
		throw IniSyntaxException("Expected a value after keyword", line_i);
	}
	if (state == ParserState::Value) {
		if (q == 0) {
			doc.set_value(current_group, keyword, value);
		} else {
			throw IniSyntaxException("String literal is not closed", line_i);
		}
	}

	return doc;
}
inline IniDocument IniDocument::ParseString(const std::string& str) {
	std::istringstream iss(str);
	return Parse(iss);
}

template<>
struct std::formatter<IniDocument::InternalGroup> {
	template<class ParseContext>
	constexpr ParseContext::iterator parse(ParseContext& ctx) {
		return ctx.end();
	}
	template<class FmtContext>
	FmtContext::iterator format(const IniDocument::InternalGroup& map, FmtContext& ctx) const {
		std::ostringstream oss;
		for (const auto& [ key, value ] : map) {
			oss << key << " = " << value << std::endl;
		}
		return std::ranges::copy(std::move(oss).str(), ctx.out()).out;
	}
};
template<>
struct std::formatter<IniDocument> {
	template<class ParseContext>
	constexpr ParseContext::iterator parse(ParseContext& ctx) {
		return ctx.end();
	}
	template<class FmtContext>
	FmtContext::iterator format(const IniDocument& doc, FmtContext& ctx) const {
		return std::format_to(ctx.out(), "{}", doc.to_string());
	}
};

/**
 * Parse a string literal into an IniDocument.
 * @param str String to parse.
 * @param len Literal's length.
 * @return Return the parsed document.
 * @exception IniSyntaxException This exception thrown on a syntax error.
 */
inline IniDocument operator""_ini(const char* str, const size_t len) {
	return IniDocument::ParseString(std::string(str, len));
}