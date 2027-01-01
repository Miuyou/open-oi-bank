#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, m, f[N], s[N], r[N];
int find(int x)
{
    if (f[x] == x)
        return x;
    return f[x] = find(f[x]);
}
bool merge(int x, int y)
{
    x = find(x);
    y = find(y);
    if (x == y)
        return 0;
    if (s[x] < s[y])
        swap(x, y);
    f[y] = x;
    s[x] += s[y];
    return 1;
}
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        f[i] = i;
        s[i] = 1;
    }
    int cnt = n;
    while (m--)
    {
        int x, y;
        cin >> x >> y;
        if (merge(x, y))
            --cnt;
    }
    for (int i = 1; i <= n; ++i)
        r[find(i)] = i;
    int t = 0, k = 0;
    for (int i = 1; i <= n; ++i)
    {
        t = max(t, r[find(i)]);
        if (i == t)
            ++k;
    }
    cout << cnt - k << " " << k;
}
