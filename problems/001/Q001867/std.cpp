#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
long long a[N], b[N];
int n, l = 1, r = 1, t;
long long get()
{
    if (l <= n && (r > t || a[l] <= b[r]))
        return a[l++];
    return b[r++];
}
int main()
{
    int c;
    cin >> n >> c;
    for (int i = 1; i <= n; ++i)
        scanf("%lld", &a[i]);
    long long ans = 0;
    for (int i = 1; i < n; ++i)
    {
        long long x = get(), y = get();
        b[++t] = x + y + c;
        ans += b[t];
    }
    cout << ans;
}
