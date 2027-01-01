#include <bits/stdc++.h>
using namespace std;
map<string, string> src;
int main()
{
    int n;
    cin >> n;
    string s;
    getline(cin, s);
    while (n--)
    {
        getline(cin, s);
        istringstream in(s);
        string op, f, t = "a.out", flag;
        in >> op;
        if (op == "g++")
        {
            in >> f;
            if (in >> flag)
                in >> t;
            src[t] = f;
        }
        else
        {
            t = op.substr(2);
            if (src.count(t))
                cout << src[t] << '\n';
            else
                cout << "NONE\n";
        }
    }
}
