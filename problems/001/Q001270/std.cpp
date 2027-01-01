#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
long long f[N];
int main()
{
    int n;
    long long k, cost = 1000000000000LL;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        int a, b, c;
        scanf("%d%d%d", &a, &b, &c);
        k -= a / b;
        f[i] = 1LL * (b - a % b) * c;
        cost = min(cost, 1LL * b * c);
    }
    if (k <= 0)
    {
        puts("0");
        return 0;
    }
    sort(f + 1, f + n + 1);
    long long ans = 0;
    for (int i = 1; i <= n && k && f[i] < cost; ++i)
    {
        ans += f[i];
        --k;
    }
    cout << ans + k * cost;
}
