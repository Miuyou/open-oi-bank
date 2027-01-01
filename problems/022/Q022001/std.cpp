#include <bits/stdc++.h>
using namespace std;
pair<int, int> a[400010];
int main()
{
    int n, t;
    long long k;
    cin >> n >> t >> k;
    int m = 0;
    a[m++] = {0, 0};
    a[m++] = {t, 0};
    for (int i = 1; i <= n; ++i)
    {
        int l, r, w;
        cin >> l >> r >> w;
        a[m++] = {l, w};
        a[m++] = {r, -w};
    }
    sort(a, a + m);
    int p = 0, st = -1, len = 0;
    long long sum = 0;
    for (int i = 0; i < m;)
    {
        int x = a[i].first;
        while (i < m && a[i].first == x)
        {
            sum += a[i].second;
            ++i;
        }
        if (i == m)
            break;
        int y = a[i].first;
        if (sum > k)
            p = y;
        else if (y - p > len)
        {
            len = y - p;
            st = p;
        }
    }
    cout << st << " " << len;
}
