#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int l[N], r[N], d[N], root[N];
long long v[N];
long long tag[N], sum[N];
int cnt[N], tot;
void add(int p, long long x)
{
    if (!p)
        return;
    v[p] += x;
    tag[p] += x;
}
void push(int p)
{
    add(l[p], tag[p]);
    add(r[p], tag[p]);
    tag[p] = 0;
}
bool before(int x, int y)
{
    if (v[x] != v[y])
        return v[x] < v[y];
    return x < y;
}
int meld(int x, int y)
{
    if (!x || !y)
        return x + y;
    if (before(y, x))
        swap(x, y);
    push(x);
    r[x] = meld(r[x], y);
    if (d[l[x]] < d[r[x]])
        swap(l[x], r[x]);
    d[x] = d[r[x]] + 1;
    return x;
}
void put(int x, int w)
{
    int p = ++tot;
    v[p] = w;
    d[p] = 1;
    root[x] = meld(root[x], p);
    sum[x] += w;
    cnt[x]++;
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        put(i, x);
    }
    while (q--)
    {
        int op, x, y;
        scanf("%d%d%d", &op, &x, &y);
        if (op == 1)
        {
            root[x] = meld(root[x], root[y]);
            sum[x] += sum[y];
            cnt[x] += cnt[y];
            root[y] = cnt[y] = 0;
            sum[y] = 0;
        }
        if (op == 2)
        {
            int dead = 0;
            add(root[x], -y);
            sum[x] -= 1LL * cnt[x] * y;
            while (root[x] && v[root[x]] <= 0)
            {
                int p = root[x];
                push(p);
                sum[x] -= v[p];
                dead++;
                cnt[x]--;
                root[x] = meld(l[p], r[p]);
            }
            printf("%d %lld\n", dead, sum[x]);
        }
        if (op == 3)
            put(x, y);
    }
}
