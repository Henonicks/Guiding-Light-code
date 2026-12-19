#pragma once

#define CROW_STATIC_DIRECTORY "../resources"
#define CROW_STATIC_ENDPOINT "/<path>"
#include <crow.h>

inline std::string WEBSITE_LISTEN_IP;
inline uint16_t WEBSITE_LISTEN_PORT;

struct the_best_middleware_ever_made {
	struct context {};

	void before_handle(crow::request& request, crow::response& response, context&) {
		try {
			const auto request_path = get_path_points(request.url);
			std::filesystem::path curr_path = "../resources";
			for (const std::string& x : request_path) {
				bool flag{};
				for (const auto& y : std::filesystem::directory_iterator(curr_path)) {
					if (to_lower(x) == to_lower(y.path().filename())) {
						curr_path /= y.path().filename();
						flag = true;
						break;
					}
				}
				if (!flag) {
					log("The request hit nothing.");
					response.code = 404;
					response.end();
					return;
				}
			}
			if (is_directory(curr_path)) {
				log("The request hit a directory.");
				std::filesystem::path const redirect_path = curr_path / ".redirect.hfg";
				if (std::filesystem::is_regular_file(redirect_path)) {
					try {
						log("Trying to redirect.");
						henifig::config_t const redirect_config(redirect_path.string());
						response.redirect(redirect_path.filename() / redirect_config["Location"]);
						response.end();
					}
					catch (henifig::parse_exception const& e) {
						if (e.what() == henifig::error_messages[henifig::FILE_OPEN_FAILED]) {
							log("But there's no redirect config in this directory. This shouldn't be possible though!");
							response.code = NOT_FOUND;
							response.end();
						}
						else {
							log("The redirect config could not be parsed!");
							response.code = INTERNAL_SERVER_ERROR;
							response.end();
						}
					}
					catch (henifig::retrieval_exception const&) {
						log("Error accessing the redirect path!");
						response.code = INTERNAL_SERVER_ERROR;
						response.end();
					}
					catch (std::exception const& e) {
						log(std::format("Error redirecting! What: {}", e.what()));
						response.code = INTERNAL_SERVER_ERROR;
						response.end();
					}
					return;
				}
				response.code = NOT_FOUND;
				response.end();
			}
			else {
				log("The request hit a file.");
				try {
					std::string curr_path_relative = curr_path.string().substr(
						std::string_view("../resources/").size()
					);
					crow::utility::sanitize_filename(curr_path_relative);
					response.set_static_file_info_unsafe("../resources/" + curr_path_relative);
					response.end();
					log("File read, served.");
				}
				catch (std::exception const& e) {
					response.code = INTERNAL_SERVER_ERROR;
					response.end();
					log(std::format("Error reading the file! What: {}", e.what()));
				}
			}
		}
		catch (std::exception const& e) {
			log(std::format("Uncaught exception while serving! What: {}", e.what()));
			response.code = INTERNAL_SERVER_ERROR;
			response.end();
		}
	}

	void after_handle(crow::request&, crow::response&, context&) {}
};

inline void configure_website(std::string_view const path) {
	henifig::config_t const config(path);
	WEBSITE_LISTEN_IP = config["WEBSITE_LISTEN_IP"].get <std::string>();
	WEBSITE_LISTEN_PORT = config["WEBSITE_LISTEN_PORT"];
}
