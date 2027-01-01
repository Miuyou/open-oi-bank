#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N];
bool key[N], vis[N];
int que[N];
long long pairs(int x)
{
    return 1LL * x * (x - 1) / 2;
}
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    for (int i = 1; i <= k; ++i)
    {
        int x;
        cin >> x;
        key[x] = true;
    }
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        v[y].push_back(x);
    }
    int other = 0, mx = 0, ways = 0;
    long long ans = -m;
    for (int i = 1; i <= n; ++i)
    {
        if (vis[i])
            continue;
        int l = 0, r = 1, cnt = 0;
        que[0] = i;
        vis[i] = true;
        while (l < r)
        {
            int x = que[l++];
            cnt += key[x];
            for (int y : v[x])
            {
                if (vis[y])
                    continue;
                vis[y] = true;
                que[r++] = y;
            }
        }
        if (cnt > 1)
        {
            cout << "NO";
            return 0;
        }
        if (!cnt)
        {
            other += r;
            continue;
        }
        ans += pairs(r);
        if (r > mx)
        {
            mx = r;
            ways = 0;
        }
        if (r == mx)
            ++ways;
    }
    ans += pairs(mx + other) - pairs(mx);
    cout << ans << " " << (other ? ways : 1);
}
