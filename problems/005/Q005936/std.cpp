#include <bits/stdc++.h>
using namespace std;
const int N = 5000010;
int l[200010], r[200010], a[N];
bool f[N];
int main()
{
    int q, n = 0;
    cin >> q;
    for (int i = 1; i <= q; ++i)
    {
        cin >> l[i] >> r[i];
        n = max(n, r[i]);
    }
    f[1] = 1;
    for (int i = 2; i * i <= n; ++i)
        if (!f[i])
            for (int j = i * i; j <= n; j += i)
                f[j] = 1;
    for (int i = 1; i <= n; ++i)
        a[i] = a[i - 1] + (i % 2 && !f[i] && !f[(i + 1) / 2]);
    for (int i = 1; i <= q; ++i)
        printf("%d\n", a[r[i]] - a[l[i] - 1]);
}
