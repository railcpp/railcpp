//
// Copyright (c) 2025 railcpp
//
// Distributed under the Boost Software License, Version 1.0. (See accompanying
// file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
//

#ifndef __kweb_webapp_webapp_hpp__
#define __kweb_webapp_webapp_hpp__

#include <QGuiApplication>
#include <QtWidgets>
#include <QtWebEngineWidgets>
#include <iostream>
#include <vector>

#include <kweb/webapp/profile.hpp>
#include <kweb/webapp/proxy.hpp>

namespace kweb
{

class webapp: virtual protected QApplication
{
protected:
// type trait
	using self_type = kweb::webapp;
protected:
// member data
	int __width;
	int __height;
	std::string __title;
	std::string __url;
protected:
// member data qt
	QWidget * __window{nullptr};
	QGridLayout * __layout{nullptr};
	QWebEngineView * __view{nullptr};

	kweb::profile * __profile{nullptr};

protected:
// If __enable_address_bar is not true,
//		__toolbar, __address_bar will be not crated.
	bool __enable_address_bar = false;
	QToolBar * __toolbar = nullptr;
	QLineEdit * __address_bar = nullptr;
public:
// destructor
	virtual ~webapp()
	{
		std::clog << "Window is closing ..." << std::endl;

		this->remove_address_bar();

		if (__profile)
		{
			delete __profile;
			__profile = nullptr;
		}

		if (__view)
		{
			delete __view;
			__view = nullptr;
		}
		if (__layout)
		{
			delete __layout;
			__layout = nullptr;
		}
		if (__window)
		{
			delete __window;
			__window = nullptr;
		}
		std::clog << "Window is closed." << std::endl;
	}
protected:
	void remove_address_bar()
	{
		if (__address_bar)
		{
			delete __address_bar;
			__address_bar = nullptr;
			std::clog << "address bar is removed" << std::endl;
		}
		if (__toolbar)
		{
			delete __toolbar;
			__toolbar = nullptr;
			std::clog << "address toolbar is removed" << std::endl;
		}
	}
public:
// constructor
	webapp(
		int width__,
		int height__,
		const std::string_view title__,
		const std::string_view url__,
		const std::string_view user_agent__,
		int & argc,
		char ** argv,
		bool enable_address_bar__ = false
	):
		QApplication{argc, argv},
		__width{width__},
		__height{height__},
		__title{title__},
		__url{url__},
		__enable_address_bar{enable_address_bar__}
	{
		__window = new QWidget{};
		__window->resize(__width, __height);
		__window->setWindowTitle(__title.data());

		__layout = new QGridLayout(__window);
		__window->setLayout(__layout);

		if (__enable_address_bar)
		{
			__toolbar = new QToolBar{"URL:"};
			__address_bar = new QLineEdit();
			__toolbar->addWidget(__address_bar);
			__layout->addWidget(__toolbar);
			this->connect(
				__address_bar,
				&QLineEdit::returnPressed,
				[this]
				{
					QUrl url = QUrl::fromUserInput(this->__address_bar->text());
					this->__view->load(url);
					this->__view->setFocus();
					std::clog << "Connecting ... ";
					std::clog << std::endl;
				}
			);
		}

		__view = new QWebEngineView{__window};
		__layout->addWidget(__view);

		__profile = new kweb::profile{
			* __view,
			argv[0],
			url__,
			user_agent__,
		};

		__view->resize(__width, __height);
	}

public:
	virtual void resize(int width__, int height__)
	{
		__width = width__;
		__height = height__;
		__view->resize(__height, __height);
		__window->resize(__width, __height);
	}
protected:
// called by this->exec()
	virtual void show()
	{
		__window->show();
		__view->show();
	}
public:
	virtual int exec()
	{
		this->show();
		return dynamic_cast<QApplication &>(*this).exec();
	}
};	// class webapp

}	// namespace kweb

#endif	// __kweb_webapp_webapp_hpp__

