#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int p[N], start[N], day[N], cnt[450][450];
int main()
{
    int n, q;
    scanf("%d%d", &n, &q);
    for (int i = 1; i <= n; ++i)
        scanf("%d", &p[i]);
    int b = sqrt(q);
    for (int i = 1; i <= q; ++i)
    {
        int x;
        scanf("%d", &x);
        if (x)
        {
            int d = p[x], w = start[x] ? -1 : 1;
            int s = start[x] ? start[x] : i;
            if (d <= b)
                cnt[d][s % d] += w;
            else
                for (int j = s; j <= q; j += d)
                    day[j] += w;
            start[x] = w == 1 ? i : 0;
        }
        int ans = day[i];
        for (int d = 1; d <= b; ++d)
            ans += cnt[d][i % d];
        printf("%d%c", ans, i < q ? ' ' : '\n');
    }
}
