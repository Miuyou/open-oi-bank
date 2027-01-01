#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int c[N];
long long ans[N];
int main()
{
    int n, b, q;
    cin >> n >> b >> q;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &c[i]);
    int x = b, y = b;
    for (int i = 1; i <= n / 2; ++i)
    {
        int u = x % n + 1, z = u % n + 1;
        ans[z] = ans[x] + c[u];
        x = z;
        int t = (y + n - 3) % n + 1;
        ans[t] = ans[y] + c[t];
        y = t;
    }
    while (q--)
    {
        int z;
        scanf("%d", &z);
        printf("%lld\n", ans[z]);
    }
}
