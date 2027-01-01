#include <bits/stdc++.h>
using namespace std;
const int N = 2000 + 10;
vector<int> v[N];
int que[N], d[N], f[N];
int main()
{
    int n, m, l = 0, r = 0;
    cin >> n >> m;
    while (m--)
    {
        int x, y;
        cin >> x >> y;
        d[y]++;
        v[x].push_back(y);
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
    int ans = 0;
    for (int i = 0; i < n; ++i)
    {
        int s = que[i];
        fill(f + 1, f + n + 1, 0);
        f[s] = 1;
        for (int j = i; j < n; ++j)
        {
            int x = que[j];
            if (f[x])
                for (auto y : v[x])
                    f[y] = min(2, f[y] + f[x]);
        }
        for (auto y : v[s])
            if (f[y] == 1)
                ans++;
    }
    cout << ans;
}
