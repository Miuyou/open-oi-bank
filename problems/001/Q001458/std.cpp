#include <bits/stdc++.h>
using namespace std;
int a[300010];
int main()
{
    int n;
    long long m, l, r;
    cin >> n >> m >> l >> r;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    for (int i = n; i; --i)
    {
        int k = a[i];
        l = (l + k - 1) / k * k;
        r = r / k * k;
        if (l > r)
        {
            cout << -1;
            return 0;
        }
        r += k - 1;
    }
    r = min(m, r);
    if (l > r)
        cout << -1;
    else
        cout << l << " " << r;
}
