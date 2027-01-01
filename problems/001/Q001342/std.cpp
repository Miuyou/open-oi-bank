#include <bits/stdc++.h>
using namespace std;
int a[200005], p[200005], cnt[200005], total[200005];
long long ans;

void change(int i, int k)
{
    ans += 1LL * k * (total[a[i]] - cnt[i]);
    total[a[i]] += k;
    cnt[i] += k;
}
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= m; ++i)
    {
        cin >> p[i];
        change(p[i], 1);
    }
    while (q--)
    {
        char c;
        int x, y;
        cin >> c >> x >> y;
        if (c == 'P')
        {
            change(p[x], -1);
            p[x] = y;
            change(y, 1);
        }
        else
        {
            int k = cnt[x];
            change(x, -k);
            a[x] = y;
            change(x, k);
        }
        cout << ans << '\n';
    }
}
