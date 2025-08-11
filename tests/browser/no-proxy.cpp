#include "make_app.hpp"

int main()
{
	return tests::run(
		tests::make_app{
			"my_profile_google",	// profile name
			"https://www.google.com",	// Load URL
			true	// enable address bar
		}
	);
}
