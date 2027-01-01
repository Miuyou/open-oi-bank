#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], x[N], cnt[N], pos[N], len[N], last[N];
vector<int> ask[N];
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
        scanf("%d%d", &x[i], &d);
        if (d <= b)
            ask[d].push_back(i);
        else
        {
            for (int j = x[i]; j <= n; j += d + a[j])
            {
                ++cnt[i];
                pos[i] = j;
            }
        }
    }
    for (int d = 1; d <= b; ++d)
        if (!ask[d].empty())
        {
            for (int i = n; i >= 1; --i)
            {
                int j = i + d + a[i];
                len[i] = 1 + (j <= n ? len[j] : 0);
                last[i] = j <= n ? last[j] : i;
            }
            for (int i : ask[d])
            {
                cnt[i] = len[x[i]];
                pos[i] = last[x[i]];
            }
        }
    for (int i = 1; i <= q; ++i)
        printf("%d %d\n", cnt[i], pos[i]);
}
