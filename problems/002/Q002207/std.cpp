#include <bits/stdc++.h>
using namespace std;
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
string x, ans, best;
void check(const string &y)
{
    if (x == y)
        return;
    string d = smaller(x, y) ? sub(y, x) : sub(x, y);
    if (ans.empty() || smaller(d, best) || (d == best && smaller(y, ans)))
    {
        ans = y;
        best = d;
    }
}
void mirror(string s, int n)
{
    if ((int)s.size() != (n + 1) / 2 || (n > 1 && s[0] == '0'))
        return;
    for (int i = n / 2 - 1; i >= 0; --i)
        s += s[i];
    check(s);
}
int main()
{
    cin >> x;
    int n = x.size();
    string a = x.substr(0, (n + 1) / 2);
    mirror(a, n);
    mirror(add(a, "1"), n);
    if (a != "0")
        mirror(sub(a, "1"), n);
    check(n == 1 ? "0" : string(n - 1, '9'));
    check("1" + string(n - 1, '0') + "1");
    cout << ans;
}
