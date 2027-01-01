#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int a[N];
set<int> pos[N];
map<int, int> cnt;
void change(int d, int v)
{
    cnt[d] += v;
    if (!cnt[d])
        cnt.erase(d);
}
void modify(int x, int c, int v)
{
    auto &s = pos[c];
    if (v == 1)
        s.insert(x);
    auto it = s.find(x);
    int l = it == s.begin() ? 0 : *prev(it);
    int r = next(it) == s.end() ? 0 : *next(it);
    if (l)
        change(x - l, v);
    if (r)
        change(r - x, v);
    if (l && r)
        change(r - l, -v);
    if (v == -1)
        s.erase(it);
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        modify(i, a[i], 1);
    }
    while (q--)
    {
        int x, c;
        scanf("%d%d", &x, &c);
        modify(x, a[x], -1);
        a[x] = c;
        modify(x, c, 1);
        if (cnt.empty())
            puts("-1 0");
        else
            printf("%d %d\n", cnt.begin()->first, cnt.begin()->second);
    }
}
