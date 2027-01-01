#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int p[N], sz[N], red[N];
long long up[N], down[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> p[i];
    for (int i = 1; i <= n; ++i)
    {
        cin >> red[i];
        sz[i] = 1;
    }
    long long base = 0;
    for (int i = n; i >= 2; --i)
    {
        sz[p[i]] += sz[i];
        red[p[i]] += red[i];
        base += red[i];
    }
    int k = red[1];
    for (int i = 2; i <= n; ++i)
    {
        int x = p[i];
        up[i] = up[x] + (x == 1 ? 0 : k - 2 * red[x]);
        down[i] = sz[i] - 2 * red[i];
    }
    for (int i = n; i >= 2; --i)
        down[p[i]] += down[i];
    int pos = 0;
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
        if (sz[i] == k)
        {
            long long cost = base + up[i] + down[i];
            if (!pos || cost < ans)
            {
                ans = cost;
                pos = i;
            }
        }
    if (!pos)
        cout << "-1 0";
    else
        cout << ans << " " << pos;
}
