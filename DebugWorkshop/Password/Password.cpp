#include <iostream>

struct Password
{
	char value[16];
	bool incorrect;
	Password() : value(""), incorrect(true)
	{
	}
};

//this behavior happens due to buffer overflow
//becuse we dont leave space for null terminator ('\0')
//the program reads extra bytes in memory until it finds '\0'
//wich results in undefined behavior (printing Congratulations msg even with wrong password)

int main()
{
	std::cout << "Enter your password to continue:" << std::endl;
	//enter any pussword with 16 characters to see Congratulations msg
	Password pwd;
	std::cin >> pwd.value;

	if (!strcmp(pwd.value, "********"))
		pwd.incorrect = false;

	if(!pwd.incorrect)
		std::cout << "Congratulations\n";

	return 0;
}
