#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, k, a[N], b[N];
bool check(int t)
{
    int x = 0, y = 0, z = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (a[i] <= t)
            ++x;
        if (b[i] <= t)
            ++y;
        if (a[i] <= t || b[i] <= t)
            ++z;
    }
    return x >= k && y >= k && z >= 2 * k;
}
int limit()
{
    int l = 1, r = 1000000000;
    while (l < r)
    {
        int mid = (l + r) / 2;
        if (check(mid))
            r = mid;
        else
            l = mid + 1;
    }
    return l;
}
const long long inf = 1LL << 60;
int c[N], d[N], w[N], p[N];
long long f[N];
bool cmp(int i, int j)
{
    return w[i] < w[j];
}
int main()
{
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> a[i] >> b[i] >> c[i] >> d[i];
    int t = limit(), m = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (a[i] > t && b[i] > t)
            continue;
        p[++m] = i;
        if (b[i] > t)
            w[i] = -1000000001;
        else if (a[i] > t)
            w[i] = 1000000001;
        else
            w[i] = c[i] - d[i];
    }
    sort(p + 1, p + m + 1, cmp);
    priority_queue<int> x, y;
    long long s = 0, ans = inf;
    f[0] = inf;
    for (int i = 1; i <= m; ++i)
    {
        int j = p[i];
        if (a[j] <= t)
        {
            x.push(c[j]);
            s += c[j];
            if ((int)x.size() > k)
            {
                s -= x.top();
                x.pop();
            }
        }
        f[i] = (int)x.size() == k ? s : inf;
    }
    s = 0;
    for (int i = m; i >= 1; --i)
    {
        int j = p[i];
        if (b[j] <= t)
        {
            y.push(d[j]);
            s += d[j];
            if ((int)y.size() > k)
            {
                s -= y.top();
                y.pop();
            }
        }
        if ((int)y.size() == k)
            ans = min(ans, f[i - 1] + s);
    }
    cout << t << " " << ans;
}
