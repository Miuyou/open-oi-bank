#include <bits/stdc++.h>
using namespace std;
const int N = 300005;
const long long inf = 1LL << 60;
int a[N], c[N], d[N], q[N];
long long f[N];
int main()
{
    int n, x, y;
    cin >> n >> x >> y;
    int s = 0, t = 0, u = 0, v = 0, l = 0, r = 0, p = 0;
    for (int i = 1; i <= n; ++i)
    {
        int w;
        scanf("%d%d", &a[i], &w);
        if (++c[a[i]] == 1)
            ++s;
        if (++d[a[i]] == 1)
            ++t;
        while (s > y)
        {
            if (!--c[a[++u]])
                --s;
        }
        while (t >= x)
        {
            if (!--d[a[++v]])
                --t;
        }
        while (p < v)
        {
            if (f[p] != -inf)
            {
                while (l < r && f[q[r - 1]] <= f[p])
                    --r;
                q[r++] = p;
            }
            ++p;
        }
        while (l < r && q[l] < u)
            ++l;
        f[i] = l < r ? f[q[l]] + w : -inf;
    }
    if (f[n] == -inf)
        cout << "Impossible";
    else
        cout << f[n];
}
