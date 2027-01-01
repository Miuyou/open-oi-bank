#include <bits/stdc++.h>
using namespace std;
int n, k, a[200010], s[200010];
bool check(int x)
{
    int v = 0;
    for (int i = 1; i <= n; ++i)
    {
        s[i] = s[i - 1] + (a[i] >= x ? 1 : -1);
        if (i < k)
            continue;
        v = min(v, s[i - k]);
        if (s[i] > v)
            return true;
    }
    return false;
}
int main()
{
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    int l = *min_element(a + 1, a + n + 1), r = *max_element(a + 1, a + n + 1);
    while (l < r)
    {
        int m = l + (r - l + 1) / 2;
        if (check(m))
            l = m;
        else
            r = m - 1;
    }
    cout << l;
}
