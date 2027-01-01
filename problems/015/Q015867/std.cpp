#include <bits/stdc++.h>
using namespace std;
const int M = 200000;
int p[M + 1], hi[M + 1], lo[M + 1], id[M + 1], ans[M + 1];
int main()
{
    int n;
    cin >> n;
    for (int i = 2; i <= M; ++i)
    {
        if (p[i])
            continue;
        for (int j = i; j <= M; j += i)
        {
            if (!p[j])
                p[j] = i;
        }
    }
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        ans[i] = 1;
        while (x > 1)
        {
            int d = p[x], e = 0;
            while (x % d == 0)
            {
                x /= d;
                ++e;
            }
            if (e > hi[d])
            {
                lo[d] = hi[d];
                hi[d] = e;
                id[d] = i;
            }
            else
                lo[d] = max(lo[d], e);
        }
    }
    for (int i = 2; i <= M; ++i)
    {
        for (int j = lo[i]; j < hi[i]; ++j)
            ans[id[i]] *= i;
    }
    int pos = 1;
    for (int i = 2; i <= n; ++i)
    {
        if (ans[i] > ans[pos])
            pos = i;
    }
    cout << pos << " " << ans[pos];
}
