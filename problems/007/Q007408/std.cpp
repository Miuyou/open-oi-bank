#include <bits/stdc++.h>
using namespace std;
const long long inf = 1LL << 60;
int n, k[2];
bool seen[1 << 20], win[1 << 20];
long long t[2], f[1 << 20];
char s[25];
void dfs(int mask)
{
    if (seen[mask])
        return;
    seen[mask] = 1;
    long long lo = inf, hi = 0;
    for (int j = 0; j < 2; ++j)
    {
        for (int i = 0; i + k[j] <= n; ++i)
        {
            int take = ((1 << k[j]) - 1) << i;
            if (mask & take)
                continue;
            int nxt = mask | take;
            dfs(nxt);
            long long v = f[nxt] + t[j];
            if (!win[nxt])
                lo = min(lo, v);
            hi = max(hi, v);
        }
    }
    if (lo < inf)
    {
        win[mask] = 1;
        f[mask] = lo;
    }
    else
        f[mask] = hi;
}
int main()
{
    cin >> n >> k[0] >> k[1] >> t[0] >> t[1] >> s;
    int mask = 0;
    for (int i = 0; i < n; ++i)
        if (s[i] == '#')
            mask |= 1 << i;
    dfs(mask);
    cout << (win[mask] ? f[mask] : -f[mask]) << '\n';
}
