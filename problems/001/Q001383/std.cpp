#include <bits/stdc++.h>
using namespace std;
int a[55], last[2010], c[2010][2010];
int main()
{
    int n, d, k, ans = 0;
    cin >> n >> d >> k;
    for (int i = 1; i <= d; ++i)
    {
        int m, t = 0;
        cin >> m;
        while (m--)
        {
            int x;
            cin >> x;
            if (last[x] == i)
                continue;
            last[x] = i;
            for (int j = 1; j <= t; ++j)
            {
                int u = min(a[j], x), v = max(a[j], x);
                if (++c[u][v] == k)
                    ans++;
            }
            a[++t] = x;
        }
    }
    cout << ans;
}
