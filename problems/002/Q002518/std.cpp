#include <bits/stdc++.h>
using namespace std;
struct node
{
    int x, c;
} a[1000010];
bool cmp(node u, node v)
{
    return u.x < v.x;
}
int main()
{
    int n;
    long long k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        scanf("%d%d", &a[i].x, &a[i].c);
    int l = 1, r = n;
    while (l <= r)
    {
        int m = (l + r) / 2;
        nth_element(a + l, a + m, a + r + 1, cmp);
        long long s = 0;
        for (int i = l; i < m; ++i)
            s += a[i].c;
        if (k <= s)
            r = m - 1;
        else if (k <= s + a[m].c)
        {
            cout << a[m].x;
            return 0;
        }
        else
        {
            l = m + 1;
            k -= s + a[m].c;
        }
    }
}
