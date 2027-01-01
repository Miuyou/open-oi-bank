#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], b[N], c[N];
long long f[N], d[N], pre[N], suf[N];
vector<int> v[N];
bool cmp(int x, int y)
{
    if ((d[x] <= 0) != (d[y] <= 0))
        return d[x] <= 0;
    if (d[x] <= 0)
        return f[x] < f[y];
    return f[x] - d[x] > f[y] - d[y];
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int p;
        cin >> p;
        if (p)
            v[p].push_back(i);
    }
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
        cin >> b[i];
    for (int i = 1; i <= n; ++i)
        cin >> c[i];
    for (int x = n; x >= 1; --x)
    {
        sort(v[x].begin(), v[x].end(), cmp);
        int m = v[x].size();
        long long sum = 0;
        for (int i = 0; i < m; ++i)
        {
            int y = v[x][i];
            suf[i] = sum + f[y];
            pre[i + 1] = max(pre[i], suf[i]);
            sum += d[y];
        }
        for (int i = m - 2; i >= 0; --i)
            suf[i] = max(suf[i], suf[i + 1]);
        d[x] = sum + a[x] - b[x];
        f[x] = m ? 1LL << 60 : a[x];
        for (int i = 0; i < m; ++i)
        {
            int y = v[x][i];
            long long t = max(pre[i], sum + a[x]);
            if (i + 1 < m)
                t = max(t, suf[i + 1] - d[y]);
            t = max(t, sum - d[y] + max({0LL, f[y] - c[x], d[y]}));
            f[x] = min(f[x], t);
        }
    }
    cout << f[1];
}
