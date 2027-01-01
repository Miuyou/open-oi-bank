#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
long long l[N], r[N], a[N];
int main()
{
    int q, n = 1;
    cin >> r[1] >> a[1] >> q;
    l[1] = 1;
    while (q--)
    {
        int p;
        long long k;
        scanf("%d%lld", &p, &k);
        if (k > r[p] - l[p])
        {
            puts("-1");
            continue;
        }
        n++;
        if (k <= a[p] - l[p])
        {
            l[n] = l[p];
            r[n] = a[p] - 1;
            a[n] = l[p] + k - 1;
            l[p] = a[p];
        }
        else
        {
            k -= a[p] - l[p];
            l[n] = a[p] + 1;
            r[n] = r[p];
            a[n] = a[p] + k;
            r[p] = a[p];
        }
        printf("%lld\n", a[n]);
    }
}
