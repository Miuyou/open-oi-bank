#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 5;
char t[2 * N];
int d[2 * N], cnt[N];
int main()
{
    string s;
    long long k;
    cin >> s >> k;
    int n = int(s.size());
    t[0] = '#';
    for (int i = 1; i <= n; ++i)
    {
        t[2 * i - 1] = s[i - 1];
        t[2 * i] = '#';
    }
    int l = 0, r = 0;
    for (int i = 1; i < 2 * n; ++i)
    {
        if (i < r)
            d[i] = min(d[l + r - i], r - i);
        while (i - d[i] > 0 && i + d[i] < 2 * n &&
               t[i - d[i] - 1] == t[i + d[i] + 1])
            ++d[i];
        if (i + d[i] > r)
        {
            l = i - d[i];
            r = i + d[i];
        }
        if (d[i] > 0)
            ++cnt[d[i]];
    }
    int limit = 0;
    for (int x = n; x >= 1; --x)
    {
        cnt[x] += cnt[x + 2];
        if (k <= cnt[x])
        {
            limit = x;
            break;
        }
        k -= cnt[x];
    }
    if (!limit)
    {
        cout << "-1\n";
        return 0;
    }
    for (int i = 1; i < 2 * n; ++i)
    {
        int ans = 0;
        if (d[i] > limit)
            ans = (d[i] - limit + 1) / 2;
        if (k && d[i] >= limit && (d[i] - limit) % 2 == 0)
        {
            ++ans;
            --k;
        }
        cout << ans << (i == 2 * n - 1 ? '\n' : ' ');
    }
}
