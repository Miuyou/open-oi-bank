#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
const long long inf = 1LL << 60;
vector<int> v[N];
int d[N], que[N], a[N], nxt[N];
long long f[N];
int main()
{
    int n, m, s, t, l = 0, r = 0;
    cin >> n >> m >> s >> t;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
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
    while (l < r)
    {
        int x = que[l++];
        for (auto y : v[x])
            if (!--d[y])
                que[r++] = y;
    }
    fill(f + 1, f + n + 1, -inf);
    f[t] = a[t];
    for (int i = n - 1; i >= 0; --i)
    {
        int x = que[i];
        if (x == t)
            continue;
        for (auto y : v[x])
        {
            if (f[y] == -inf)
                continue;
            long long w = a[x] + f[y];
            if (w > f[x] || (w == f[x] && y < nxt[x]))
            {
                f[x] = w;
                nxt[x] = y;
            }
        }
    }
    if (f[s] == -inf)
    {
        cout << "Impossible";
        return 0;
    }
    cout << f[s] << "\n";
    for (int x = s; x; x = nxt[x])
        printf("%d%c", x, nxt[x] ? ' ' : '\n');
}
