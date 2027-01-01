#include <bits/stdc++.h>
using namespace std;
vector<int> border(const string &s)
{
    int n = s.size();
    vector<int> f(n + 1);
    for (int i = 1, j = 0; i < n; ++i)
    {
        while (j && s[i] != s[j])
            j = f[j];
        if (s[i] == s[j])
            ++j;
        f[i + 1] = j;
    }
    return f;
}
int main()
{
    int k;
    string s;
    cin >> k >> s;
    int n = s.size(), g = gcd(n, k), m = n / g;
    int i = 0, j = 1, t = 0;
    while (i < m && j < m && t < m)
    {
        int d = s.compare((i + t) % m * g, g, s, (j + t) % m * g, g);
        if (!d)
        {
            ++t;
            continue;
        }
        if (d > 0)
        {
            i += t + 1;
            if (i == j)
                ++i;
        }
        else
        {
            j += t + 1;
            if (i == j)
                ++j;
        }
        t = 0;
    }
    int x = min(i, j) * g;
    string a = s.substr(x) + s.substr(0, x);
    vector<int> f = border(a);
    vector<bool> ok(n);
    for (int p = 0, u = 0; p < 2 * n - 1; ++p)
    {
        while (u && s[p % n] != a[u])
            u = f[u];
        if (s[p % n] == a[u])
            ++u;
        if (u == n)
        {
            ok[p - n + 1] = true;
            u = f[u];
        }
    }
    int p = 0;
    for (int z = 0; z < m; ++z)
    {
        if (ok[p])
        {
            cout << z << "\n"
                 << a;
            break;
        }
        p = (p + k) % n;
    }
}
