#include <bits/stdc++.h>
using namespace std;
string norm(const string &s)
{
    int n = s.size(), i = 0;
    while (i + 1 < n && s[i] == '0')
        i++;
    return s.substr(i);
}
int split(string &a)
{
    auto p = a.find('.');
    if (p == string::npos)
        return 0;
    a.erase(p, 1);
    return a.size() - p;
}
bool smaller(const string &a, const string &b)
{
    if (a.size() != b.size())
        return a.size() < b.size();
    return a < b;
}
string sub(const string &a, const string &b)
{
    string c;
    int j = (int)b.size() - 1, t = 0;
    for (int i = (int)a.size() - 1; i >= 0; --i)
    {
        int x = a[i] - '0' - t;
        if (j >= 0)
            x -= b[j--] - '0';
        t = x < 0;
        if (t)
            x += 10;
        c += '0' + x;
    }
    while (c.size() > 1 && c.back() == '0')
        c.pop_back();
    reverse(c.begin(), c.end());
    return c;
}
int main()
{
    string s[3];
    int k[3], d = 0;
    for (int i = 0; i < 3; ++i)
    {
        cin >> s[i];
        k[i] = split(s[i]);
        d = max(d, k[i]);
    }
    for (int i = 0; i < 3; ++i)
        s[i] = norm(s[i] + string(d - k[i], '0'));
    if (smaller(s[0], s[1]))
        swap(s[0], s[1]);
    string x = sub(s[0], s[1]);
    if (!smaller(s[2], x))
    {
        cout << 0;
        return 0;
    }
    x = sub(x, s[2]);
    if (d)
    {
        if ((int)x.size() <= d)
            x = string(d + 1 - x.size(), '0') + x;
        x.insert(x.size() - d, ".");
        while (x.back() == '0')
            x.pop_back();
        if (x.back() == '.')
            x.pop_back();
    }
    cout << x;
}
