#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
pair<int, int> e[N];
int main()
{
    int n, p, l, r, m = 0, cur = 0;
    scanf("%d%d%d%d", &n, &p, &l, &r);
    for (int i = 1; i <= n; ++i)
    {
        if (i == p)
            continue;
        int x;
        scanf("%d", &x);
        if (i < p)
        {
            if (x > l)
                ++cur;
            if (l < x && x <= r)
                e[++m] = {x, -1};
        }
        else
        {
            if (x < l)
                ++cur;
            if (l < x + 1 && x + 1 <= r)
                e[++m] = {x + 1, 1};
        }
    }
    sort(e + 1, e + m + 1);
    int ans = cur, pos = l;
    for (int i = 1; i <= m;)
    {
        int x = e[i].first;
        while (i <= m && e[i].first == x)
        {
            cur += e[i].second;
            ++i;
        }
        if (cur < ans)
        {
            ans = cur;
            pos = x;
        }
    }
    printf("%d %d\n", ans, pos);
}
