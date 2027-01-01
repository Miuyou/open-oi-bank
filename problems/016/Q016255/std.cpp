#include <bits/stdc++.h>
using namespace std;
const int N = 500010;
int n, l, r;
long long s[N];
long long calc(long long x)
{
    if (x < 0)
        return 0;
    int p = 1;
    long long ans = 0;
    for (int j = 1; j <= n; ++j)
    {
        while (s[j] - s[p] > x)
            ++p;
        ans += max(0, j - l + 2 - max(p, j - r + 1));
    }
    return ans;
}
int main()
{
    long long h, a, b;
    cin >> n >> l >> r >> h;
    cin >> a;
    for (int i = 2; i <= n; ++i)
    {
        cin >> b;
        s[i] = s[i - 1] + abs(b - a);
        a = b;
    }
    cout << calc(h) - calc(h - 1);
}
