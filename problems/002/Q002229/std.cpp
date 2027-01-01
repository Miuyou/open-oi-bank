#include <bits/stdc++.h>
using namespace std;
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
int main()
{
    int n, k;
    cin >> n >> k;
    k = min(k, n - k);
    string a = "1";
    for (int i = 1; i <= k; ++i)
    {
        a = mul(a, n - i + 1);
        a = divide(a, i).first;
    }
    cout << a;
}
