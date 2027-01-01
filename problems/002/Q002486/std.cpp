#include <bits/stdc++.h>
using namespace std;
long long l, r;
int cnt, hit, high;
void go(long long a, long long b, int d)
{
    ++cnt;
    high = max(high, d);
    if (a > r || b < l)
        return;
    if (l <= a && b <= r)
    {
        ++hit;
        return;
    }
    long long m = (a + b) / 2;
    go(a, m, d + 1);
    go(m + 1, b, d + 1);
}
int main()
{
    long long n;
    int q;
    scanf("%lld%d", &n, &q);
    while (q--)
    {
        scanf("%lld%lld", &l, &r);
        cnt = hit = high = 0;
        go(1, n, 1);
        printf("%d %d %d\n", cnt, hit, high);
    }
}
