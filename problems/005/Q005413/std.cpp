#include <bits/stdc++.h>
using namespace std;
const int N = 5010;
int a[N], l[N], r[N], s[N], cnt[N], rt, tot;
void add(int &x, int v)
{
    if (!x)
    {
        x = ++tot;
        a[x] = v;
    }
    s[x]++;
    if (v == a[x])
        cnt[x]++;
    else if (v < a[x])
        add(l[x], v);
    else
        add(r[x], v);
}
int lesscnt(int x, int v)
{
    if (!x)
        return 0;
    if (v <= a[x])
        return lesscnt(l[x], v);
    return s[l[x]] + cnt[x] + lesscnt(r[x], v);
}
int kth(int x, int k)
{
    int t = s[l[x]];
    if (k <= t)
        return kth(l[x], k);
    if (k <= t + cnt[x])
        return a[x];
    return kth(r[x], k - t - cnt[x]);
}
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        int k, x;
        cin >> k >> x;
        if (k == 1)
            add(rt, x);
        if (k == 2)
            cout << lesscnt(rt, x) + 1 << "\n";
        if (k == 3)
            cout << kth(rt, x) << "\n";
    }
}
