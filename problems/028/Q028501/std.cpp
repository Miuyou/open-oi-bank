#include <bits/stdc++.h>
using namespace std;
const int N = 1200 + 10;
const long long inf = 1LL << 60;
int n, d, k, id[N], pre[N];
bool pick[N], direct[2][N], vis[N];
long long a[2][N], c[N], w[2][N], mask[2][N];
pair<long long, int> dis[N];

void clearbg(int t, int m)
{
    long long b[60] = {};
    for (int i = 1; i <= m; ++i)
    {
        long long x;
        cin >> x;
        for (int j = d - 1; j >= 0; --j)
            if (x >> j & 1)
            {
                if (!b[j])
                {
                    b[j] = x;
                    break;
                }
                x ^= b[j];
            }
    }
    for (int i = 1; i <= n; ++i)
        for (int j = d - 1; j >= 0; --j)
            if (a[t][i] >> j & 1)
                a[t][i] ^= b[j];
}

long long build(int t)
{
    long long b[60] = {}, use[60] = {};
    for (int i = 1; i <= n; ++i)
        if (pick[i])
        {
            long long x = a[t][i], s = 1LL << id[i];
            for (int j = d - 1; j >= 0; --j)
                if (x >> j & 1)
                {
                    if (!b[j])
                    {
                        b[j] = x;
                        use[j] = s;
                        break;
                    }
                    x ^= b[j];
                    s ^= use[j];
                }
        }
    long long low = inf;
    for (int i = 1; i <= n; ++i)
        if (!pick[i])
        {
            long long x = a[t][i], s = 0;
            for (int j = d - 1; j >= 0; --j)
                if (x >> j & 1)
                {
                    if (!b[j])
                        break;
                    x ^= b[j];
                    s ^= use[j];
                }
            direct[t][i] = x != 0;
            mask[t][i] = x ? (1LL << k) - 1 : s;
            if (x)
                low = min(low, w[t][i]);
        }
    return low;
}

void relax(int x, int y, long long len)
{
    auto z = make_pair(dis[x].first + len, dis[x].second + 1);
    if (z < dis[y])
    {
        dis[y] = z;
        pre[y] = x;
    }
}

bool extend()
{
    k = 0;
    for (int i = 1; i <= n; ++i)
        if (pick[i])
            id[i] = k++;
    if (k == d)
        return false;
    long long A = build(0), B = build(1);
    if (A == inf || B == inf)
        return false;
    int t = n + 1;
    dis[0] = {0, 0};
    for (int i = 1; i <= t; ++i)
    {
        vis[i] = false;
        dis[i] = {inf, 0};
        if (i <= n && !pick[i] && direct[0][i])
            relax(0, i, w[0][i] - A);
    }
    while (true)
    {
        int x = 0;
        for (int i = 1; i <= t; ++i)
            if (!vis[i] && (!x || dis[i] < dis[x]))
                x = i;
        if (dis[x].first == inf)
            return false;
        if (x == t)
            break;
        vis[x] = true;
        if (pick[x])
        {
            for (int y = 1; y <= n; ++y)
                if (!pick[y] && (mask[0][y] >> id[x] & 1))
                    relax(x, y, w[0][y] - w[0][x]);
        }
        else
        {
            for (int y = 1; y <= n; ++y)
                if (pick[y] && (mask[1][x] >> id[y] & 1))
                    relax(x, y, w[1][x] - w[1][y]);
            if (direct[1][x])
                relax(x, t, w[1][x] - B);
        }
    }
    // 终点出队后，其余未确定的距离统一截到终点距离。
    for (int i = 1; i <= n; ++i)
    {
        long long delta = min(dis[i].first, dis[t].first);
        w[0][i] -= delta;
        w[1][i] += delta;
    }
    for (int i = pre[t]; i; i = pre[i])
        pick[i] = !pick[i];
    return true;
}

int main()
{
    int p, q;
    cin >> n >> d >> p >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[0][i] >> a[1][i] >> c[i];
        w[0][i] = c[i];
    }
    clearbg(0, p);
    clearbg(1, q);
    cout << 0;
    while (extend())
    {
        long long sum = 0;
        for (int i = 1; i <= n; ++i)
            if (pick[i])
                sum += c[i];
        cout << " " << sum;
    }
    cout << "\n";
}
