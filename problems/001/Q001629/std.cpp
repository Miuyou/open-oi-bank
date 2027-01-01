#include <bits/stdc++.h>
using namespace std;
bool smaller(const string &a, const string &b)
{
    if (a.size() != b.size())
        return a.size() < b.size();
    return a < b;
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
string ceildiv(const string &s, int b)
{
    auto [q, r] = divide(s, b);
    if (r)
        q = add(q, "1");
    return q;
}
struct job
{
    int a, b;
} p[1810];
bool cmp(job x, job y)
{
    return 1LL * x.a * x.b < 1LL * y.a * y.b;
}
string cost[1810], suf[1810];
int main()
{
    int n;
    string x;
    cin >> n >> x;
    for (int i = 1; i <= n; ++i)
        cin >> p[i].a >> p[i].b;
    sort(p + 1, p + n + 1, cmp);
    for (int i = 1; i <= n; ++i)
    {
        cost[i] = ceildiv(x, p[i].b);
        x = mul(x, p[i].a);
    }
    suf[n + 1] = "0";
    for (int i = n; i >= 1; --i)
        suf[i] = max(suf[i + 1], cost[i], smaller);
    string pre = "0", ans = suf[1];
    for (int i = 1; i <= n; ++i)
    {
        string v = ceildiv(suf[i + 1], p[i].a);
        ans = min(ans, max(pre, v, smaller), smaller);
        pre = max(pre, cost[i], smaller);
    }
    cout << ans;
}
