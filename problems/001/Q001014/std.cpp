#include <bits/stdc++.h>
using namespace std;
int main()
{
    string s, t;
    vector<string> a;
    cin >> s;
    s += '/';
    for (int i = 1; i < (int)s.size(); ++i)
    {
        if (s[i] != '/')
            t += s[i];
        else
        {
            if (t == "..")
            {
                if (!a.empty())
                    a.pop_back();
            }
            else if (t != "" && t != ".")
                a.push_back(t);
            t.clear();
        }
    }
    if (a.empty())
        cout << '/';
    for (int i = 0; i < (int)a.size(); ++i)
        cout << '/' << a[i];
}
