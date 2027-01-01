#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], f[N], l[N], r[N], ans[N];
vector<int> ask[N];
bool peak(int i, int d)
{
    return a[i] > a[i - d] && a[i] > a[i + d];
}
int main()
{
    int n, q;
    scanf("%d%d", &n, &q);
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    int b = sqrt(q);
    for (int i = 1; i <= q; ++i)
    {
        int d;
        scanf("%d%d%d", &l[i], &r[i], &d);
        if (r[i] - l[i] < 2 * d)
            continue;
        if (d <= b)
            ask[d].push_back(i);
        else
            for (int j = l[i] + d; j + d <= r[i]; j += d)
                ans[i] += peak(j, d);
    }
    for (int d = 1; d <= b; ++d)
        if (!ask[d].empty())
        {
            for (int i = 1; i <= n; ++i)
                f[i] = (i > d ? f[i - d] : 0) + (i > d && i + d <= n && peak(i, d));
            for (int i : ask[d])
            {
                int p = l[i] + (r[i] - l[i]) / d * d;
                ans[i] = f[p - d] - f[l[i]];
            }
        }
    for (int i = 1; i <= q; ++i)
        printf("%d\n", ans[i]);
}
