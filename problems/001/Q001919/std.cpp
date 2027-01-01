#include <bits/stdc++.h>
using namespace std;
const int V = 200000 + 10;
struct Group
{
    int g, cnt;
} a[25], b[25];
long long ans[V];
int len[V];
int main()
{
    int n, q, tot = 0;
    cin >> n >> q;
    while (n--)
    {
        int x;
        scanf("%d", &x);
        int k = 1;
        b[k] = {x, 1};
        for (int i = 1; i <= tot; ++i)
        {
            int g = gcd(a[i].g, x);
            if (b[k].g == g)
                b[k].cnt += a[i].cnt;
            else
                b[++k] = {g, a[i].cnt};
        }
        int sum = 0;
        tot = k;
        for (int i = 1; i <= tot; ++i)
        {
            a[i] = b[i];
            int g = a[i].g;
            ans[g] += a[i].cnt;
            sum += a[i].cnt;
            len[g] = max(len[g], sum);
        }
    }
    while (q--)
    {
        int d;
        scanf("%d", &d);
        printf("%lld %d\n", ans[d], len[d]);
    }
}
