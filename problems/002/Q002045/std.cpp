#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
int cnt[N];
int main()
{
    int n, b, t;
    scanf("%d%d%d", &n, &b, &t);
    int s = 0, m = b + 1;
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        if (x)
            ++cnt[s];
        else if (t == 0)
            ++ans;
        int sign = (i & 1) ? -1 : 1;
        s = (s + sign * x + m) % m;
        ans += cnt[(s - sign * t + m) % m];
    }
    cout << ans;
}
