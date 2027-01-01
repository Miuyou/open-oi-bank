#include <bits/stdc++.h>
using namespace std;

bool accept(long long d, int t, int u)
{
    if (d <= 0)
        return true;
    long long h = (d - 1) / t + 1;
    return h <= 20 && u < (1 << (20 - h));
}

int a[200010];
char b[200010];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    cin >> (b + 1);
    long long cur = 0;
    for (int i = 1; i <= n; ++i)
        if (b[i] == '1')
            cur += a[i];
    long long best = cur;
    int bad = 0;
    while (q--)
    {
        int x, y, t, u;
        cin >> x >> y >> t >> u;
        if (b[x] == '0' || b[y] == '1')
        {
            ++bad;
            continue;
        }
        b[x] = '0';
        int l = y == 1 ? n : y - 1, r = y == n ? 1 : y + 1;
        int d = a[y] - a[x];
        if (b[l] == '1' || b[r] == '1')
            ++bad;
        else if (accept(d, t, u))
        {
            b[y] = '1';
            cur += d;
            best = min(best, cur);
            continue;
        }
        b[x] = '1';
    }
    cout << bad << " " << best << " " << cur;
}
