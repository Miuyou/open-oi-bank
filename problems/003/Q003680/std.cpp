#include <bits/stdc++.h>
using namespace std;
const int N = 810;
const int M = 2500;
int l[N], r[N], a[N], b[N], m, k, tot;
int x[M], y[M];
long long w[M], d[N];
vector<int> pos;
void add(int u, int v, long long z)
{
    x[++tot] = u;
    y[tot] = v;
    w[tot] = z;
}
bool check(int p)
{
    tot = 0;
    fill(d, d + k, 0);
    for (int i = 1; i < k; ++i)
    {
        add(i - 1, i, 0);
        add(i, i - 1, -1LL * p * (pos[i] - pos[i - 1]));
    }
    for (int i = 1; i <= m; ++i)
    {
        add(l[i], r[i], a[i]);
        add(r[i], l[i], -b[i]);
    }
    for (int i = 1; i <= k; ++i)
    {
        bool ok = true;
        for (int j = 1; j <= tot; ++j)
        {
            if (d[y[j]] >= d[x[j]] + w[j])
                continue;
            d[y[j]] = d[x[j]] + w[j];
            ok = false;
        }
        if (ok)
            return true;
    }
    return false;
}
int main()
{
    int n;
    cin >> n >> m;
    pos.push_back(0);
    pos.push_back(n);
    int L = 0, R = 0;
    for (int i = 1; i <= m; ++i)
    {
        cin >> l[i] >> r[i] >> a[i] >> b[i];
        pos.push_back(--l[i]);
        pos.push_back(r[i]);
        R = max(R, a[i]);
    }
    sort(pos.begin(), pos.end());
    pos.erase(unique(pos.begin(), pos.end()), pos.end());
    k = (int)pos.size();
    for (int i = 1; i <= m; ++i)
    {
        l[i] = lower_bound(pos.begin(), pos.end(), l[i]) - pos.begin();
        r[i] = lower_bound(pos.begin(), pos.end(), r[i]) - pos.begin();
    }
    if (!check(R))
    {
        cout << -1;
        return 0;
    }
    while (L < R)
    {
        int mid = (L + R) / 2;
        if (check(mid))
            R = mid;
        else
            L = mid + 1;
    }
    cout << L;
}
