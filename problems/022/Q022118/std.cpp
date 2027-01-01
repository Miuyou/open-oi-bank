#include <bits/stdc++.h>
using namespace std;
const int N = 1010, M = 2010;
const long long inf = 1LL << 60;
int n, c, m, v[N], p[N], h[N];
long long b, l[M][N], r[M][N];
void add(long long f[], int x, long long t)
{
    for (; x <= m; x += x & -x)
        f[x] = min(f[x], t);
}
long long ask(long long f[], int x)
{
    long long t = inf;
    for (; x; x -= x & -x)
        t = min(t, f[x]);
    return t;
}
int main()
{
    cin >> n >> b >> c;
    int sum = 0;
    vector<int> a = {0};
    for (int i = 1; i <= n; ++i)
    {
        cin >> v[i] >> p[i] >> h[i];
        a.push_back(h[i]);
        sum += v[i];
    }
    sort(a.begin(), a.end());
    a.erase(unique(a.begin(), a.end()), a.end());
    m = a.size();
    for (int s = 0; s <= sum; ++s)
    {
        fill(l[s] + 1, l[s] + m + 1, inf);
        fill(r[s] + 1, r[s] + m + 1, inf);
    }
    add(l[0], 1, 0);
    add(r[0], m, 0);
    int ans = 0, now = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x = lower_bound(a.begin(), a.end(), h[i]) - a.begin() + 1;
        int y = m - x + 1;
        long long d = 1LL * c * h[i];
        for (int s = now; s >= 0; --s)
        {
            long long t = min(ask(l[s], x) + d, ask(r[s], y) - d) + p[i];
            if (t > b)
                continue;
            int j = s + v[i];
            add(l[j], x, t - d);
            add(r[j], y, t + d);
            ans = max(ans, j);
        }
        now += v[i];
    }
    cout << ans;
}
