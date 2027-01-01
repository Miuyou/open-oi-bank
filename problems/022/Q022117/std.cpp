#include <bits/stdc++.h>
using namespace std;
const int N = 1010, M = 2010;
const long long inf = 1LL << 60;
int n, c, v[N], p[N], h[N];
long long b, f[M][N], g[M];
int main()
{
    cin >> n >> b >> c;
    vector<int> a = {0};
    int sum = 0;
    for (int i = 1; i <= n; ++i)
    {
        cin >> v[i] >> p[i] >> h[i];
        a.push_back(h[i]);
        sum += v[i];
    }
    sort(a.begin(), a.end());
    a.erase(unique(a.begin(), a.end()), a.end());
    for (int j = 0; j <= sum; ++j)
    {
        fill(f[j], f[j] + a.size(), inf);
        g[j] = inf;
    }
    f[0][0] = g[0] = 0;
    int now = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x = lower_bound(a.begin(), a.end(), h[i]) - a.begin();
        for (int j = now; j >= 0; --j)
        {
            long long t = min(f[j][x], g[j] + c) + p[i];
            if (t > b)
                continue;
            int y = j + v[i];
            f[y][x] = min(f[y][x], t);
            g[y] = min(g[y], t);
        }
        now += v[i];
    }
    for (int j = sum; j >= 0; --j)
    {
        if (g[j] <= b)
        {
            cout << j;
            break;
        }
    }
}
