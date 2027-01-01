#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int n, a[N];
map<pair<int, int>, int> cnt;
long long ans;
void change(int i, int v)
{
    if (i < 1 || i + 2 > n)
        return;
    pair<int, int> t = {a[i + 1] - a[i], a[i + 2] - a[i + 1]};
    if (v == 1)
        ans += cnt[t]++;
    else
    {
        ans -= --cnt[t];
        if (!cnt[t])
            cnt.erase(t);
    }
}
int main()
{
    int q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    for (int i = 1; i <= n - 2; ++i)
        change(i, 1);
    while (q--)
    {
        int p, x;
        scanf("%d%d", &p, &x);
        for (int i = p - 2; i <= p; ++i)
            change(i, -1);
        a[p] = x;
        for (int i = p - 2; i <= p; ++i)
            change(i, 1);
        printf("%lld\n", ans);
    }
}
