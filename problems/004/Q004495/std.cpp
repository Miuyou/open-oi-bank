#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int x[N], t[N], v[N];
long long f[N], ans[N];
vector<int> op[N];
int main()
{
    int n, q;
    scanf("%d%d", &n, &q);
    int b = sqrt(q);
    for (int i = 1; i <= q; ++i)
    {
        int d;
        scanf("%d%d%d%d", &x[i], &d, &t[i], &v[i]);
        if (d <= b)
            op[d].push_back(i);
        else
            for (int j = 0; j < t[i]; ++j)
                ans[x[i] + j * d] += v[i];
    }
    for (int d = 1; d <= b; ++d)
        if (!op[d].empty())
        {
            fill(f + 1, f + n + 1, 0);
            for (int i : op[d])
            {
                f[x[i]] += v[i];
                int h = x[i] + t[i] * d;
                if (h <= n)
                    f[h] -= v[i];
            }
            for (int i = 1; i <= n; ++i)
            {
                if (i > d)
                    f[i] += f[i - d];
                ans[i] += f[i];
            }
        }
    for (int i = 1; i <= n; ++i)
        printf("%lld%c", ans[i], i < n ? ' ' : '\n');
}
