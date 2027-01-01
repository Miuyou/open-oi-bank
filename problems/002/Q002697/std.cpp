#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int p[N], last[N];
long long s[N];
int main()
{
    int n, q;
    cin >> n >> q;
    p[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        p[i] = max(p[i - 1], last[x] + 1);
        last[x] = i;
        s[i] = s[i - 1] + i - p[i] + 1;
    }
    while (q--)
    {
        int l, r;
        scanf("%d%d", &l, &r);
        int t = upper_bound(p + l, p + r + 1, l) - p;
        long long len = t - l;
        printf("%lld\n", len * (len + 1) / 2 + s[r] - s[t - 1]);
    }
}
