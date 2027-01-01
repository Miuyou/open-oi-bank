#include <bits/stdc++.h>
using namespace std;
const int N = 200005;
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
int a[N];
int main()
{
    int n, p;
    long long k;
    scanf("%d%d%lld", &n, &p, &k);
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    int d = power(p, k, n);
    for (int i = 1; i <= n; ++i)
    {
        int j = i - d;
        if (j < 1)
            j += n;
        printf("%d%c", (a[i] + a[j]) % p, i == n ? '\n' : ' ');
    }
}
