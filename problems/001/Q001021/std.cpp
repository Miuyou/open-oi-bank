#include <bits/stdc++.h>
using namespace std;
int w[200005];
bool del[200005], keep[200005];
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    for (int i = 1; i <= m; ++i)
        cin >> w[i];
    for (int i = 1; i <= n; ++i)
    {
        int p, d;
        cin >> p >> d;
        del[i] = del[p] || d;
    }
    int cnt = 0;
    while (k--)
    {
        int x, y;
        cin >> x >> y;
        if (del[x])
            ++cnt;
        else
            keep[y] = true;
    }
    long long ans = 0;
    for (int i = 1; i <= m; ++i)
        if (!keep[i])
            ans += w[i];
    cout << cnt << ' ' << ans;
}
