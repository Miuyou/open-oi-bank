#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, l, r, p, q, a[N], que[N];
long long s[N];
bool f[N];
bool check(int h)
{
    int u = 1, v = 0;
    f[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        s[i] = s[i - 1] + (a[i] >= h ? q - p : -p);
        int j = i - l;
        if (j >= 0 && f[j])
        {
            while (u <= v && s[que[v]] >= s[j])
                --v;
            que[++v] = j;
        }
        while (u <= v && que[u] < i - r)
            ++u;
        f[i] = u <= v && s[que[u]] <= s[i];
    }
    return f[n];
}
int main()
{
    cin >> n >> l >> r >> p >> q;
    int x = 0, y = 0;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        y = max(y, a[i]);
    }
    if (!check(0))
    {
        cout << -1;
        return 0;
    }
    while (x < y)
    {
        int mid = x + (y - x + 1) / 2;
        if (check(mid))
            x = mid;
        else
            y = mid - 1;
    }
    cout << x;
}
