#include <bits/stdc++.h>
using namespace std;
const int N = 500005;
long long f[N];
int g[N], q[N];
bool better(int x, int y)
{
    if (f[x] != f[y])
        return f[x] > f[y];
    return g[x] <= g[y];
}
int main()
{
    int n, l = 0, r = 0, p = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int a, b, w;
        scanf("%d%d%d", &a, &b, &w);
        while (p <= b)
        {
            while (l < r && better(p, q[r - 1]))
                --r;
            q[r++] = p++;
        }
        while (q[l] < a)
            ++l;
        int j = q[l];
        f[i] = f[j] + w;
        g[i] = g[j] + 1;
    }
    cout << f[n] << " " << g[n];
}
