//
// Copyright (c) 2025 railcpp
//
// Distributed under the Boost Software License, Version 1.0. (See accompanying
// file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
//

#ifndef __kweb_webapp_proxy_hpp__
#define __kweb_webapp_proxy_hpp__

#include <QtWebEngineWidgets>

namespace kweb
{

class set_proxy_class
{
protected:
	QNetworkProxy * __proxy{nullptr};
public:
	virtual ~set_proxy_class()
	{
		if (__proxy)
		{
			delete __proxy;
			__proxy = nullptr;
		}
	}
public:
	set_proxy_class() = default;
public:
	void operator()(
		const std::string_view host__,
		const unsigned short port__
	)
	{
		if (__proxy)
		{
			delete __proxy;
			__proxy = nullptr;
		}
		__proxy = new QNetworkProxy{
			QNetworkProxy::HttpProxy,
			host__.data(),
			port__
			// user
			// password
		};
		QNetworkProxy::setApplicationProxy(* __proxy);
	}
};

inline auto set_proxy = kweb::set_proxy_class{};

}	// namespace kweb

#endif	// __kweb_webapp_proxy_hpp__

