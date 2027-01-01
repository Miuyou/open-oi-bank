#include <bits/stdc++.h>
using namespace std;
const int N = 300005;
const long long inf = 1LL << 60;
int a[N], c[N], mx[N], mn[N], q[N];
long long f[N];
int main()
{
    int n, k, d;
    cin >> n >> k >> d;
    int u = 0, v = 0, x = 0, y = 0, l = 0, r = 0, p = 1;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d%d", &a[i], &c[i]);
        while (u < v && a[mx[v - 1]] <= a[i])
            --v;
        while (x < y && a[mn[y - 1]] >= a[i])
            --y;
        mx[v++] = mn[y++] = i;
        while (a[mx[u]] - a[mn[x]] > d)
        {
            if (mx[u] == p)
                ++u;
            if (mn[x] == p)
                ++x;
            ++p;
        }
        int j = i - k;
        if (j >= 0 && f[j] != inf)
        {
            while (l < r && f[q[r - 1]] + c[q[r - 1] + 1] >= f[j] + c[j + 1])
                --r;
            q[r++] = j;
        }
        while (l < r && q[l] < p - 1)
            ++l;
        f[i] = l < r ? f[q[l]] + c[q[l] + 1] : inf;
    }
    if (f[n] == inf)
        cout << -1;
    else
        cout << f[n];
}
