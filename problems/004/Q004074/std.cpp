#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int a[N], cnt[N], l[N], r[N];
int main()
{
    int n, m = 0;
    cin >> n;
    for (int i = 1; i <= n - 2; ++i)
    {
        scanf("%d", &a[i]);
        if (!a[i])
            ++m;
        else
            ++cnt[a[i]];
    }
    long long low = 0, high = 0;
    bool ok = true;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d%d", &l[i], &r[i]);
        l[i] = max(0, l[i] - 1 - cnt[i]);
        r[i] -= 1 + cnt[i];
        if (r[i] < 0)
            ok = false;
        low += l[i];
        high += r[i];
    }
    if (!ok || low > m || high < m)
    {
        cout << "NO";
        return 0;
    }
    int x = 1, y = 1;
    for (int i = 1; i <= n - 2; ++i)
    {
        if (!a[i])
        {
            while (x <= n && !l[x])
                ++x;
            while (!r[y])
                ++y;
            int z = low == m ? x : y;
            a[i] = z;
            --r[z];
            --m;
            if (l[z])
            {
                --l[z];
                --low;
            }
        }
        printf("%d ", a[i]);
    }
}
