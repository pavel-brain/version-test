#include <iostream>
#include <tchar.h>
#include <../ver-test.h>

int _tmain(int argc, _TCHAR* argv[])
{

	std::cout << APP_NAME " v" APP_VERSION << std::endl;

	VersionTest::Result info = VersionTest::info();
	for (VersionTest::Result::const_iterator it = info.begin(); it != info.end(); it++)
	{
		std::cout << it->c_str() << std::endl;
	}

	std::cin.get();
}
