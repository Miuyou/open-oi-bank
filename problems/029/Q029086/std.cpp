#include <iostream>
#include <string>

int main()
{
    std::string a, b;
    std::cin >> a >> b;
    std::string go = a + "-" + b;
    std::cout << go << '\n'
              << b << '-' << a << '\n';
    return 0;
}
