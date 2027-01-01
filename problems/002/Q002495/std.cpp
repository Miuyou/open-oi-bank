#include <bits/stdc++.h>
using namespace std;
long long n, cnt;
set<long long> pos;
void flip(long long x)
{
    if (x == 0 || x == n)
        return;
    auto it = pos.lower_bound(x);
    bool del = *it == x;
    long long l = *prev(it), r = del ? *next(it) : *it;
    for (long long w = 2; w <= n; w *= 2)
    {
        long long a = x / w * w;
        if (a < x && l <= a && a + w <= r)
            cnt += del ? -1 : 1;
    }
    if (del)
        pos.erase(it);
    else
        pos.insert(x);
}
int main()
{
    int h, q;
    scanf("%d%d", &h, &q);
    n = 1LL << h;
    pos.insert(0);
    pos.insert(n);
    while (q--)
    {
        long long l, r;
        scanf("%lld%lld", &l, &r);
        flip(l - 1);
        flip(r);
        printf("%lld\n", 2 * cnt + 1);
    }
}
