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
    int n, k;
    cin >> n >> k;
    string a = to_string(k), b = "0";
    for (int i = 2; i <= n; ++i)
    {
        string c = add(mul(a, k - 1), mul(b, k - 2));
        a = b;
        b = c;
    }
    cout << b;
}
