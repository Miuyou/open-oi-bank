#include <bits/stdc++.h>
using namespace std;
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
string mul(const string &a, int k)
{
    if (!k)
        return "0";
    string c;
    long long t = 0;
    for (int i = (int)a.size() - 1; i >= 0; --i)
    {
        t += 1LL * (a[i] - '0') * k;
        c += '0' + t % 10;
        t /= 10;
    }
    while (t)
    {
        c += '0' + t % 10;
        t /= 10;
    }
    reverse(c.begin(), c.end());
    return c;
}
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
string calc(int m)
{
    string s = "1";
    for (int i = 1; i <= m; ++i)
    {
        s = mul(s, 4 * i - 2);
        s = divide(s, i + 1).first;
    }
    return s;
}
int main()
{
    int n, k;
    cin >> n >> k;
    cout << mul(calc(k - 2), calc(n - k - 1));
}
