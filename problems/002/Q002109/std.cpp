#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, x, bad = 0, last[30] = {};
    cin >> n >> x;
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        int a, u = i;
        scanf("%d", &a);
        if ((a | x) != x)
            bad = i;
        for (int j = 0; j < 30; ++j)
        {
            if ((a >> j) & 1)
                last[j] = i;
            if ((x >> j) & 1)
                u = min(u, last[j]);
        }
        ans += max(0, u - bad);
    }
    cout << ans;
}
