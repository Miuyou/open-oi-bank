#include <bits/stdc++.h>
using namespace std;
const int N = 1500 + 10;
int a[N][N];
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= n; ++i)
        fill(a[i] + 1, a[i] + n + 1, 1000000001);
    while (m--)
    {
        int x, y, w;
        scanf("%d%d%d", &x, &y, &w);
        a[x][y] = min(a[x][y], w);
    }
    while (q--)
    {
        int k, x;
        scanf("%d%d", &k, &x);
        long long ans = 0;
        bool flag = 1;
        for (int i = 1; i < k; ++i)
        {
            int y;
            scanf("%d", &y);
            if (a[x][y] > 1000000000)
                flag = 0;
            ans += a[x][y];
            x = y;
        }
        printf("%lld\n", flag ? ans : -1);
    }
}
