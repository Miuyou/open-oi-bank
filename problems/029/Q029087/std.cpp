#include <iostream>

bool firstPair(char c)
{
    return c == 'a' || c == 'b';
}

int main()
{
    int x, m, pos[6];
    char name[6];
    std::cin >> x;
    for (int i = 1; i <= 5; ++i)
        std::cin >> name[i];
    std::cin >> m;
    for (int i = 1; i <= m; ++i)
        std::cin >> pos[i];

    bool moveFirst = firstPair(name[pos[1]]);
    if (moveFirst)
        std::cout << "int a = x - 1, b = x + 1;\n";
    else
        std::cout << "int c = 2 * x, d = 3 * x;\n";

    int cnt = 0, left[6];
    for (int i = 1; i <= m; ++i)
        if (firstPair(name[pos[i]]) != moveFirst)
            left[++cnt] = pos[i];
    std::cout << cnt;
    for (int i = 1; i <= cnt; ++i)
        std::cout << ' ' << left[i];
    std::cout << '\n';
    if (cnt > 0)
        return 0;

    for (int i = 1; i <= 5; ++i)
    {
        if (name[i] == 'a')
            std::cout << x - 1;
        else if (name[i] == 'b')
            std::cout << x + 1;
        else if (name[i] == 'c')
            std::cout << 2 * x;
        else if (name[i] == 'd')
            std::cout << 3 * x;
        else
            std::cout << x;
        std::cout << '\n';
    }
    return 0;
}
