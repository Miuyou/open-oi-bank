#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
vector<int> v[N];
int a[N], d[N], que[N];
long long f[N];
int main()
{
    int n, m, l = 0, r = 0;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        f[i] = a[i];
    }
    while (m--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        d[y]++;
    }
    for (int i = 1; i <= n; ++i)
        if (!d[i])
            que[r++] = i;
    while (l < r)
    {
        int x = que[l++];
        for (auto y : v[x])
        {
            f[y] = max(f[y], f[x] + a[y]);
            if (!--d[y])
                que[r++] = y;
        }
    }
    for (int i = 1; i <= n; ++i)
        printf("%lld%c", f[i], i < n ? ' ' : '\n');
}
