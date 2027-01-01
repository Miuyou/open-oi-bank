#include <bits/stdc++.h>
using namespace std;
long long a[200005], b[200005];
int main()
{
    int n, k;
    long long c, m;
    cin >> n >> k >> c >> m;
    for (int i = 0; i <= n; ++i)
        scanf("%lld", &a[i]);
    for (int i = n; i >= 0; --i)
    {
        for (int j = k; j > 0; --j)
            b[j] = (b[j] * c + b[j - 1]) % m;
        b[0] = (b[0] * c + a[i]) % m;
    }
    for (int i = 0; i <= k; ++i)
        printf("%lld%c", b[i], i == k ? '\n' : ' ');
}
