#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
int n, q, a[N], t[N], pos[N], y[N], h[N];
vector<int> v[N];
vector<long long> s[N];
void init(int x, int c)
{
    for (; x <= n; x += x & -x)
        v[x].push_back(c);
}
void add(int x, int c, int d)
{
    for (; x <= n; x += x & -x)
    {
        int j = lower_bound(v[x].begin(), v[x].end(), c) - v[x].begin() + 1;
        for (; j < (int)s[x].size(); j += j & -j)
            s[x][j] += d;
    }
}
long long query(int x, int c)
{
    long long z = 0;
    for (; x; x -= x & -x)
    {
        int j = upper_bound(v[x].begin(), v[x].end(), c) - v[x].begin();
        for (; j; j -= j & -j)
            z += s[x][j];
    }
    return z;
}
int main()
{
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        init(i, a[i]);
    }
    for (int i = 1; i <= q; ++i)
    {
        cin >> t[i] >> pos[i] >> y[i];
        if (t[i] == 1)
            init(pos[i], y[i]);
        else
            cin >> h[i];
    }
    for (int i = 1; i <= n; ++i)
    {
        sort(v[i].begin(), v[i].end());
        v[i].erase(unique(v[i].begin(), v[i].end()), v[i].end());
        s[i].resize(v[i].size() + 1);
    }
    for (int i = 1; i <= n; ++i)
        add(i, a[i], a[i]);
    for (int i = 1; i <= q; ++i)
    {
        int p = pos[i];
        if (t[i] == 1)
        {
            add(p, a[p], -a[p]);
            a[p] = y[i];
            add(p, a[p], a[p]);
        }
        else
            cout << query(y[i], h[i]) - query(p - 1, h[i]) << '\n';
    }
}
