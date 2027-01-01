#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, k, a[N], b[N];
long long d[N];
bool check(int x)
{
    for (int i = 1; i <= n; ++i)
        d[i] = 1000LL * a[i] - 1LL * x * b[i];
    sort(d + 1, d + n + 1);
    long long s = 0;
    for (int i = n; i > n - k; --i)
        s += d[i];
    return s >= 0;
}
int main()
{
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        scanf("%d%d", &a[i], &b[i]);
    int l = 0, r = 1000;
    while (l < r)
    {
        int mid = (l + r + 1) / 2;
        if (check(mid))
            l = mid;
        else
            r = mid - 1;
    }
    cout << l;
}
