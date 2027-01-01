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
    string a;
    int b;
    cin >> a >> b;
    bool neg = a[0] == '-';
    auto [q, r] = divide(a.substr(neg), b);
    if (neg && r)
    {
        q = add(q, "1");
        r = b - r;
    }
    if (neg && q != "0")
        cout << "-";
    cout << q << " " << r;
}
