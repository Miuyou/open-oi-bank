#include <bits/stdc++.h>
using namespace std;
int a[190], b[370], m, u;
set<int> ban, d;
bool valid(int x)
{
    return 1 <= x && x <= u && !ban.count(x);
}
bool show(int x, int t)
{
    return binary_search(a + 1, a + m + 1, t - x);
}
int main()
{
    int n, p, q;
    cin >> n >> m >> p >> q;
    for (int i = 1; i <= m; ++i)
        cin >> a[i];
    for (int i = 1; i <= p; ++i)
        cin >> b[i];
    u = n - a[m];
    for (int i = 1; i <= q; ++i)
    {
        int c;
        cin >> c;
        for (int j = 1; j <= m; ++j)
        {
            int x = c - a[j];
            if (1 <= x && x <= u)
                ban.insert(x);
        }
    }
    for (int i = 1; i <= m; ++i)
        for (int j = 1; j <= m; ++j)
            d.insert(a[i] - a[j]);
    long long ans = 0;
    for (int i = 1; i <= m; ++i)
    {
        int x = b[1] - a[i];
        if (!valid(x))
            continue;
        vector<int> v;
        for (int j = 1; j <= p; ++j)
            if (!show(x, b[j]))
                v.push_back(b[j]);
        if (v.empty())
        {
            ans += u - (int)ban.size();
            for (int t : d)
                if (valid(x + t))
                    --ans;
            continue;
        }
        for (int j = 1; j <= m; ++j)
        {
            int y = v[0] - a[j];
            if (!valid(y) || d.count(y - x))
                continue;
            bool ok = true;
            for (int t : v)
            {
                if (!show(y, t))
                {
                    ok = false;
                    break;
                }
            }
            if (ok)
                ++ans;
        }
    }
    cout << ans;
}
