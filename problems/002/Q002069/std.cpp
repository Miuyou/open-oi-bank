#include <bits/stdc++.h>
using namespace std;
int power(int x, long long k, int m)
{
    int ans = 1 % m;
    x %= m;
    while (k)
    {
        if (k & 1)
            ans = 1LL * ans * x % m;
        x = 1LL * x * x % m;
        k >>= 1;
    }
    return ans;
}
const int N = 200000 + 10;
int x[N];
int main()
{
    int n, m;
    long long k;
    scanf("%d%lld%d", &n, &k, &m);
    for (int i = 1; i <= n; ++i)
        scanf("%d", &x[i]);
    if (k == 1)
    {
        puts("0");
        return 0;
    }
    sort(x + 1, x + n + 1);
    long long sum = 0, ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        ans = (ans + 1LL * (i - 1) * x[i] - sum) % m;
        sum += x[i];
    }
    ans = ans * 2 % m * ((k - 1) % m) % m * power(n, k - 2, m) % m;
    cout << ans;
}
