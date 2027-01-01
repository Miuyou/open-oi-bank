#include <bits/stdc++.h>
using namespace std;
const int N = 2000010;
bool f[N];
void init(int n)
{
    f[0] = f[1] = 1;
    for (int i = 2; i * i <= n; ++i)
        if (!f[i])
            for (int j = i * i; j <= n; j += i)
                f[j] = 1;
}
long long a[N], sum[N];
int main()
{
    int n, q, m = 1;
    cin >> n >> q;
    for (int i = 1, x; i <= n; ++i)
    {
        cin >> x;
        a[x] += x;
        m = max(m, x);
    }
    init(m);
    for (int i = 2; i <= m; ++i)
    {
        sum[i] = sum[i - 1];
        if (!f[i])
            for (int j = i; j <= m; j += i)
                sum[i] += a[j];
    }
    while (q--)
    {
        int l, r;
        cin >> l >> r;
        printf("%lld\n", sum[min(r, m)] - sum[min(l - 1, m)]);
    }
}
