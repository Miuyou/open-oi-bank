#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, q;
    string exe;
    cin >> n >> q >> exe;
    map<pair<string, string>, int> files;
    for (int i = 1; i <= n; ++i)
    {
        string dir, name;
        int count;
        cin >> dir >> name >> count;
        files[{dir, name}] = count;
    }
    while (q--)
    {
        string dir, name;
        cin >> dir >> name;
        if (name[0] == '/')
        {
            int j = name.find('/', 1);
            dir = name.substr(1, j - 1);
            name = name.substr(j + 1);
        }
        auto it = files.find({dir, name});
        if (it == files.end())
            cout << "MISSING\n";
        else
            cout << it->second << '\n';
    }
}
