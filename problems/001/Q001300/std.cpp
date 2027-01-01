#include <bits/stdc++.h>
using namespace std;
string part(const string &s, size_t &p)
{
    if (p == s.size())
        return "0";
    size_t r = s.find('.', p);
    if (r == string::npos)
        r = s.size();
    while (p + 1 < r && s[p] == '0')
        ++p;
    string t = s.substr(p, r - p);
    p = r + (r < s.size());
    return t;
}
int main()
{
    string a, b;
    cin >> a >> b;
    size_t i = 0, j = 0;
    for (int k = 1; i < a.size() || j < b.size(); ++k)
    {
        string x = part(a, i), y = part(b, j);
        if (x == y)
            continue;
        bool lessx = x.size() != y.size() ? x.size() < y.size() : x < y;
        cout << (lessx ? -1 : 1) << " " << k;
        return 0;
    }
    cout << "0 0";
}
