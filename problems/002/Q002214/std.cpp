#include <bits/stdc++.h>
using namespace std;
bool smaller(const string &a, const string &b)
{
    if (a.size() != b.size())
        return a.size() < b.size();
    return a < b;
}
string mul(string a, string b)
{
    int n = a.size(), m = b.size();
    reverse(a.begin(), a.end());
    reverse(b.begin(), b.end());
    vector<int> c(n + m);
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j)
            c[i + j] += (a[i] - '0') * (b[j] - '0');
    for (int i = 0; i < n + m - 1; ++i)
    {
        c[i + 1] += c[i] / 10;
        c[i] %= 10;
    }
    while (c.size() > 1 && !c.back())
        c.pop_back();
    string s;
    for (int i = (int)c.size() - 1; i >= 0; --i)
        s += '0' + c[i];
    return s;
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
    string a, b, c, d;
    cin >> a >> b >> c >> d;
    string x = mul(b, c), y = mul(a, d);
    if (x == y)
        cout << "0 0";
    else if (smaller(x, y))
        cout << "1 " << sub(y, x);
    else
        cout << "2 " << sub(x, y);
}
