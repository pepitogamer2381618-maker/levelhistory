#include "GeodeNetwork.hpp"

using namespace geode::prelude;

void GeodeNetwork::setOkCallback(std::function<void(GeodeNetwork *)> ok) {
    _onOk = std::move(ok);
}

void GeodeNetwork::setErrorCallback(std::function<void(GeodeNetwork *)> error) {
    _onError = std::move(error);
}

void GeodeNetwork::setURL(std::string url) {
    _url = std::move(url);
}

void GeodeNetwork::setMethod(HttpMethod method) {
    _method = method;
}

std::string &GeodeNetwork::getResponse() {
    return _data;
}

GeodeNetwork::GeodeNetwork() = default;

void GeodeNetwork::send() {
    auto request = geode::utils::web::WebRequest();
    request.timeout(std::chrono::seconds(10));

    if (_method != MGet) {
        _data = "Error: unsupported HTTP method";
        if (_onError) _onError(this);
        return;
    }

    _listener.spawn(
        request.get(_url),
        [this](geode::utils::web::WebResponse response) {
            _data = response.string().unwrapOr("Not a string");

            if (response.ok()) {
                if (_onOk) _onOk(this);
            } else {
                if (_onError) _onError(this);
            }
        }
    );
}
