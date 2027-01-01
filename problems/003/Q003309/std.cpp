#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
const int mod = 1000000007;
vector<int> v[N];
int a[N], d[N], que[N], f[N][2];
int main()
{
    int n, m, l = 0, r = 0, ans = 0;
    cin >> n >> m;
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
    {
        if (d[i])
            continue;
        f[i][a[i]] = 1;
        que[r++] = i;
    }
    while (l < r)
    {
        int x = que[l++];
        if (v[x].empty())
            ans = (ans + f[x][1]) % mod;
        for (auto y : v[x])
        {
            for (int k = 0; k < 2; ++k)
            {
                int t = k | a[y];
                f[y][t] = (f[y][t] + f[x][k]) % mod;
            }
            if (!--d[y])
                que[r++] = y;
        }
    }
    cout << ans;
}
