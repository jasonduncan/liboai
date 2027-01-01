#include "../include/components/moderations.h"

liboai::Response liboai::Moderations::create(const std::string& input, std::optional<std::string> model) const & noexcept(false) {
	liboai::JsonConstructor jcon;
	jcon.push_back("input", input);
	jcon.push_back("model", std::move(model));
	
	Response res;
	res = this->Request(
		Method::HTTP_POST, this->openai_root_, "/moderations", "application/json",
		this->auth_.GetAuthorizationHeaders(),
		netimpl::components::Body {
			jcon.dump()
		},
		this->auth_.GetProxies(),
		this->auth_.GetProxyAuth(),
		this->auth_.GetMaxTimeout()
	);

	return res;
}

liboai::FutureResponse liboai::Moderations::create_async(const std::string& input, std::optional<std::string> model) const & noexcept(false) {
	return std::async(std::launch::async, &liboai::Moderations::create, this, input, model);
}

liboai::ApiResult liboai::Moderations::create_json(const nlohmann::json& body, const RequestOptions& options) const & {
    return detail::request(this->auth_, this->openai_root_, "POST", "/moderations", std::optional<nlohmann::json>{std::in_place, body}, {}, options);
}

std::future<liboai::ApiResult> liboai::Moderations::create_json_async(const nlohmann::json& body, const RequestOptions& options) const & {
    return std::async(std::launch::async, [this, body, options]() mutable { return this->create_json(body, options); });
}
