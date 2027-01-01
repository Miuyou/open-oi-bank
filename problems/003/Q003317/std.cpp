#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
const long long inf = 1LL << 60;
vector<int> v[N];
int d[N], que[N];
long long p[N];
pair<long long, int> f[N];
int main()
{
    int n, m, l = 0, r = 0;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        cin >> p[i];
        f[i] = {inf, 0};
    }
    while (m--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        d[y]++;
    }
    for (int i = 1; i <= n; ++i)
        if (!d[i])
            que[r++] = i;
    long long ans = -inf;
    pair<int, int> pos;
    while (l < r)
    {
        int x = que[l++];
        if (f[x].first != inf)
        {
            long long w = p[x] - f[x].first;
            pair<int, int> cur = {f[x].second, x};
            if (w > ans || (w == ans && cur < pos))
            {
                ans = w;
                pos = cur;
            }
        }
        auto best = min(f[x], make_pair(p[x], x));
        for (int y : v[x])
        {
            f[y] = min(f[y], best);
            if (!--d[y])
                que[r++] = y;
        }
    }
    if (ans == -inf)
        cout << "NONE";
    else
        cout << ans << " " << pos.first << " " << pos.second;
}
