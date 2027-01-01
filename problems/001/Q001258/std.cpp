#include <bits/stdc++.h>
using namespace std;
const int N = 1000 + 10;
int a[N][N];
int dx[4] = {-1, 0, 1, 0}, dy[4] = {0, 1, 0, -1};
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
            scanf("%d", &a[i][j]);
    }
    long long sum = 0, best = 1LL << 60, ways = 0;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            int h = a[i][j], b[4];
            if (!h)
                continue;
            for (int k = 0; k < 4; ++k)
            {
                b[k] = a[i + dx[k]][j + dy[k]];
                sum += max(h - b[k], 0);
            }
            sort(b, b + 4);
            int l = min(b[1], h - 1), r = min(b[2], h - 1);
            long long change = 0;
            for (int x : b)
                change += abs(x - l) - abs(x - h);
            if (change < best)
            {
                best = change;
                ways = 0;
            }
            if (change == best)
                ways += r - l + 1;
        }
    }
    cout << sum + best << " " << ways;
}
