#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], f[N], d[N], save[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
    {
        cin >> f[i];
        if (f[i])
            ++d[f[i]];
    }
    queue<int> q;
    for (int i = 1; i <= n; ++i)
        if (!d[i])
            q.push(i);
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        int y = f[x];
        if (y && --d[y] == 0)
            q.push(y);
    }
    for (int i = 1; i <= n; ++i)
    {
        if (d[i])
        {
            int x = i, l = a[i], r = i;
            while (d[x])
            {
                l = min(l, a[x]);
                r = max(r, x);
                d[x] = 0;
                x = f[x];
            }
            save[r] = l;
        }
    }
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        ans += a[i] - save[i];
        cout << ans << " ";
    }
}
