//
// Copyright (c) 2025 railcpp
//
// Distributed under the Boost Software License, Version 1.0. (See accompanying
// file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
//

#ifndef __kweb_webapp_profile_hpp__
#define __kweb_webapp_profile_hpp__

#include <QtWebEngineWidgets>
#include <iostream>
#include <string>
#include <string_view>

namespace kweb
{

class profile
{
protected:
	std::string __name;
	std::string __url;
	std::string __user_agent;
protected:
	QWebEngineView & __view;
	QWebEngineProfile * __profile{nullptr};
	QWebEnginePage * __page{nullptr};
public:
	virtual ~profile()
	{
		if (__page)
		{
			delete __page;
			__page = nullptr;
		}
		if (__profile)
		{
			delete __profile;
			__profile = nullptr;
		}
	}
public:
	profile(
		QWebEngineView & view__,
		const std::string_view name__,
		const std::string_view url__,
		const std::string_view user_agent__
	):
		__name{name__},
		__url{url__},
		__user_agent{user_agent__},
		__view{view__},

		__profile{new QWebEngineProfile{__name.data(), &__view}},
		__page{new QWebEnginePage{__profile, &__view}}
	{
		__profile->setHttpUserAgent(user_agent__.data());

		__profile->setPersistentCookiesPolicy(QWebEngineProfile::ForcePersistentCookies);

		// todo
		QWebEngineProfile::defaultProfile()->setPersistentCookiesPolicy(QWebEngineProfile::ForcePersistentCookies);

		__view.setPage(__page);
		__view.load(QUrl{__url.data()});
		std::clog << "Profile is set: " << __name << std::endl;
	}
};	// class profile

}	// namespace kweb

#endif	// __kweb_webapp_profile_hpp__

