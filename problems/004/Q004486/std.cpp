#include <bits/stdc++.h>
using namespace std;
const int N = 2010;
struct Two
{
    int x, y;
    void add(int t)
    {
        if (t < x)
            y = x, x = t;
        else if (t < y)
            y = t;
    }
    void take(Two t)
    {
        add(t.x);
        add(t.y);
    }
} a[N], b[N];
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    Two l = {k + 1, k + 1}, r = {m - k + 1, m - k + 1};
    for (int i = 1; i <= n; ++i)
    {
        string s;
        cin >> s;
        a[i] = l;
        b[i] = r;
        for (int j = 0; j < m; ++j)
            if (s[j] == '#')
            {
                if (j < k)
                    a[i].add(k - j);
                else
                    b[i].add(j - k + 1);
            }
    }
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        Two x = l, y = r;
        for (int j = i; j <= n; ++j)
        {
            x.take(a[j]);
            y.take(b[j]);
            ans += 1LL * (x.y - x.x) * (y.x - 1) + 1LL * (x.x - 1) * (y.y - y.x);
        }
    }
    cout << ans;
}
