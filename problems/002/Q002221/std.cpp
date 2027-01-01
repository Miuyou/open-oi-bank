#include <bits/stdc++.h>
using namespace std;
pair<string, int> divide(const string &a, int b)
{
    long long r = 0;
    string s;
    for (char c : a)
    {
        r = r * 10 + c - '0';
        int x = r / b;
        if (x || !s.empty())
            s += '0' + x;
        r %= b;
    }
    if (s.empty())
        s = "0";
    return {s, r};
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
int main()
{
    string l, r;
    int b;
    cin >> l >> r >> b;
    auto x = divide(l, b), y = divide(r, b);
    string ans = sub(y.first, x.first);
    if (!x.second)
        ans = add(ans, "1");
    cout << ans;
}
