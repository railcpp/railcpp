#ifndef __kweb_tests_make_app_hpp__
#define __kweb_tests_make_app_hpp__

#include <kweb/webapp.hpp>
#include <iostream>
#include <vector>
#include <boost/assert.hpp>

#include "config.hpp"

namespace tests
{

class make_app
{
protected:
	const std::string __profile_name;
	const std::string __proxy_host;
	const unsigned short __proxy_port;
	const std::string __url;

	const std::vector<const char *> __args;
	int __argc;
	char ** __argv;

	kweb::webapp * __app{nullptr};
public:
	make_app(
		const std::string_view profile_name__,
		const std::string_view proxy_host__,
		const unsigned short proxy_port__,
		const std::string_view url__,
		bool enable_address_bar__,
		const std::string_view user_agent__
	):
		__profile_name{profile_name__},
		__proxy_host{proxy_host__},
		__proxy_port{proxy_port__},
		__url{url__},
		__args{__profile_name.data()},
		__argc{static_cast<int>(__args.size())},
		__argv{const_cast<char **>(&__args[0])}
	{
		BOOST_ASSERT_MSG(__argc == 1, "Only one profile is allowed");
		std::cout << "Profile: " << __profile_name << std::endl;
		kweb::set_proxy(__proxy_host, __proxy_port);

		__app = new kweb::webapp{
			1440, 900,
			__profile_name.data(),
			__url.data(),
			user_agent__,
			__argc,
			__argv,
			enable_address_bar__
		};
	}

	make_app(
		const std::string_view profile_name__,
		const std::string_view url__,
		bool enable_address_bar__ = false,
		const std::string_view user_agent__ = tests::config::user_agent_default
	):
		make_app{
			profile_name__,
			tests::config::proxy_host,
			tests::config::proxy_port,
			url__,
			enable_address_bar__,
			user_agent__
		}
	{
	}
public:
	virtual ~make_app()
	{
		if (__app)
		{
			delete __app;
			__app = nullptr;
		}
	}
public:
	int run()
	{
		return __app->exec();
	}
};

class run_app
{
public:
	int operator()(tests::make_app && app) const
	{
		try
		{
			return std::move(app).run();
		}
		catch (const std::exception & e)
		{
			std::cerr << "c++ std::exception:\n" << e.what() << std::endl;
			return 1;
		}
		catch (...)
		{
			std::cerr << "c++ unknown exception" << std::endl;
			return 2;
		}
	}
};

inline auto run = tests::run_app{};

}	// namespace tests

#endif	// __kweb_tests_make_app_hpp__

