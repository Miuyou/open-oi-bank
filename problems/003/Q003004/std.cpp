#include <bits/stdc++.h>
using namespace std;
const int N = 200005;
int p[12], tot;
void split(int n)
{
    for (int i = 2; i <= n / i; ++i)
    {
        if (n % i)
            continue;
        p[++tot] = i;
        while (n % i == 0)
            n /= i;
    }
    if (n > 1)
        p[++tot] = n;
}
long long sum[N];
int b[N];
int main()
{
    int n, k;
    scanf("%d%d", &n, &k);
    for (int i = 1; i <= k; ++i)
    {
        int x;
        scanf("%d", &x);
        sum[i] = sum[i - 1] + x;
    }
    split(n);
    int ans = n;
    for (int i = 1; i <= tot; ++i)
    {
        int v = p[i];
        for (int j = 0; j <= k; ++j)
            b[j] = (sum[j] % v + v) % v;
        sort(b, b + k + 1);
        int c = unique(b, b + k + 1) - b;
        ans = ans / v * (v - c);
    }
    printf("%d\n", ans);
}
