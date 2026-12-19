#pragma once

#include <string>
#include <vector>

enum response_codes : uint16_t {
	OK = 200,
	NO_CONTENT = 204,
	MOVED_PERMANENTLY = 301,
	NOT_FOUND = 404,
	INTERNAL_SERVER_ERROR = 500,
};

inline std::vector <std::string> get_path_points(std::string_view const path) {
	std::vector <std::string> res;
	std::string curr_point;
	for (char const x : path) {
		if (x == '/') {
			if (!curr_point.empty()) {
				res.push_back(curr_point);
				curr_point.clear();
			}
		}
		else {
			curr_point += x;
		}
	}
	if (!curr_point.empty()) {
		res.push_back(curr_point);
	}
	return res;
}

inline std::string to_lower(std::string str) {
	for (char& x : str) {
		x = std::tolower(x);
	}
	return str;
}
