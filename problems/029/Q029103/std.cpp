#include <iostream>
#include <string>
using namespace std;

int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        int x;
        char type, u, v;
        string g;
        cin >> x >> type >> g >> u >> v;

        bool take = g == "true" || (g == "p" && x > 0);
        char name = take ? u : v;
        bool constant = g != "p" && (name == 'a' || name == 'd');
        if (type == 'E' && !constant)
        {
            cout << "INVALID\n";
            continue;
        }

        int z = 7;
        if (name == 'b')
            z = x;
        else if (name == 'd')
            z = -3;
        bool canWrite = type == 'I';
        bool canTag = !canWrite && constant;
        cout << z << ' ' << canWrite << ' ' << canTag << '\n';
    }
    return 0;
}
