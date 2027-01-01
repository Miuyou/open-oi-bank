#include <bits/stdc++.h>
using namespace std;
const int N = 300010;
int a[N], w[N], b[N], c[N];
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
        cin >> w[i];
    for (int i = 1; i <= m; ++i)
    {
        int x;
        cin >> x;
        ++b[x];
    }
    int l = 1, s = 0, cnt = 0;
    long long cost = 0, best = LLONG_MAX;
    for (int r = 1; r <= n; ++r)
    {
        int x = a[r];
        if (c[x] < b[x])
            ++s;
        ++c[x];
        cost += w[r];
        while (s >= k)
        {
            if (cost < best)
            {
                best = cost;
                cnt = 1;
            }
            else if (cost == best)
                ++cnt;
            int y = a[l];
            if (c[y] <= b[y])
                --s;
            --c[y];
            cost -= w[l++];
        }
    }
    if (!cnt)
        cout << "-1 0";
    else
        cout << best << " " << cnt;
}
