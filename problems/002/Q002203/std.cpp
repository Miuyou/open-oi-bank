#include <bits/stdc++.h>
using namespace std;
string norm(const string &s)
{
    int n = s.size(), i = 0;
    while (i + 1 < n && s[i] == '0')
        i++;
    return s.substr(i);
}
bool smaller(const string &a, const string &b)
{
    if (a.size() != b.size())
        return a.size() < b.size();
    return a < b;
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
    string a, b, s;
    cin >> a >> b;
    bool x = a[0] != '-', y = b[0] == '-';
    a = norm(a.substr(a[0] == '-'));
    b = norm(b.substr(b[0] == '-'));
    if (x == y)
        s = add(a, b);
    else
    {
        if (smaller(a, b))
        {
            swap(a, b);
            swap(x, y);
        }
        s = sub(a, b);
    }
    if (x && s != "0")
        cout << "-";
    cout << s;
}
