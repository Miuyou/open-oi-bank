#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
long long s[N];
int a[N], b[N];
int main()
{
    int n;
    long long c;
    cin >> n >> c;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%lld", &s[i]);
        s[i + n] = s[i];
    }
    for (int i = 1; i <= 2 * n; ++i)
        s[i] += s[i - 1];
    int l = 1, r = 0, u = 1, v = 0;
    long long ans = 0;
    for (int i = 0; i < 2 * n; ++i)
    {
        while (l <= r && a[l] < i - n)
            l++;
        while (u <= v && b[u] < i - n)
            u++;
        while (l <= r && s[a[r]] >= s[i])
            r--;
        while (u <= v && s[b[v]] <= s[i])
            v--;
        a[++r] = b[++v] = i;
        if (i >= n)
            ans += max(0LL, c + 1 - s[b[u]] + s[a[l]]);
    }
    cout << ans;
}
