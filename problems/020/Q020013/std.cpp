#include <bits/stdc++.h>
using namespace std;
int a[130], b;
int exact(int l, int r)
{
    int best = r - l + 2;
    for (int i = l; i <= r; ++i)
    {
        long long s = 0;
        for (int j = i; j <= r; ++j)
        {
            s += a[j];
            if (s >= b)
                best = min(best, j - i + 1);
        }
    }
    return best > r - l + 1 ? -1 : best;
}
int trial(int l, int r)
{
    int best = r - l + 2, p = l;
    long long s = 0;
    for (int i = l; i <= r; ++i)
    {
        s += a[i];
        while (s >= b)
        {
            best = min(best, i - p + 1);
            s -= a[p++];
        }
    }
    return best > r - l + 1 ? -1 : best;
}
int main()
{
    int n;
    cin >> n >> b;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int d = 1; d <= n; ++d)
        for (int l = 1, r = d; r <= n; ++l, ++r)
        {
            int x = exact(l, r), y = trial(l, r);
            if (x != y)
            {
                cout << l << " " << r << " " << x << " " << y;
                return 0;
            }
        }
    cout << -1;
}
