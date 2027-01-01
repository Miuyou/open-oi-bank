#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
long long a[N], b[N];
int main()
{
    int n, q;
    cin >> n >> q;
    while (q--)
    {
        int l, r, d, v;
        scanf("%d%d%d%d", &l, &r, &d, &v);
        if (d == 1)
        {
            a[l] += v;
            a[r + 1] -= v;
        }
        else
        {
            r -= (r - l) % 2;
            b[l] += v;
            b[r + 2] -= v;
        }
    }
    for (int i = 1; i <= n; ++i)
    {
        a[i] += a[i - 1];
        if (i >= 3)
            b[i] += b[i - 2];
        printf("%lld ", a[i] + b[i]);
    }
}
