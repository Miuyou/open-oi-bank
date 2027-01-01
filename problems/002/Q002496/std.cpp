#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, q;
    scanf("%d%d", &n, &q);
    long long t = 0;
    int first = 0, cnt = 0, rmax = 0;
    for (int i = 1; i <= q; ++i)
    {
        int l, r;
        scanf("%d%d", &l, &r);
        t += r - l + 1;
        rmax = max(rmax, r);
        if (rmax + 2LL * i < t)
        {
            if (!first)
                first = i;
            ++cnt;
        }
    }
    printf("%d %d\n", first, cnt);
}
