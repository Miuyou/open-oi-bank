#include <bits/stdc++.h>
using namespace std;
const int N = 400010;
struct node
{
    long long x;
    int ch[2], h, c, s;
} t[N];
int tot, root;
void pull(int p)
{
    int l = t[p].ch[0], r = t[p].ch[1];
    t[p].h = max(t[l].h, t[r].h) + 1;
    t[p].s = t[l].s + t[r].s + t[p].c;
}
int rotate(int p, int d)
{
    int u = t[p].ch[d];
    t[p].ch[d] = t[u].ch[d ^ 1];
    t[u].ch[d ^ 1] = p;
    pull(p);
    pull(u);
    return u;
}
int add(int p, long long x, int v)
{
    if (!p)
    {
        p = ++tot;
        t[p].x = x;
        t[p].c = 1;
    }
    else if (x == t[p].x)
        t[p].c += v;
    else
    {
        int d = x > t[p].x;
        int u = t[p].ch[d] = add(t[p].ch[d], x, v);
        if (t[u].h > t[t[p].ch[d ^ 1]].h + 1)
        {
            if (t[t[u].ch[d ^ 1]].h > t[t[u].ch[d]].h)
                t[p].ch[d] = rotate(u, d ^ 1);
            return rotate(p, d);
        }
    }
    pull(p);
    return p;
}
long long kth(int k)
{
    int p = root;
    while (true)
    {
        int l = t[p].ch[0];
        if (k <= t[l].s)
            p = l;
        else if (k <= t[l].s + t[p].c)
            return t[p].x;
        else
        {
            k -= t[l].s + t[p].c;
            p = t[p].ch[1];
        }
    }
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        root = add(root, x, 1);
    }
    for (int i = 1; i < n; ++i)
    {
        int l, r;
        cin >> l >> r;
        long long x = kth(l), y = kth(r);
        root = add(root, x, -1);
        root = add(root, y, -1);
        root = add(root, x + y, 1);
        cout << y - x << " " << kth((n - i + 1) / 2) << "\n";
    }
}
