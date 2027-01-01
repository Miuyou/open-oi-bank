#include <bits/stdc++.h>
using namespace std;
struct node
{
    int l, r, id;
    string s;
};
bool cmp(const node &x, const node &y)
{
    if (x.l != y.l)
        return x.l < y.l;
    return x.id < y.id;
}
node a[200010];
int main()
{
    string s, t;
    int q;
    cin >> s >> q;
    for (int i = 1; i <= q; ++i)
    {
        cin >> a[i].l >> a[i].r >> a[i].s;
        a[i].id = i;
    }
    sort(a + 1, a + q + 1, cmp);
    int l = 1, cnt = 0;
    for (int i = 1; i <= q; ++i)
    {
        if (a[i].l < l)
            continue;
        ++cnt;
        t += s.substr(l - 1, a[i].l - l);
        t += a[i].s;
        l = a[i].r + 1;
    }
    cout << cnt << "\n"
         << t << s.substr(l - 1);
}
