#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
int n, q, a[N], pos[N], y[N];
vector<int> v[N];
vector<int> s[N];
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
int query(int x, int c)
{
    int z = 0;
    for (; x; x -= x & -x)
    {
        int j = upper_bound(v[x].begin(), v[x].end(), c) - v[x].begin();
        for (; j; j -= j & -j)
            z += s[x][j];
    }
    return z;
}

int calc(int p, int x)
{
    return p - 1 - query(p - 1, x) + query(n, x - 1) - query(p, x - 1);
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
        cin >> pos[i] >> y[i];
        init(pos[i], y[i]);
    }
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        sort(v[i].begin(), v[i].end());
        v[i].erase(unique(v[i].begin(), v[i].end()), v[i].end());
        s[i].resize(v[i].size() + 1);
    }
    for (int i = 1; i <= n; ++i)
    {
        ans += i - 1 - query(i - 1, a[i]);
        add(i, a[i], 1);
    }
    for (int i = 1; i <= q; ++i)
    {
        int p = pos[i];
        ans -= calc(p, a[p]);
        add(p, a[p], -1);
        a[p] = y[i];
        add(p, a[p], 1);
        ans += calc(p, a[p]);
        cout << ans << '\n';
    }
}
