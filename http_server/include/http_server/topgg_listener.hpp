#pragma once

#include "guiding_light/helpers/format.tpp"
#include "guiding_light/internal/config_values.hpp"
#include "guiding_light/internal/logging.hpp"
#include "guiding_light/database/database.hpp"
#include "guiding_light/internal/cfg.hpp"
#include "guiding_light/internal/signal.hpp"
#include "guiding_light/handlers/topgg.hpp"
#include "guiding_light/resources/topgg_guild_vote_amount.hpp"
#include "guiding_light/resources/topgg_guild_choice.hpp"

#include "http_server/http_server.hpp"

#include "dpptgg/dpptgg.hpp"

inline dpp::cluster* topgg_cluster;
inline dpp::webhook DISCORD_TOPGG_WEBHOOK;

inline std::string TOPGG_WEBHOOK_LISTEN_IP;
inline uint16_t TOPGG_WEBHOOK_LISTEN_PORT;
inline std::map <std::string, std::vector <std::string>> secrets;

inline void configure_listener(std::string_view const path) {
	ENABLE_TOPGG = true;
	henifig::config_t const config(path);
	TOPGG_WEBHOOK_LISTEN_IP = config["TOPGG_WEBHOOK_LISTEN_IP"].get <std::string>();
	TOPGG_WEBHOOK_LISTEN_PORT = config["TOPGG_WEBHOOK_LISTEN_PORT"];
	secrets = cast <decltype(secrets)>(config["TOPGG_WEBHOOK_SECRETS"]);
	DISCORD_TOPGG_WEBHOOK = dpp::webhook(config["TOPGG_WEBHOOK_LINK"].get <std::string>());
}

inline dpp::job send_vote_info(dpptgg::topgg_request const& request) {
	request.request->set_status(500);
	dpptgg::vote_types const vote_type = request.vote_type;
	log(std::format("top.gg vote with type {}", cast <int16_t>(vote_type)));
	int16_t const weight = std::max(request.vote_weight, cast <uint8_t>(1));
	log(std::format("The vote weight is {}", weight));
	dpp::snowflake const user_id = request.user_platform_id;
	log(std::format("The user ID is {}", user_id));
	topgg_guild_choice_t const guild = co_await db::get <topgg_guild_choice_t>(user_id);
	if (guild.exists()) {
		topgg_guild_vote_amount_t curr_progress = co_await db::get <topgg_guild_vote_amount_t>(guild.guild_id);
		if (curr_progress.is_valid()) {
			curr_progress.votes += weight;
			if (curr_progress.exists()) {
				curr_progress = co_await db::update(curr_progress);
			}
			else {
				curr_progress.guild_id = guild.guild_id;
				curr_progress = co_await db::create(curr_progress);
			}
#ifdef GL_BOT_ENVIRONMENT
			if (curr_progress.is_valid()) {
				co_await topgg::vote(user_id, cast <int8_t>(weight), guild.guild_id);
			}
#endif
		}
	}
	topgg_cluster->execute_webhook(DISCORD_TOPGG_WEBHOOK, dpp::message(DISCORD_TOPGG_WEBHOOK.channel_id,
		std::format("{0} {1}", dpp::utility::user_mention(user_id), weight))
	);
	request.request->set_status(200);
}
