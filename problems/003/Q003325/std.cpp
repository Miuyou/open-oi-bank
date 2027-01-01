#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int p[N];
long long f[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%lld", &f[i]);
    for (int i = 2; i <= n; ++i)
        scanf("%d", &p[i]);
    for (int i = n; i > 1; --i)
        f[p[i]] -= f[i];
    for (int i = 1; i <= n; ++i)
        printf("%lld%c", f[i], i < n ? ' ' : '\n');
}
