#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int a[N], b[N];
int main()
{
    int n;
    long long u, y;
    cin >> n >> u >> y;
    for (int i = 1; i <= n; ++i)
        scanf("%d%d", &a[i], &b[i]);
    long long l = y, r = min(u, y);
    for (int i = n; i && l <= r; --i)
    {
        l = max(0LL, l * b[i] - a[i]);
        r = min(u, (r + 1) * b[i] - a[i] - 1);
    }
    cout << max(0LL, r - l + 1);
}
