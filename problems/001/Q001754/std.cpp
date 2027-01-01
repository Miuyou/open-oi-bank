#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 500000 + 10;
ll u[N], v[N], s[N], t[N];
int main()
{
    int n, h, k;
    cin >> n >> h >> k;
    for (int i = 1; i <= n; ++i)
    {
        int a, x, y;
        scanf("%d%d%d", &a, &x, &y);
        u[a + 1] += x;
        s[a + 1] += 1LL * x * a;
        v[a] += y;
        t[a] += 1LL * y * a;
    }
    for (int i = 1; i <= h + 1; ++i)
    {
        u[i] += u[i - 1];
        s[i] += s[i - 1];
    }
    for (int i = h; i >= 0; --i)
    {
        v[i] += v[i + 1];
        t[i] += t[i + 1];
    }
    ll best = LLONG_MAX;
    int pos = 0, cnt = 0;
    for (int l = 0; l + k <= h; ++l)
    {
        int r = l + k;
        ll cost = l * u[l] - s[l] + t[r + 1] - r * v[r + 1];
        if (cost < best)
            best = cost, pos = l, cnt = 1;
        else if (cost == best)
            cnt++;
    }
    cout << best << " " << pos << " " << cnt;
}
