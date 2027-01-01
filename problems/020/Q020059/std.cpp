#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 200010;
ll a[N], b[N], x[N];
int p[N];
ll cost(int i, ll t)
{
    return a[i] * a[i] + b[i] - 2 * a[i] * t;
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> a[i] >> b[i];
    for (int i = 1; i <= m; ++i)
        cin >> x[i];
    p[0] = 1;
    p[n] = m + 1;
    for (int i = 1; i < n; ++i)
    {
        int l = 1, r = m + 1;
        while (l < r)
        {
            int mid = (l + r) / 2;
            if (cost(i + 1, x[mid]) < cost(i, x[mid]))
                r = mid;
            else
                l = mid + 1;
        }
        p[i] = l;
    }
    for (int i = 1; i <= n; ++i)
    {
        if (p[i] <= p[i - 1])
        {
            cout << -1;
            return 0;
        }
    }
    for (int i = 1; i <= n; ++i)
        cout << p[i] - p[i - 1] << " ";
}
