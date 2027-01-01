#include <bits/stdc++.h>
using namespace std;
string norm(const string &s)
{
    int n = s.size(), i = 0;
    while (i + 1 < n && s[i] == '0')
        i++;
    return s.substr(i);
}
string add(const string &a, const string &b)
{
    string c;
    int i = (int)a.size() - 1, j = (int)b.size() - 1, t = 0;
    while (i >= 0 || j >= 0 || t)
    {
        if (i >= 0)
            t += a[i--] - '0';
        if (j >= 0)
            t += b[j--] - '0';
        c += '0' + t % 10;
        t /= 10;
    }
    reverse(c.begin(), c.end());
    return c;
}
int split(string &a)
{
    auto p = a.find('.');
    if (p == string::npos)
        return 0;
    a.erase(p, 1);
    return a.size() - p;
}
int main()
{
    string a, b;
    cin >> a >> b;
    int x = split(a), y = split(b), d = max(x, y);
    a += string(d - x, '0');
    b += string(d - y, '0');
    string s = add(norm(a), norm(b));
    if (d)
    {
        if ((int)s.size() <= d)
            s = string(d + 1 - s.size(), '0') + s;
        s.insert(s.size() - d, ".");
        while (s.back() == '0')
            s.pop_back();
        if (s.back() == '.')
            s.pop_back();
    }
    cout << s;
}
