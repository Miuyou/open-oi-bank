#include <bits/stdc++.h>
using namespace std;
struct event
{
    int c, id;
};
map<long long, event> d;
long long ans[200010];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        long long l, r;
        cin >> l >> r;
        ++d[l].c;
        d[l].id ^= i;
        --d[r + 1].c;
        d[r + 1].id ^= i;
    }
    long long last = d.begin()->first;
    int c = 0, id = 0;
    for (auto [x, t] : d)
    {
        if (c == 1)
            ans[id] += x - last;
        last = x;
        c += t.c;
        id ^= t.id;
    }
    for (int i = 1; i <= n; ++i)
        printf("%lld%c", ans[i], i == n ? '\n' : ' ');
}
