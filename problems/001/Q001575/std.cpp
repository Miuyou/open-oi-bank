#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int n, m, a[N], b[N];
long long countle(int x)
{
    long long sum = 0;
    int j = m;
    for (int i = 1; i <= n; ++i)
    {
        while (j && a[i] + b[j] > x)
            j--;
        sum += j;
    }
    return sum;
}
int main()
{
    long long k;
    cin >> n >> m >> k;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    for (int i = 1; i <= m; ++i)
        scanf("%d", &b[i]);
    sort(a + 1, a + n + 1);
    sort(b + 1, b + m + 1);
    int l = a[1] + b[1], r = a[n] + b[m];
    while (l < r)
    {
        int mid = l + (r - l) / 2;
        if (countle(mid) >= k)
            r = mid;
        else
            l = mid + 1;
    }
    cout << l << " " << countle(l) - countle(l - 1);
}
