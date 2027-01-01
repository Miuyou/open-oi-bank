#include <bits/stdc++.h>
using namespace std;
using ll = long long;
map<ll, int> c;
ll d;
int calc(ll x)
{
    if (!d)
        return c[x] > 0;
    return max(0, c[x] - c[x - d]);
}
int main()
{
    int q, ans = 0;
    cin >> q >> d;
    while (q--)
    {
        int op;
        ll x;
        scanf("%d%lld", &op, &x);
        ans -= calc(x);
        if (d)
            ans -= calc(x + d);
        if (op == 1)
            c[x]++;
        else if (c[x])
            c[x]--;
        ans += calc(x);
        if (d)
            ans += calc(x + d);
        printf("%d\n", ans);
    }
}
