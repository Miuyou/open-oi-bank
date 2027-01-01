#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int w[N], z[300010];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &w[i]);
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        z[i] = min(w[x], w[y]);
        w[x] -= z[i];
        w[y] -= z[i];
    }
    for (int i = 1; i <= n; ++i)
        putchar(w[i] ? '0' : '1');
    puts("");
    for (int i = 1; i <= m; ++i)
        printf("%d\n", z[i]);
}
