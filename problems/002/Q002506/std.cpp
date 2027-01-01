#include <bits/stdc++.h>
using namespace std;
using State = pair<long long, int>;
int b[200010];
State f[200010];
int main()
{
    int n, q;
    scanf("%d%d", &n, &q);
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &b[i]);
        f[i] = {-(1LL << 60), 0};
    }
    State best = {0, 0};
    long long sum = 0;
    while (q--)
    {
        int i, x;
        scanf("%d%d", &i, &x);
        sum += x;
        f[i] = max(f[i], State{best.first - b[i], best.second - 1});
        f[i].first += x - 1;
        best = max(best, f[i]);
    }
    printf("%lld %d\n", sum - best.first, -best.second);
}
