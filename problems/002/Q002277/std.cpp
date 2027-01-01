#include <bits/stdc++.h>
using namespace std;
const int N = 200005;
const long long inf = 1LL << 60;
long long f[N];
int main()
{
    int n, q;
    scanf("%d%d", &n, &q);
    for (int i = 1; i <= n; ++i)
    {
        int a, b;
        scanf("%d%d", &a, &b);
        f[i] = inf;
        if (a != -1 && f[i - 1] != inf)
            f[i] = f[i - 1] + a;
        if (b != -1 && f[i / 2] != inf)
            f[i] = min(f[i], f[i / 2] + b);
    }
    while (q--)
    {
        int s;
        long long t;
        scanf("%d%lld", &s, &t);
        puts(f[s] <= t ? "YES" : "NO");
    }
}
