#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int p[N], cnt[N], sz[N], que[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 2; i <= n; ++i)
    {
        scanf("%d", &p[i]);
        ++cnt[p[i]];
    }
    int l = 0, r = 0;
    for (int i = 1; i <= n; ++i)
    {
        sz[i] = 1;
        if (!cnt[i])
            que[r++] = i;
    }
    while (l < r)
    {
        int x = que[l++], y = p[x];
        if (y)
        {
            sz[y] += sz[x];
            if (!--cnt[y])
                que[r++] = y;
        }
    }
    if (r == n)
    {
        long long ans = 0;
        for (int i = 2; i <= n; ++i)
            ans += n - sz[i] - 1;
        cout << ans;
        return 0;
    }
    int s = 1;
    while (!cnt[s])
        ++s;
    int len = 1;
    for (int x = p[s]; x != s; x = p[x])
        ++len;
    if (len == n - r)
        cout << 1LL * len * sz[1];
    else
        cout << 0;
}
