#include <bits/stdc++.h>
using namespace std;
struct Row
{
    long long x;
    int b;
} a[200005];
int bad, best = INT_MAX;
long long first, ways;

bool cmp(Row u, Row v)
{
    return u.x < v.x;
}
void check(long long l, long long r)
{
    if (l > r)
        return;
    if (bad < best)
    {
        best = bad;
        first = l;
        ways = r - l + 1;
    }
    else if (bad == best)
        ways += r - l + 1;
}
int main()
{
    int n;
    long long m, p = 0;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i].x >> a[i].b;
        bad += a[i].b;
    }
    sort(a + 1, a + n + 1, cmp);
    for (int i = 1; i <= n;)
    {
        int j = i;
        check(p, a[i].x - 1);
        p = a[i].x;
        while (j <= n && a[j].x == p)
        {
            bad += a[j].b ? -1 : 1;
            ++j;
        }
        i = j;
    }
    check(p, m);
    cout << best << ' ' << first << ' ' << ways;
}
