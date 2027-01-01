#include <bits/stdc++.h>
using namespace std;
int pos[500010];
int main()
{
    int n, m = 0, x;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &x);
        if (x % 2)
            pos[++m] = i;
    }
    long long ans = -1;
    for (int p = 1; p <= 2; ++p)
    {
        if ((n + 2 - p) / 2 != m)
            continue;
        long long s = 0;
        for (int i = 1; i <= m; ++i)
            s += abs(pos[i] - (p + 2 * i - 2));
        if (ans < 0 || s < ans)
            ans = s;
    }
    cout << ans;
}
