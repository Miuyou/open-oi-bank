#include <bits/stdc++.h>
using namespace std;
int g[4010], vis[4010], cnt[4010];
int main()
{
    int n, h = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        h = max(h, x);
        ++cnt[x];
    }
    int s = 0;
    for (int i = 1; i <= h; ++i)
    {
        for (int j = 1; j < i - j; ++j)
        {
            int x = g[j] ^ g[i - j];
            if (x <= h)
                vis[x] = i;
        }
        while (vis[g[i]] == i)
            ++g[i];
        if (cnt[i] & 1)
            s ^= g[i];
    }
    long long ans = 0;
    for (int i = 1; i <= h; ++i)
        if (cnt[i])
            for (int j = 1; j < i - j; ++j)
                if ((g[i] ^ g[j] ^ g[i - j]) == s)
                    ans += cnt[i];
    cout << ans;
}
