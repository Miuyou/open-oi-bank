#include <bits/stdc++.h>
using namespace std;
const int S = 1 << 10;
long long best[S];
int main()
{
    int n;
    cin >> n;
    fill(best, best + S, -1);
    for (int i = 1; i <= n; ++i)
    {
        long long a;
        scanf("%lld", &a);
        long long x = a;
        int s = 0;
        do
        {
            s |= 1 << (x % 10);
            x /= 10;
        } while (x);
        best[s] = max(best[s], a);
    }
    long long ans = -1;
    for (int i = 1; i < S; ++i)
    {
        if (best[i] < 0)
            continue;
        for (int j = 1; j < i; ++j)
            if (!(i & j) && best[j] >= 0)
                ans = max(ans, best[i] + best[j]);
    }
    cout << ans;
}
