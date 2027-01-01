#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], nxt[N], last[N], n, q, t;
bool ok(int k)
{
    set<int> s;
    int cost = 0;
    for (int i = 1; i <= q; ++i)
    {
        if (!s.erase(i))
            ++cost;
        if (cost > t)
            return false;
        if (nxt[i])
            s.insert(nxt[i]);
        if ((int)s.size() > k)
            s.erase(prev(s.end()));
    }
    return true;
}
int main()
{
    scanf("%d%d%d", &n, &q, &t);
    for (int i = 1; i <= q; ++i)
        scanf("%d", &a[i]);
    for (int i = q; i; --i)
    {
        nxt[i] = last[a[i]];
        last[a[i]] = i;
    }
    int l = 0, r = min(n, q) + 1;
    while (l < r)
    {
        int m = (l + r) / 2;
        if (ok(m))
            r = m;
        else
            l = m + 1;
    }
    printf("%d\n", l > min(n, q) ? -1 : l);
}
