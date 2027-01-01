#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pii = pair<int, int>;
const int N = 200000 + 10;
priority_queue<pii> l;
priority_queue<pii, vector<pii>, greater<pii>> r;
bool dead[N], side[N];
int a[N], nl, nr;
ll sl, sr;
void clean()
{
    while (!l.empty() && dead[l.top().second])
        l.pop();
    while (!r.empty() && dead[r.top().second])
        r.pop();
}
void add(int i, int d)
{
    side[i] = d;
    if (!d)
    {
        nl++;
        sl += a[i];
        l.push({a[i], i});
    }
    else
    {
        nr++;
        sr += a[i];
        r.push({a[i], i});
    }
}
void removeOne(int i)
{
    if (!side[i])
        nl--, sl -= a[i];
    else
        nr--, sr -= a[i];
}
int main()
{
    int q;
    cin >> q;
    for (int i = 1; i <= q; ++i)
    {
        int op, x;
        scanf("%d%d", &op, &x);
        if (op == 1)
        {
            a[i] = x;
            add(i, nl && pii{x, i} > l.top());
        }
        else
        {
            dead[x] = true;
            removeOne(x);
        }
        clean();
        if (nl > nr + 1)
        {
            int u = l.top().second;
            l.pop();
            removeOne(u);
            add(u, 1);
        }
        else if (nl < nr)
        {
            int u = r.top().second;
            r.pop();
            removeOne(u);
            add(u, 0);
        }
        clean();
        int v = nl > nr ? l.top().first : 0;
        printf("%lld %d\n", sr - sl + v, v);
    }
}
