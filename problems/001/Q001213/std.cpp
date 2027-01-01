#include <bits/stdc++.h>
using namespace std;
struct Info
{
    char type;
    bool defined;
};
map<pair<int, string>, Info> table;

int main()
{
    int n, bad = 0, dup = 0;
    cin >> n;
    while (n--)
    {
        char op, t;
        int id;
        string arg;
        cin >> op >> id >> arg >> t;
        Info &a = table[{id, arg}];
        if (a.type && a.type != t)
        {
            ++bad;
            continue;
        }
        if (op == 'F' && a.defined)
        {
            ++dup;
            continue;
        }
        a.type = t;
        if (op == 'F')
            a.defined = true;
    }
    cout << bad << ' ' << dup;
}
