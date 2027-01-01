#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
long long a[N];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        scanf("%lld", &a[i]);
    int l = 1, r = n;
    while (q--)
    {
        char c;
        int k;
        scanf(" %c%d", &c, &k);
        if (c == 'L')
        {
            l += k;
            for (int i = 0; i < k; ++i)
                a[l + i] += a[l - 1 - i];
        }
        else
        {
            r -= k;
            for (int i = 0; i < k; ++i)
                a[r - i] += a[r + 1 + i];
        }
    }
    for (int i = l; i <= r; ++i)
        printf("%lld ", a[i]);
}
